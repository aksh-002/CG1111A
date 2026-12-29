# The A-maze-ing Race: Autonomous mBot Maze Solver

An autonomous maze-solving robot built on the Makeblock mBot (Arduino / MeMCore)
for NUS CG1111A. The robot drives through a maze while centering itself between
walls, and at each checkpoint it reads a coloured tile to decide its next move,
all on the mBot's onboard sensors with no external compute.

## How it works

The main loop (`amazing_race.ino`) alternates between two modes:

1. **Line checkpoints.** When the line sensor detects a black strip, the robot
   stops, reads the colour of the tile, and runs the manoeuvre mapped to that
   colour, then drives forward to clear the strip and resumes.
2. **Wall following.** Between checkpoints it drives forward and corrects course,
   nudging away from whichever side wall is too close.

### Colour sensing

Colour is read with a single LDR under three LEDs (blue, red, green) that are lit
one at a time. Each LED is switched through a 74LS139 decoder driven by two
select lines, so one sensor and two pins cover the full RGB read. Each channel is
sampled multiple times and averaged, with the first reading discarded to let the
LDR settle.

Classification uses a nearest-reference approach: the (B, R, G) reading is
compared against calibrated references by squared Euclidean distance, and the
closest colour wins. Readings beyond a distance threshold are rejected as
`UNKNOWN` so the robot fails safe instead of guessing.

### Colour to action

| Colour      | Action                                          |
|-------------|-------------------------------------------------|
| Red         | Turn left 90 degrees                            |
| Green       | Turn right 90 degrees                            |
| Orange      | U-turn away from the closer wall                |
| Pink        | Double left turn (left, forward, left)          |
| Light blue  | Double right turn (right, forward, right)        |
| White       | Finish: stop and play a short tune              |
| Unknown     | Stop (fail-safe)                                 |

### Wall following

The left wall is tracked with the ultrasonic sensor and the right wall with an IR
emitter and detector. To cancel ambient light, the IR reading is taken as the
difference between emitter-off and emitter-on samples, so only the reflected
signal counts. If a wall is within threshold the robot nudges the opposite way;
otherwise it drives straight.

### Pin-saving with the decoder

A 74LS139 decoder (`decoder.cpp`) takes two select lines and activates one of its
outputs, which is used to switch between the three colour LEDs and the IR emitter.
This keeps the whole sensing front end on a handful of pins.

## Project structure

| File                      | Responsibility                                        |
|---------------------------|-------------------------------------------------------|
| `amazing_race.ino`        | Main state loop: checkpoints, colour dispatch, walls  |
| `ldr.cpp` / `ldr.h`       | RGB read, averaging, colour classification            |
| `IRsensor.cpp` / `.h`     | IR difference method, right-wall detection            |
| `decoder.cpp` / `.h`      | 74LS139 output selection                              |
| `hardware.cpp` / `.h`     | Motors, ultrasonic, line sensor, buzzer               |
| `movement.cpp` / `.h`     | Forward, 90 and 180 turns, double turns, nudges       |

## Hardware

Makeblock mBot (MeMCore, Arduino Uno-based), Makeblock line follower, ultrasonic
sensor, LDR, IR emitter and detector, 74LS139 decoder, RGB LEDs, and the onboard
buzzer.

## Build and upload

1. Install the Arduino IDE and the Makeblock `MeMCore` / `Me` libraries.
2. Open `amazing_race.ino`.
3. Select the mBot board and serial port, then upload.

## Calibration

The colour references (in `ldr.cpp`), the wall thresholds, and the turn timings
(in `movement.cpp`) are tuned to a specific robot and arena lighting. Turns are
timing-based (open loop), so expect to recalibrate the LDR references and the turn
durations for your own setup before it runs cleanly.
