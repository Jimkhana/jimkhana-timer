// Jimkhana: open timer for timed runs
// SPDX-License-Identifier: MIT
#include <Arduino.h>
#include <NimBLEDevice.h>
#include <esp_system.h>
#include <mbedtls/sha256.h>

#include "config.h"
#include "leds.h"
#include "pins.h"
#include "sensors/sensor.h"

static const char *SERVICE_UUID = "6a1b0001-4a49-4d4b-8000-00805f9b34fb";
static const char *EVENTS_UUID  = "6a1b0002-4a49-4d4b-8000-00805f9b34fb";
static const char *COMMAND_UUID = "6a1b0003-4a49-4d4b-8000-00805f9b34fb";
static const char *INFO_UUID    = "6a1b0004-4a49-4d4b-8000-00805f9b34fb";

// Macro value as a string literal.
#define JK_STR_(x) #x
#define JK_STR(x) JK_STR_(x)

// Retry interval while the sensor does not respond, ms.
static const uint32_t SENSOR_RETRY_MS = 1000;
// Leaving NoReflector needs the beam clear this long, so flicker while the
// reflector is being aimed does not start runs, ms.
static const uint32_t REFLECTOR_OK_MS = 500;
static const uint32_t BUTTON_DEBOUNCE_MS = 30;
// Blue blinks while no phone is connected: one flash (bonded phone, waiting
// for it) or two flashes (no bonds, pairing mode) every BLINK_PERIOD_MS.
static const uint32_t BLINK_PERIOD_MS = 2000;
static const uint32_t BLINK_ON_MS = 150;
static const uint32_t BLINK_GAP_MS = 150;
// BLE reset confirmation: three quick blue blinks.
static const int RESET_BLINKS = 3;
static const uint32_t RESET_BLINK_MS = 200;

// NoReflector: the beam has been blocked since power-up (reflector missing or
// not aimed). Crossings are not counted until the beam is clear once.
enum class State { SensorError, NoReflector, Waiting, Running };

static volatile State state = State::SensorError;
static volatile bool resetRequested = false;
// The app asked to WAIT: it does not know yet who is at the start. Indication
// only, a crossing still starts the run, so no time is lost if the app never
// finds out. Cleared by READY from the app and when the phone disconnects.
static volatile bool appWaiting = false;
static uint32_t startUs = 0;
static uint32_t cooldownFromUs = 0;
static bool cooldown = false;
static uint32_t lastRetryMs = 0;
static GateSensor *sensor = nullptr;
static NimBLEServer *bleServer = nullptr;
static NimBLECharacteristic *eventsChar = nullptr;
// Set from NimBLE callbacks, read in loop().
static volatile bool bleConnected = false;
static volatile bool bleJustConnected = false;
static volatile bool bleJustDisconnected = false;
// millis() when the beam got blocked, 0 while it is clear.
static uint32_t blockedSinceMs = 0;
// Set once the beam has been blocked long enough to go yellow: crossings are
// ignored until the beam stays clear for REFLECTOR_OK_MS. A beam held blocked
// flickers (glitches shorter than a loop pass, which the ISR still sees as new
// edges); without this every flicker starts a run that is reset at once.
static bool awaitClear = false;
static uint32_t awaitClearSinceMs = 0;

// A millis() stamp for the *SinceMs fields, where 0 means "not set". Never
// later than now: a stamp ahead of millis() makes "millis() - stamp" wrap to
// ~4e9, which reads as "held for ages" (millis() | 1 did that on even ms).
static uint32_t stampMs() {
  uint32_t now = millis();
  return now ? now : 1;
}

static void sendEvent(const String &msg) {
  Serial.println(msg);
  if (eventsChar) {
    // Pass bytes and length: setValue(const char *) picks the template overload
    // and sends the pointer itself instead of the text.
    eventsChar->setValue(reinterpret_cast<const uint8_t *>(msg.c_str()), msg.length());
    eventsChar->notify();
  }
}

// Picks what the matrices show. Without a phone only blue blinks (the timer
// does nothing useful alone); with a phone the timing state, overridden by
// yellow while the beam stays blocked.
static LedMode desiredLeds() {
  uint32_t now = millis();
  if (!bleConnected) {
    uint32_t t = now % BLINK_PERIOD_MS;
    bool on = t < BLINK_ON_MS;
    if (NimBLEDevice::getNumBonds() == 0) {
      uint32_t second = BLINK_ON_MS + BLINK_GAP_MS;
      on = on || (t >= second && t < second + BLINK_ON_MS);
    }
    return on ? LedMode::Blue : LedMode::Off;
  }
  if (state == State::SensorError || state == State::NoReflector) return LedMode::SensorError;
  if (awaitClear || (blockedSinceMs && now - blockedSinceMs >= NO_REFLECTION_MS)) {
    return LedMode::NoReflection;
  }
  if (state == State::Running) return LedMode::Running;
  return appWaiting ? LedMode::Wait : LedMode::Waiting;
}

