# Arduino UNO Firmware

Firmware (`Arduino_v8 (1).ino`) responsible for analog signal acquisition, threshold reading, LED indication, and serial communication with LabVIEW at **115200 bps**.

## Key Functions
- **Signal Acquisition (`A0`):** Reads the input signal (10-bit ADC converted to 8-bit `0–255` resolution) according to the selected sampling rate (`2`, `100`, `500`, or `1000 S/s`).
- **Threshold Reading (`A1`):** Samples the potentiometer every `250 ms` (`4 S/s`, mapped to `0–255`) to set the hardware trigger/comparison threshold.
- **LED Control (`Pins 2–5`):** Drives four status LEDs (`220 Ω` series resistors) both automatically based on waveform/threshold conditions and manually via serial commands (`'f'`–`'i'` + `'0'`/`'1'`).

## How to Upload
1. Open `Arduino_v8 (1).ino` in the **Arduino IDE**.
2. Select **Arduino UNO** under *Tools > Board* and the corresponding COM port under *Tools > Port*.
3. Click **Upload** before starting the LabVIEW Virtual Instrument.
