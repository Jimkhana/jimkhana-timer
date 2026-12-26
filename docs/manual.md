# Jimkhana: user manual

The timer stands at the start/finish line. The sensor sends an infrared beam across the gate to a reflector. Whatever is being timed (a motorcycle, a car, a bicycle, a runner) blocks the beam: the first pass starts the timer, the second one stops it. The timer itself measures the time, and the phone receives the result over Bluetooth.

## What is where

- **Two 4×4 matrices.** The front one faces the competitor before the start, the rear one faces back. Until a phone is connected, both blink blue. After that they show the state of the run.
- **A button with a blue backlight.** The backlight is on while there is power.
- **The sensor** with its cable, and **the reflector** (a red rectangle).
- **3D printed parts**, models on Thingiverse: [timer](https://www.thingiverse.com/thing:7460084), [reflector mount](https://www.thingiverse.com/thing:7460086).
- **The USB-C port** on the board: power from a power bank, and flashing.

## Turning it on

1. Connect a power bank to the timer's USB-C port. The button backlight turns on.
2. In 1–2 seconds the matrices start blinking blue: the timer is waiting for a phone. It does not work without a phone, so connect the phone first, then place and aim the sensor.

Any power bank rated for 1 A or more will do. If the power bank turns itself off after a minute, it considers the current too low; use another one.

## Connecting to a phone

1. Turn on Bluetooth on the phone and open the Jimkhana app.
2. Start a search in the app. The timer appears as **Jimkhana-XXXX**, where XXXX is the last characters of its address.
3. Select it. As soon as the phone is connected, the blue blinking stops and the matrices switch to working mode: green at the front, red at the rear (or yellow if the reflector is not aligned yet).

After the first connection the timer remembers the phone, and from then on it connects by itself whenever the app is open nearby.

### How to tell whether there is a connection

Until a phone is connected, both matrices blink blue as a whole and timing does not work:

| Matrices | What it means |
|---|---|
| not blinking blue, lit green/red/yellow | a phone is connected, working mode |
| **double blue flash every 2 s** | pairing mode: the timer does not know any phone yet and is waiting for a new one |
| **single blue flash every 2 s** | no connection: the timer remembers a phone and is waiting for it. Open the app near the timer |

### Resetting the connection

You need this if the timer connected to the wrong phone, if you want to connect another phone, or if the app cannot find the timer.

1. **Hold the button for 3 seconds.**
2. The matrices blink blue as a whole three times.
3. The timer disconnects the phone, forgets all pairings and enters pairing mode (double blue flash).
4. Connect the phone you want again, as you did the first time.

It is also best to delete the old "Jimkhana-XXXX" entry in the phone's Bluetooth settings.

## Placement and aiming at the reflector

Do this once the phone is connected: before that the matrices only blink blue.


1. Place the timer on one side of the gate and the reflector on the other, **no more than 2 m** apart.
2. Set the sensor and the reflector at the same height, about 40–60 cm above the ground. At this height a vehicle reliably blocks the beam, rather than letting it pass between the wheel spokes or under the frame. Both 3D printed parts take a standard 1/4" tripod screw. A printed one will do too, for example this [mini tripod](https://www.thingiverse.com/thing:3411516): it is short, so stand it on something to get the height.
3. Turn the reflector with its **flat side towards the sensor**, perpendicular to the beam. It can be off by about 10 degrees, but no more.
4. Watch the matrices:
   - **both red** right after power-on: the sensor has not seen the reflector since it was turned on, and crossings are not counted. Move the reflector up, down and sideways: as soon as the beam is back, the timer becomes ready by itself;
   - **yellow**: the beam was lost after power-on, so the reflector was moved or something is blocking the gate. Move the reflector until the yellow goes away;
   - **green at the front, red at the rear**: the beam hits the reflector, the timer is ready.
5. Check: pass your hand or leg through the beam. The front matrix turns red and the rear one green, which means timing has started. Press the button briefly to reset the run.

Tip: there is a small indicator on the back end of the sensor. It changes state when the beam is blocked, so it is handy for aiming too.

In bright sun, do not set up the beam so that the sensor looks straight at the sun.

## Timing a run

1. The front matrix is green (the rear one is red): the timer is ready, clear to start.
2. The competitor crosses the beam and timing starts. The front turns red and the rear green, the phone receives `START` and can start recording video.
3. The competitor crosses the beam a second time and the timer stops. The front is green again and the rear red, the phone receives the time. The timer is ready for the next run.

If the beam is blocked for more than 2 seconds during a run (yellow matrices), the run is reset: the phone receives `FINISH RESET` and records the run as failed, without a time. A new run starts when the beam is clear and is crossed again.

If the phone disconnects while the timer is in use, the matrices blink blue again and the timer waits for the phone to come back.

For the first few seconds after the start, repeated crossings are not counted. This keeps the timer from stopping because a rear wheel or a leg passed through the beam.

**A short press of the button** aborts the run (false start, did not finish) and returns the timer to the ready state.

## Indication, full table

**No phone connected: the matrices blink blue as a whole, timing does not work.**

| Both matrices | State |
|---|---|
| double blue flash every 2 s | pairing mode: the timer does not know any phone and is waiting for a new one |
| single blue flash every 2 s | no connection: the timer remembers a phone and is waiting for it |
| three quick blue blinks | Bluetooth reset done (button held for 3 s) |

**Phone connected: working mode.**

| Front / rear | State |
|---|---|
| **green** / red | **ready**: the beam is on the reflector, clear to start |
| red column running left and right on both | group mode: the app is looking for the plate of the rider at the start. Once it is found, the timer turns green (ready). If you start anyway, the run is still timed |
| red / green | run in progress |
| **yellow / yellow** | no reflection: the beam has been blocked for more than 2 seconds; if a run is in progress, it is reset |
| red / red | the sensor is not responding (broken wire, no 12 V at the sensor, faulty sensor) or has not seen the reflector since power-on |

| Button backlight | |
|---|---|
| on | there is power |
| off | no power: the power bank has turned off or is empty |

## Troubleshooting

| What you see | What to do |
|---|---|
| Yellow matrices | Aim the reflector (see above). Check that nothing stands between the sensor and the reflector and that the reflector is no more than 2 m away. Wipe the sensor lens and the reflector |
| Both matrices red | Aim the reflector (see above). If that does not help, check the sensor cable and that the MT3608 is set to 12 V. The timer retries by itself every second |
| Nothing is lit, no backlight | The power bank is off or empty |
| The backlight is on, but the matrices are dark or blink in odd colours | Check the matrix DIN wire. If the colours are wrong, shorten the DIN wire (see [bom.md](bom.md)) |
| The matrices keep blinking blue and the app does not see the timer | Reset Bluetooth (hold the button for 3 s), delete "Jimkhana-XXXX" in the phone's Bluetooth settings, search again |
| The timer stops right after the start | The beam is blocked twice in a row (a wheel, a leg). Raise or lower the beam so that it hits the main body of the vehicle |
| The timer triggers when the vehicle leaves the gate, not when it enters | The firmware was built for the other sensor output type: `c3-beam` is for NO (E3F), `c3-beam-nc` is for NC (Chux G18), see [sensors.md](sensors.md) |

---

## For developers: what the firmware already does

| Feature | Status |
|---|---|
| Ready and run colours, red/red on a sensor error | done |
| Short press = reset the run, 3 s hold = BLE reset that also erases bonds | done |
| Three blue blinks on BLE reset | done |
| No phone connected: both matrices blink blue (double flash = no bonds, single = bonded but not connected), timing does not work | done |
| Red running column on the app's `WAIT` command, until `READY` | done |
| Yellow when the beam is blocked for more than 2 s (no reflection) | done (IR beam only) |
| `Jimkhana-XXXX` name and pairing (bonding), so that the timer remembers the phone | done |
