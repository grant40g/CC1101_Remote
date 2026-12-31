# CC1101 Button Remote

A single-button 315 MHz remote built with a Seeed Studio XIAO nRF52840 and a CC1101 radio module.

Press the button to transmit a recorded OOK signal. Hold it to repeat the recording. The remote enters low-power standby between transmissions and deep sleep after two minutes of inactivity.

## Features

- 315 MHz OOK transmission
- Tap to send one complete recording
- Hold to repeat; release to finish the current playback
- Green LED flashes during transmission
- CC1101 sleeps immediately after transmission
- MCU enters System OFF after two minutes of inactivity
- Button wakes the remote from deep sleep
- Powered by a 3.7 V LiPo battery

## Hardware

- [Seeed Studio XIAO nRF52840](https://www.seeedstudio.com/Seeed-XIAO-BLE-nRF52840-p-5201.html) — non-Sense version
- [CC1101 radio module with antenna](https://www.amazon.com/dp/B0H3P19CTS?th=1) — or a similar module with the same form factor
- [3.7 V 1,000 mAh LiPo battery](https://www.amazon.com/dp/B0DPZVBKMY?th=1)
- [Momentary push button](https://www.amazon.com/dp/B07X8S99RH?th=1) — or similar
- [1.25 mm two-pin connectors](https://www.amazon.com/dp/B0B2D8R9CX?th=1) — or similar
- [315 MHz antenna](https://www.amazon.com/dp/B0FB3L53T4?th=1) — optional; the antenna supplied with the CC1101 can be used, but a 315 MHz antenna may improve range

**CC1101 note:** The linked listing mentions 315 MHz support in its title but lists different frequency ranges in its description. Verify that the module and its RF matching are suitable for 315 MHz before purchasing.

## Wiring

### Power

| Connection | XIAO pin |
| --- | --- |
| LiPo positive | BAT+ |
| LiPo negative | BAT− / GND |
| CC1101 VCC | 3V3 |
| CC1101 GND | GND |

**Connect the CC1101 to 3.3 V only. Do not connect it directly to the battery or to 5 V. Verify battery polarity before connecting it.**

### CC1101

| XIAO | CC1101 |
| --- | --- |
| D8 | SCK |
| D0 | SO / MISO |
| D9 | SI / MOSI |
| D2 | CSN |
| D1 | GDO0 |
| 3V3 | VCC |
| GND | GND |

Leave GDO2 unconnected.

### Button

Connect the momentary button between **D10** and **GND**. The firmware enables the internal pull-up resistor.

If using a four-pin tactile switch, connect one pin from each internally connected pair.

## Software setup

1. Install the Arduino IDE.
2. Install **Seeed nRF52 Boards**, version **1.1.13**.
3. Select **Seeed XIAO nRF52840** as the board. Use the non-mbed board package and the non-Sense board.
4. Install **Adafruit SPIFlash** and its dependencies through the Arduino Library Manager.
5. Open the remote sketch, select the XIAO's port, and upload it.

The sketch uses SPI, HardwarePWM, and FreeRTOS from the board package. The SmartRC library is not required.

### Uploading after deep sleep

USB disconnects when the XIAO enters System OFF. To upload new firmware:

1. Double-press the reset button to enter the bootloader.
2. Select the bootloader's port in the Arduino IDE.
3. Upload the sketch.

## Operation

- **Tap:** Send one complete recording.
- **Hold:** Repeat the recording until the button is released.
- **Release:** Finish the current playback, then stop transmitting.
- **Standby:** The radio sleeps after transmission.
- **Deep sleep:** The MCU enters System OFF after two minutes of inactivity.
- **Wake:** Press the button to wake the remote and transmit.

The green LED flashes at approximately 5 Hz during playback and turns off in standby.

To change the idle timeout, update `IDLE_MS` in the sketch.

## Signal

The firmware transmits an embedded 315 MHz OOK recording at a nominal 0 dBm output setting. The recording contains 1,180 pulse intervals and takes approximately 791 ms to play.

To operate a different device, the embedded pulse data and radio settings may need to be changed.

## Power management

The firmware enables:

- CC1101 sleep after transmission
- Onboard flash power-down
- MCU DC/DC converter
- LED and PWM shutdown in standby
- MCU System OFF after the idle timeout

SPI remains initialized during the two-minute System ON standby period. The CPU remains active during playback.

Actual current consumption and battery runtime have not been measured.

## Project status

The button behavior, repeated transmission, LED, and sleep/wake behavior have been tested.

A Flipper capture retained the transition counts for all five frames. Frames 2–5 matched the expected pulse pattern; the first pulse was distorted at the start of the recording.

**Operation with the intended receiving device has not yet been tested.**

## CAD and enclosure

The repository includes the project files as they are added, including CAD and STL files for the enclosure.

Check fit and clearances before final assembly or printing. Printer settings and tolerances may affect the fit.

## License

The original project files are available for noncommercial use and modification:

- **Code:** [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0)
- **CAD files, STL files, and documentation:** [Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)](https://creativecommons.org/licenses/by-nc/4.0/)

Third-party libraries and other third-party materials remain subject to their respective licenses.

## Disclaimer

Use this project in accordance with local radio-frequency regulations. The project is provided as-is; verify the wiring, battery polarity, and operating conditions before use.
