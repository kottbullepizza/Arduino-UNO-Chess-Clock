# Arduino-UNO-Chess-Clock
This repository contains the source code for a fully working Arduino UNO over-the-board chess clock. You can find the wiring schematic along with gifs and images below.

<img width="450" height="333" alt="arduino-chess-clock-explaination" src="https://github.com/user-attachments/assets/8841b84f-b238-44b7-80ab-1140a13c9d0f" />
<img width="450" height="333" alt="arduino-chess-clock-explaination" src="https://github.com/user-attachments/assets/31574aa4-5f2a-447e-81e9-941759294fee" />

## Description
The clock is initialized with three minutes per side, with an additional two-second increment per move (3+2 in chess clock notation). This can be changed by editing the (white/black)StartTime and (white/black)Inc in the code file. To start the clock, one of the sides simply presses their button, and the opponent's clock will start. The middle button pauses both clocks if pressed once. If it is then pressed a second time, it instead resets both clocks with a little animation to their initialized times. If a side's clock runs out of time, that side’s six LEDs will blink rapidly five times, and then the winning side's LEDs will pass a single lit LED back and forth ten times.

Like standard chess clocks work, once a side has pressed their clock they will not get the two-second increment by pressing their button again unless the opposing side has pressed over their clock first.

### PWM - Pulse Width Modulation
As there are six LEDs on each side of the clock and each side has three minutes to begin with, each lit LED represents 30 seconds. However, it should be noted that PWM (Pulse Width Modulation) is used to control the brightness of the last three LEDs (two red and one yellow) on both sides. Depending on how much time that side has left, the LED's brightness is used to represent how much of that half-minute is left. There were not enough PWM pins on the Arduino to do this for all six LEDs for both sides.

## Reset animation

<img width="600" height="338" alt="arduino-chess-clock-explaination" src="https://github.com/user-attachments/assets/5b60717c-5f54-41c1-a594-d1a2e67d377c" />

## Wiring diagram

<img width="607" height="694" alt="arduino-chess-clock-wiring-diagram" src="https://github.com/user-attachments/assets/d2d0db9b-9a15-48c7-8fac-ae2d7100ed0a" />

Could also be found here: https://app.cirkitdesigner.com/project/27f56e39-ff79-400f-b0ac-76398164ad55