static bool ledsDirty = true;

static void showState() { ledsDirty = true; }

static void updateLeds() {
  static LedMode shown;
  static int shownStep = 0;
  static uint32_t lastMs = 0;
  uint32_t now = millis();
  if (!ledsDirty && now - lastMs < 10) return;
  lastMs = now;
  LedMode mode = desiredLeds();
  int step = mode == LedMode::Wait ? now / WAIT_STEP_MS % ledsWaitSteps() : 0;
  if (ledsDirty || mode != shown || step != shownStep) {
    ledsShow(mode, step);
    shown = mode;
    shownStep = step;
    ledsDirty = false;
  }
}

static void enterWaiting() {
  state = State::Waiting;
  showState();
  sendEvent("READY");
}

// BLE callbacks run on the NimBLE task: only set a flag, loop() acts on it.
class CommandCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *c) override {
    std::string cmd = c->getValue();
    if (cmd == "RESET") resetRequested = true;
    if (cmd == "WAIT") appWaiting = true;
    if (cmd == "READY") appWaiting = false;  // no READY event in reply
  }
};

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer *server, ble_gap_conn_desc *desc) override {
    bleConnected = true;
    bleJustConnected = true;
    // Pair and bond (Just Works), so the timer remembers this phone.
    NimBLEDevice::startSecurity(desc->conn_handle);
  }
  void onDisconnect(NimBLEServer *server) override {
    bleConnected = server->getConnectedCount() > 0;
    if (!bleConnected) {
      bleJustDisconnected = true;
      appWaiting = false;
    }
    NimBLEDevice::startAdvertising();
  }
};

// Stable id of this board: the first 16 bytes of SHA-256("jimkhana-timer:" +
// Bluetooth MAC) in hex. Lets timers be counted without sending the MAC itself.
// Changing the prefix or the length makes every known timer look new.
static String timerId(const uint8_t mac[6]) {
  static const char prefix[] = "jimkhana-timer:";
  uint8_t input[sizeof(prefix) - 1 + 6];
  memcpy(input, prefix, sizeof(prefix) - 1);
  memcpy(input + sizeof(prefix) - 1, mac, 6);
  uint8_t hash[32];
  mbedtls_sha256_ret(input, sizeof(input), hash, 0);
  char hex[33];
  for (int i = 0; i < 16; i++) snprintf(hex + i * 2, 3, "%02x", hash[i]);
  return hex;
}

static void setupBle() {
  // "Jimkhana-XXXX", XXXX = last bytes of the Bluetooth address, so several
  // timers on one field can be told apart.
  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_BT);
  char name[16];
  snprintf(name, sizeof(name), "Jimkhana-%02X%02X", mac[4], mac[5]);
  NimBLEDevice::init(name);
  Serial.printf("BLE name: %s\n", name);
  Serial.printf("Firmware %s, protocol %d\n", JK_FIRMWARE_VERSION, JK_PROTOCOL_VERSION);
  NimBLEDevice::setSecurityAuth(true, false, true);  // bond, no MITM, SC
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);
  bleServer = NimBLEDevice::createServer();
  bleServer->setCallbacks(new ServerCallbacks());
  NimBLEService *service = bleServer->createService(SERVICE_UUID);
  eventsChar = service->createCharacteristic(EVENTS_UUID, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);
  NimBLECharacteristic *cmd = service->createCharacteristic(COMMAND_UUID, NIMBLE_PROPERTY::WRITE);
  cmd->setCallbacks(new CommandCallbacks());
  // What this timer measures with (the app stores it with every run) and which
  // protocol it speaks (the app checks it right after connecting).
  NimBLECharacteristic *info = service->createCharacteristic(INFO_UUID, NIMBLE_PROPERTY::READ);
  const String infoValue = "SENSOR " JK_SENSOR_MODEL
                           "\nPROTOCOL " JK_STR(JK_PROTOCOL_VERSION)
                           "\nFIRMWARE " JK_FIRMWARE_VERSION
                           "\nID " + timerId(mac);
  info->setValue(reinterpret_cast<const uint8_t *>(infoValue.c_str()), infoValue.length());
  service->start();
  NimBLEAdvertising *adv = NimBLEDevice::getAdvertising();
  adv->addServiceUUID(SERVICE_UUID);
  adv->start();
}

// Drops every connected phone and forgets bonds, then advertises again,
// so a phone that grabbed the timer cannot block everyone else.
static void bleReset() {
  Serial.println("BLE reset");
  for (uint16_t handle : bleServer->getPeerDevices()) bleServer->disconnect(handle);
  NimBLEDevice::deleteAllBonds();
  bleConnected = false;
  bleJustDisconnected = true;
  for (int i = 0; i < RESET_BLINKS; i++) {
    ledsShow(LedMode::Blue);
    delay(RESET_BLINK_MS);
    ledsShow(LedMode::Off);
    delay(RESET_BLINK_MS);
  }
  NimBLEDevice::startAdvertising();
  showState();
}

