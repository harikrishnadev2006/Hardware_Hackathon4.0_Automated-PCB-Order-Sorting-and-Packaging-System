# Hardware_Hackathon4.0_Automated-PCB-Order-Sorting-and-Packaging-System
An ESP32-S3-powered automated PCB sorting and order-based packaging system featuring intelligent board classification, automated handling and real-time order monitoring.

Team 30 - ARTYX

<!-- ADD: demo video link -->
<!-- ADD: photo of the machine -->

## Problem
Small PCB makers pack boards for many customers at the same time, mostly by hand. If one board goes in the wrong box, one customer gets a wrong board and another gets one less.

## Who is it for
Small PCB fabs, assembly shops and college labs.

## What it does
You keep a board on the chute and it stops at the gate. Two laser beams check how long it is, the turntable brings the right box, then the gate opens and the board slides in.

| LDR 1 | LDR 2 | Goes to |
|---|---|---|
| light | light | Box A |
| blocked | light | Box B |
| light | blocked | Box C |
| blocked | blocked | does nothing |

After each board the turntable goes back to box A.

## Parts used
- Glyph ESP32-S3
- Our own PCB
- 28BYJ-48 stepper + ULN2003 driver
- MG90S servo
- 2 laser modules, 2 LDR modules
- 628ZZ bearing
- 5V 2A adapter, 220uF capacitor
- 3mm acrylic (laser cut) and 3D printed parts
- M3 screws and nuts

<!-- ADD: total cost -->

## Wiring
| Part | Header on PCB | GPIO |
|---|---|---|
| LDR 1 | J7 | 13 |
| LDR 2 signal | J3 | 1 |
| Stepper IN1-IN4 | J6 | 15, 16, 17, 18 |
| Servo signal | J13 | 8 |
| Servo 5V and GND | J4 | - |
| Lasers | J9, J10 | - |
| OLED SDA, SCL (optional) | J11 | 4, 5 |
| 5V in | J14 | - |

Servo was meant to go on J4 (GPIO 2) but that pin stopped working, so we moved the signal to J13.

LDR 2 was meant to go on J8 (GPIO 14). That did not work either, so its signal is on J3 now.

## How to build
1. Laser cut the files in `cad/laser_cut` (3mm acrylic) and print the ones in `cad/3d_print`.
2. Solder the headers on the PCB and check for shorts.
3. Join the two bases and fix the motor, hub and turntable.
4. Stick the 4 boxes on the turntable, 90 degrees apart.
5. Put the chute together, then add the laser holder, LDR holder and gate servo.
6. Wire it up using the table above.
7. Point each laser at its LDR and turn the small screw on the LDR module till it switches properly.
8. Install the ESP32Servo, Adafruit GFX and Adafruit SSD1306 libraries, then upload `firmware/pcb_sorter` from Arduino IDE (board: ESP32S3 Dev Module, USB CDC On Boot: Enabled).
9. Turn box A under the chute by hand, then switch it on.

`firmware/ARTYX_dashboard` is a separate sketch for showing box counts on a phone over WiFi. It is not joined with the main code yet.

## Files
- [PCB - KiCad files](pcb/kicad)
- [PCB - Gerbers](pcb/gerbers)
- [CAD - STEP](cad/step)
- [CAD - laser cut files](cad/laser_cut)
- [CAD - 3D print files](cad/3d_print)
- [Firmware](firmware)
- [FirmGen chat and screenshots](firmgen)

## FirmGen
We used FirmGen for the first tests on the board, the LED blink and the servo.

LED blink task list:

![LED blink task list](firmgen/led_blink_tasklist.png)

Servo chat export: [servo_chat.html](firmgen/servo_chat.html)

## Limitations
- Only checks length, so two orders with same size boards can't be told apart.
- Boards are kept by hand, one at a time.
- Box A has to be lined up by hand before starting.
- LDRs need adjusting if the room light changes.

## What went wrong
- The plate that held the boxes broke because the edges were too thin, so we fixed the boxes directly on the turntable.
- 6mm screws were too short for joining the bases, so we used 25mm ones.

<!-- ADD: photos, 4 to 6 with the team photo -->
<!-- ADD: team names -->
