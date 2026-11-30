# Oscilloscope Project (Arduino UNO + LabVIEW)

Real-time electrical signal acquisition, visualization, and analysis system developed for the **Digital Instrumentation** course at **FCT NOVA**.

## Features
- Analog signal acquisition on pin `A0` (10-bit ADC converted to 8-bit `0–255` resolution and scaled to `0–5 V` in LabVIEW).
- Configurable sampling rates: `2`, `100`, `500`, or `1000 S/s` (plus stop acquisition command).
- Real-time computation of frequency, mean voltage, RMS voltage, peak-to-peak voltage, maximum, and minimum over the last `1000` samples.
- Threshold handling via potentiometer on `A1` (`0–255`, sampled every `250 ms` / `4 S/s`) and LabVIEW controls, waveform classification, and LED status indication on pins `2–5`.
- Communication loss alert (`COM Error` / 5 s warning) and `.xlsx` data export (`2000` samples).

## Repository Structure
- `firmware/Arduino_v8 (1).ino` — Arduino UNO acquisition, threshold reading, LED control, and serial communication firmware (`115200 bps`).
- `labview/LabVIEW11.vi` — LabVIEW Virtual Instrument for VISA serial communication, real-time metrics, waveform detection, and `.xlsx` export.
- `hardware/breadboard_setup.md` — Breadboard connections and pinout documentation.
- `docs/RelatorioID_70675_70616_70585.pdf` — Final course report (in Portuguese).

## Hardware & Software
- Arduino UNO and USB cable
- 4 LEDs and 4 `220 Ω` current-limiting resistors
- Potentiometer and jumper wires
- Signal generator and bench oscilloscope (for validation)
- Arduino IDE and LabVIEW (with NI-VISA)

## Serial Protocol (`115200 bps`)
- **Acquisition / sampling rate:** `'a'` (`2 S/s`), `'b'` (`100 S/s`), `'c'` (`500 S/s`), `'d'` (`1000 S/s`), `'e'` (stop acquisition).
- **Manual LED control (pins `2–5`):** first character `'f'`, `'g'`, `'h'`, or `'i'`, followed by `'1'` (on) or `'0'` (off).
