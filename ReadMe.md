# Tapper v1 (ext. power supply) setup information

Includes setup information, circuit schematic (see note below), and Arduino IDE code

1. Connect the main PCB to the external power supply block, turn it on using the green button, and adjust to supply 9 V. The dial on the left is for fine adjustment, and the right is for coarse adjustment (more sensitive).
2. Connect the Arduino on the breadboard to a 9V battery using the battery snap connector.
3. A red LED on the Arduino on the breadboard should turn on, and a green LED on the Arduino Uno on the PCB should turn on.
4. Can confirm the tappers are operational if you see a green light turn on at the head of the tapper. The spacing between each tap is quite long for operational purposes but for testing purposes Arduino IDE code is below (can adjust the time intervals at the top).
5. Should be operational! Set the tappers up so that the “pause/unpause recording” tapper is directly in the middle of the button on the screen. The “keep alive” tapper can be placed anywhere so long as it doesn’t interfere with operation of the pause/unpause tapper (so really anywhere but that button on the screen).

IF THE ORANGE, YELLOW, AND BLACK WIRES ARE DISCONNECTED FROM THE BREADBOARD:

- Black – ground (connect to ground)
- Pause — Data pin 8 (D8)
- Keep Alive — Data pin 9 (D9)