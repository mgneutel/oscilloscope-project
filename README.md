# Oscilloscope Project (Arduino UNO + LabVIEW)

Real-time electrical signal acquisition, visualization, and analysis system developed for the **Digital Instrumentation** course at FCT NOVA.

## Features
- Analog acquisition on pin `A0` (10-bit to 8-bit conversion, scaled to `0–5 V` in LabVIEW).
- Configurable sampling rates: `2`, `100`, `500`, or `1000 S/s`.
- Real-time calculation of frequency, mean voltage, RMS voltage, peak-to-peak voltage, maximum, and minimum (over the last 1000 samples).
- Threshold adjustment (potentiometer on `A1` and LabVIEW control), waveform classification, and LED status indication (pins `2–5`).
- Communication loss alert (`COM Error` / 5 s warning) and `.xlsx` data export (2000 samples).

## Hardware & Software
- Arduino UNO and USB cable
- 4 LEDs and 4 `220 Ω` resistors
- Potentiometer and jumper wires
- Signal generator and oscilloscope (for validation)
- Arduino IDE and LabVIEW (with NI-VISA)

## Serial Protocol (`115200 bps`)
- **Sampling / acquisition:** `'a'` (2 S/s), `'b'` (100 S/s), `'c'` (500 S/s), `'d'` (1000 S/s), `'e'` (stop acquisition).
- **LEDs (pins 2–5):** first character `'f'`, `'g'`, `'h'`, or `'i'` and second character `'1'` (on) or `'0'` (off).