// Short press: back to READY. Hold BUTTON_LONG_MS: BLE reset.
static void pollButton() {
  static bool pressed = false;
  static bool longDone = false;
  static uint32_t changedMs = 0;
  static uint32_t pressedMs = 0;

  uint32_t now = millis();
  bool down = digitalRead(PIN_BUTTON) == LOW;
  if (down != pressed && now - changedMs >= BUTTON_DEBOUNCE_MS) {
    pressed = down;
    changedMs = now;
    if (pressed) {
      pressedMs = now;
      longDone = false;
    } else if (!longDone) {
      resetRequested = true;
    }
  }
  if (pressed && !longDone && now - pressedMs >= BUTTON_LONG_MS) {
    longDone = true;
    bleReset();
  }
}

static void enterNoReflector() {
  state = State::NoReflector;
  showState();
  sendEvent("ERROR SENSOR");
}

static bool startSensor() {
  if (sensor->begin()) {
    Serial.printf("Sensor: %s\n", sensor->name());
    if (sensor->blocked()) {
      enterNoReflector();
    } else {
      enterWaiting();
    }
    return true;
  }
  state = State::SensorError;
  showState();
  sendEvent("ERROR SENSOR");
  return false;
}

// Called with the timestamp (micros) of the moment the gate got blocked.
static void onGateBlocked(uint32_t tsUs) {
  if (!bleConnected) return;  // no phone: timing is off
  if (cooldown) {
    if (tsUs - cooldownFromUs < COOLDOWN_MS * 1000UL) return;
    cooldown = false;
  }

  if (state == State::Waiting) {
    state = State::Running;
    startUs = tsUs;
    showState();
    sendEvent("START");
  } else if (state == State::Running && tsUs - startUs > ARM_DELAY_MS * 1000UL) {
    sendEvent("FINISH " + String((tsUs - startUs) / 1000UL));
    cooldown = true;
    cooldownFromUs = tsUs;
    enterWaiting();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  ledsBegin();
  setupBle();
  sensor = createSensor();
  startSensor();
  lastRetryMs = millis();
}

void loop() {
  pollButton();

  if (bleJustDisconnected) {
    bleJustDisconnected = false;
    // A run without a phone has nowhere to report: drop it.
    if (state == State::Running) state = State::Waiting;
    cooldown = false;
    Serial.println("Phone disconnected");
    showState();
  }
  if (bleJustConnected) {
    bleJustConnected = false;
    Serial.println("Phone connected");
    if (state == State::NoReflector) {
      sendEvent("ERROR SENSOR");
    } else if (state != State::SensorError) {
      enterWaiting();
    }
    showState();
  }

  if (state == State::SensorError) {
    resetRequested = false;
    if (millis() - lastRetryMs >= SENSOR_RETRY_MS) {
      lastRetryMs = millis();
      startSensor();
    }
    updateLeds();
    return;
  }

  uint32_t tsUs;
  if (state == State::NoReflector) {
    static uint32_t clearSinceMs = 0;
    resetRequested = false;
    sensor->poll(tsUs);  // crossings do not count without a reflector
    if (sensor->blocked()) {
      clearSinceMs = 0;
    } else if (!clearSinceMs) {
      clearSinceMs = stampMs();
    } else if (millis() - clearSinceMs >= REFLECTOR_OK_MS) {
      clearSinceMs = 0;
      Serial.println("Beam: reflector found");
      enterWaiting();
    }
    updateLeds();
    delay(1);
    return;
  }

  if (resetRequested) {
    resetRequested = false;
    enterWaiting();
  }

  if (sensor->blocked()) {
    if (!blockedSinceMs) blockedSinceMs = stampMs();
  } else {
    blockedSinceMs = 0;
  }

  // Beam blocked too long (yellow): a run in progress is void, and no new one
  // starts until the beam has been clear for a while (see awaitClear).
  if (blockedSinceMs && millis() - blockedSinceMs >= NO_REFLECTION_MS) {
    if (!awaitClear) {
      awaitClear = true;
      showState();
    }
    if (state == State::Running) {
      Serial.println("Beam blocked too long: run reset");
      sendEvent("FINISH RESET");
      cooldown = false;
      enterWaiting();
    }
  }

  if (awaitClear) {
    if (blockedSinceMs) {
      awaitClearSinceMs = 0;
    } else if (!awaitClearSinceMs) {
      awaitClearSinceMs = stampMs();
    } else if (millis() - awaitClearSinceMs >= REFLECTOR_OK_MS) {
      awaitClear = false;
      awaitClearSinceMs = 0;
      showState();
    }
    sensor->poll(tsUs);  // drain: edges of a held block are not crossings
  } else if (sensor->poll(tsUs)) {
    onGateBlocked(tsUs);
  }
  updateLeds();
  // Let the idle task sleep the core between passes: without this the CPU
  // spins at 100% and the board runs hot. Gate timestamps come from ISRs
  // (or are within the sensor's own error), so 1 ms here costs no accuracy.
  delay(1);
}
