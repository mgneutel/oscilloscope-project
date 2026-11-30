# Arduino UNO Firmware

Firmware (`Arduino_v8 (1).ino`) running on the **Arduino UNO** for analog signal acquisition, threshold potentiometer reading, LED driving, and serial communication at **115200 bps**.

## Key Functions
- **Signal Acquisition (`A0`):** Reads the analog input signal (10-bit ADC converted to 8-bit `0–255` resolution) at the configured sampling rate (`2`, `100`, `500`, or `1000 S/s`).
- **Threshold Reading (`A1`):** Samples the potentiometer every `250 ms` (`4 S/s`, mapped to `0–255`) for threshold/comparison handling.
- **LED Control (`Pins 2–5`):** Controls four status LEDs (`220 Ω` series resistors) according to the firmware logic and serial commands (`'f'`–`'i'` + `'0'`/`'1'`).

## How to Upload
1. Open `Arduino_v8 (1).ino` in the **Arduino IDE**.
2. Select **Arduino UNO** under *Tools > Board* and the corresponding COM port under *Tools > Port*.
3. Click **Upload** to flash the board.
