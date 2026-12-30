# Jimkhana timer BLE protocol

This is a copy of the shared protocol description (the main version is kept in
the project's shared documentation folder, `docs/protocols/ble.md`). This
firmware is the reference implementation.

Who implements it:

| Side | Where in the code |
|---|---|
| Firmware (reference) | `jimkhana-timer/firmware/src/main.cpp` |
| App | `jimkhana-app/lib/core/ble/jimkhana_protocol.dart`, `lib/features/device/data/ble_timer_device.dart`, `lib/features/run/application/run_session_controller.dart`, `lib/features/run/application/timer_wait.dart` |

The UUIDs and formats are preliminary and may change before firmware version 1.0.

## Discovery and connection

- Name: `Jimkhana-XXXX`, where XXXX is the last two bytes of the BLE MAC in hex
  (for example `Jimkhana-3FA2`). The name is sent in the scan response; the main
  advertising packet carries only the service UUID, so searching by UUID is more
  reliable. The app searches by UUID or by the `Jimkhana` prefix.
- Advertising uses legacy BLE 4.x packets (on Android, scan with `legacy: true`).
- No pairing is needed: the characteristics are open and the timer never asks
  for it. If the phone starts pairing itself, the timer accepts (Just Works with
  bonding). Holding the button for 3 s disconnects the phone and erases all bonds.
- Without a connected phone the timer does not measure: gate crossings are
  ignored, and a run in progress is dropped without an event if the connection
  is lost.

## Service

| | UUID | Properties |
|---|---|---|
| Jimkhana service | `6a1b0001-4a49-4d4b-8000-00805f9b34fb` | |
| Events | `6a1b0002-4a49-4d4b-8000-00805f9b34fb` | read, notify |
| Command | `6a1b0003-4a49-4d4b-8000-00805f9b34fb` | write |
| Info | `6a1b0004-4a49-4d4b-8000-00805f9b34fb` | read |

## Events

UTF-8 text strings with no line break. The characteristic value is the last
event sent, and it can be read right after connecting.

| Event | Format | Meaning |
|---|---|---|
| Ready | `READY` | the device is waiting for a start; also sent when a phone connects |
| Start | `START` | the gate was crossed, timing has started |
| Finish | `FINISH <ms>` | the run is over, time in milliseconds (integer). `READY` follows |
| Run reset | `FINISH RESET` | the run was dropped without a time: the beam was blocked for more than 2 s during the run (`NO_REFLECTION_MS`). `READY` will follow. The app saves a failed run without a time (status "Reset"); it is not uploaded to the server |
| Sensor error | `ERROR SENSOR` | the sensor is not responding, or the IR beam has not seen the reflector since power-on. `READY` is sent after recovery |

Firmware time windows (`firmware/include/config.h`): repeated triggers are
ignored for 3 s after `START` (`ARM_DELAY_MS`) and for 2 s after the finish
(`COOLDOWN_MS`).

### How the app interprets events

- `READY` right after `FINISH` does not clear the result screen.
- `READY` during a run: the run was aborted (the `RESET` command or the button on the timer).
- An unknown string is ignored, so that new firmware does not break an old app.
- The value read on connection: `READY`, `FINISH <ms>` and `FINISH RESET`
  mean "ready" (an old finish does not create the run again), `ERROR SENSOR`
  means an error, and `START` means a run is in progress without us, so the app
  waits for the next event.
- If the connection is lost during a run, or the `RESET` command is not sent
  within 2 s, the app resets the run itself.

## Timer information (Info)

UTF-8 text, lines separated by a line break, in any order:

| Line | Meaning |
|---|---|
| `SENSOR <model>` | what the timer measures with: `IRBeam-NO`, `IRBeam-NC`, `HCSR04` (`JK_SENSOR_MODEL` in `firmware/include/config.h`) |
| `PROTOCOL <n>` | protocol version, an integer (`JK_PROTOCOL_VERSION`), currently `1` |
| `FIRMWARE <x.y.z>` | firmware version (`JK_FIRMWARE_VERSION`), shown in the app and sent with `ID` |
| `ID <32 hex>` | id of the board: the first 16 bytes of SHA-256(`jimkhana-timer:` + the 6 bytes of the BLE MAC), lower case. Always the same for one board |

The app reads Info after connecting and stores
`sensor = "Jimkhana-<model>"` in every run (for a manual run without a timer:
`Manual`). For firmware without this characteristic it is just `Jimkhana`. The
app ignores lines it does not know.

After connecting, the app sends `ID`, the sensor model, the firmware version and
the connection time to the server, which keeps one record per timer (how many
timers are in use and when each was last connected). The record has no link to
the user. Firmware without the `ID` line is not counted. The hash hides the MAC
from view but does not make it secret: MAC addresses can be tried one by one.

### Version check

Right after connecting, before it trusts any event, the app compares `PROTOCOL`
with the range it supports (`supportedProtocolMin`, `supportedProtocolMax` in
`jimkhana_protocol.dart`, currently 0 to 1):

| Timer protocol | The app |
|---|---|
| within the range | works, using the old protocol if the timer is older |
| below the range | disconnects and asks to update the timer (https://install.jimkhana.com) |
| above the range | disconnects and asks to update the app |
| Info is there but could not be read | connects as usual, the version is unknown |

Firmware without the `PROTOCOL` line, or without Info at all, counts as protocol
0. Protocol 1 differs from it only by the `PROTOCOL` and `FIRMWARE` lines.

## Commands (Command)

| Command | Meaning |
|---|---|
| `RESET` | abort the run and return to the ready state; the timer replies with `READY` |
| `WAIT` | the app does not know yet who is at the start (group mode, looking for the plate): instead of the ready colours both matrices show a red column running left and right |
| `READY` | the wait is over: normal ready colours. The timer sends no event in reply |

`WAIT` and `READY` change only the indication. A gate crossing during `WAIT`
still starts the run, so the time is not lost if the plate is never found. A run
in progress and errors (red, yellow) are shown as usual; the app sends `WAIT` as
soon as a group run starts, so the column appears right after the finish. The
timer forgets `WAIT` when the phone disconnects, and the app sends it again after
reconnecting. Older firmware ignores both commands.

A short press of the button on the timer does the same as `RESET`.

## How to change the protocol

1. A new event or command is described here first.
2. The firmware and the app change together; the app must safely ignore strings
   it does not know.
3. If an app that knows only the previous protocol would misbehave with the new
   firmware (a changed format or meaning, something removed), raise
   `JK_PROTOCOL_VERSION`, and raise `supportedProtocolMax` in the app. Release
   the app first. Additions that an old app can ignore do not raise it.
4. The app drops an old protocol by raising `supportedProtocolMin`.
5. Never change the service UUID, the Info UUID and the `PROTOCOL <n>` line:
   the version check depends on them.
6. Update the main version in the shared documentation folder.
