# Arduino Code Refactor Demo: Pedestrian Crossing

A before-and-after example of cleaning up an Arduino sketch. Both versions drive the same circuit: a car traffic light, a pedestrian "walk" light, a push button and a beeper.

The **before** sketch is the kind of code clients often send: it runs, but it feels broken. The **after** sketch does the same job properly.

<!-- Add a GIF of the after version here:
![Demo](docs/demo.gif)
-->

## The problem in the "before" version

| Problem | What the user notices |
|---|---|
| Button read only once, right after `delay(5000)` | Pressing the button usually does nothing. You have to hold it at the right moment |
| Everything blocks on `delay()` | The board can't do anything else, and adding a feature means more delays |
| No debounce | One press can register twice on real hardware |
| Magic numbers and one-letter pin names (`r`, `bz`, `5000`) | Hard to read, easy to break when changing timings |
| Lights set by hand in every step | Easy to leave the wrong LED on after an edit |

## What changed in the "after" version

- **Non-blocking state machine:** `CARS GO → CARS SLOW → WALK → CLEAR`, timed with `millis()`
- **Button checked on every loop**, debounced, and the request is **remembered**, so a quick tap always works
- **Minimum green time** for cars, even if someone presses the button straight away
- **All pins and timings named in one place** at the top of the file
- **One `setLights()` function**, so each state sets every LED explicitly
- **Serial log** of every state change for easy debugging

Same hardware, same behaviour the client wanted, but now it responds instantly and is easy to extend.

## Circuit

| Part | Arduino Uno pin |
|---|---|
| Red LED (cars) + 220 Ω | 13 |
| Yellow LED (cars) + 220 Ω | 12 |
| Green LED (cars) + 220 Ω | 11 |
| White LED (walk) + 220 Ω | 10 |
| Buzzer | 8 |
| Push button (other leg to GND) | 2 (uses `INPUT_PULLUP`) |

## Try it in the simulator (no hardware needed)

1. Go to [wokwi.com](https://wokwi.com) → **New project** → **Arduino Uno**.
2. Replace `diagram.json` with the one from this repo.
3. Paste `before.ino` into `sketch.ino` and press **Play**. Tap the WALK button a few times. Most taps are ignored.
4. Now paste `after.ino` instead and press **Play** again. Every tap is picked up, and the Serial Monitor logs each step.

## Project structure

```
arduino-code-refactor-demo/
├── before.ino          # original, blocking version
├── after.ino           # refactored, non-blocking version
├── diagram.json        # Wokwi circuit (same for both)
└── README.md
```

## Need your Arduino code fixed?

I debug and clean up Arduino and ESP32 projects in C++: code that "almost works", missed button presses, freezing loops, messy sketches that are hard to extend.

- Fiverr: https://www.fiverr.com/saadqureshi07

## License

MIT
