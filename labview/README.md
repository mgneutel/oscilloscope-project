# LabVIEW Virtual Instrument

Virtual instrument (`LabVIEW11.vi`) implementing the PC front-end and signal-processing back-end for the **Oscilloscope Project** (Digital Instrumentation, FCT NOVA).

## Key Capabilities
- **Serial Communication (`115200 bps` via NI-VISA):** Connects to the Arduino UNO, sends sampling rate commands (`'a'`–`'e'`) and manual LED control commands (`'f'`–`'i'` + `'0'`/`'1'`), and monitors communication status with a `COM Error` / 5 s alert.
- **Signal Scaling & Real-Time Metrics:** Converts 8-bit samples (`0–255`) to `0–5 V` and computes frequency, mean voltage, RMS voltage, peak-to-peak voltage, maximum, and minimum over the last `1000` samples.
- **Waveform Detection & Thresholding:** Classifies signals (square, sinusoidal, triangular, or unidentified) using the AC RMS-to-amplitude relationship and supports threshold control alongside potentiometer readings from `A1`.
- **Data Export:** Exports acquired signal data (`2000` samples) to `.xlsx` files.

## How to Run
1. Upload the Arduino firmware (`firmware/Arduino_v8 (1).ino`) to the Arduino UNO first and close the Arduino IDE Serial Monitor so the COM port is free.
2. Open `LabVIEW11.vi` in **LabVIEW** (with **NI-VISA** installed).
3. Select the Arduino UNO **VISA resource name** (COM port), configure the desired sampling rate, and run the VI.
