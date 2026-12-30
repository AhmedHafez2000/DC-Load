# DC-Load

A DC electronic load is a tool that acts as an adjustable dummy load. It is used to test power supplies and to mimic the behavior of specific loads. This device operates in three modes:

1. **Constant Current (CC)**
2. **Constant Power (CP)**
3. **Constant Resistance (CR)**

The device is built around an Arduino Nano-compatible board using the **LGT8F328P**, an enhanced Arduino-compatible microcontroller. Its 12-bit ADC provides more accurate measurements than the standard ATmega328P.

For more information about the LGT8F328P, see: https://github.com/AhmedHafez2000/Arduino-Nano-Clone-LGT8F328P

---

## Specifications

| Parameter | Value |
|-----------|-------|
| **Max Current** | 17 A |
| **Max Voltage** | 40 V |
| **Max Power** | 300 W (software-limited) |
| **Operating Modes** | CC, CP, CR |
| **Microcontroller** | LGT8F328P (12-bit ADC) |
| **Power Input** | 12V DC jack or USB-C |

> **Notes:**
> - The current and voltage limits are the maximum values that were calibrated and verified, due to limitations in the available test equipment. The hardware may support higher values, but they have not been tested or calibrated.
> - The maximum power is limited to 300 W in software for safety. Because 17 A × 40 V would exceed this, the full current and voltage maximums cannot be reached at the same time.

---

## Key Features

- **True Voltage Measurement:** Use the P4 pin header as a remote voltage sense input to measure the true source voltage without the drop across the wires. Before doing so, remove the jumper connecting the P1 pin header terminals.
- **Reverse Polarity Protection:** A built-in protection circuit isolates the power source in case of reversed connection and prevents damage.
- **USB-C PD/QC2 Support:** Test USB adapters and power banks by triggering the fast-charging protocols, so they can be tested under every supported condition.
- **Active Cooling:** The MOSFET heatsink is cooled by 12V PWM fans, with speed controlled according to the MOSFET temperature.

---

## Usage

### Testing Procedure

1. Power on the device by connecting the upper USB-C port or by connecting the DC jack to a 12V source.
2. Press the **right button once** to cycle through the modes and select the desired one.
3. **Hold** the **left button** (or the rotary encoder button) to enter setting mode.
4. Turn the rotary encoder to change the value.
5. Press the **left button once** to move between digits.
6. **Hold** the **left button** to exit setting mode.
7. Connect the power source under test to the test terminals.
8. **Hold** the **right button** to start or stop the test.

### USB-C Test

1. Connect the jumper on the **P5** pin header, next to the USB-C port, to enable the port.
2. Connect the USB-C port to the USB power source you want to test.
3. Trigger the USB Power Delivery protocol using the red DIP switches (9V, 12V, 15V, 20V). **Slide only one switch at a time.**
4. Follow the steps in the [Testing Procedure](#testing-procedure) to test the power source.

> ⚠️ **WARNING:** Do **not** connect anything to the input terminals while the USB-C test port is enabled!

---

## Notes

- All designs are made with home fabrication in mind, which is why wider traces are used wherever possible.
- Don't forget to connect the top and bottom by connecting vias and TH pads with jumpers inside them as they are not plated.
- The design has two variants. The fabricated one uses **rail-to-rail op-amps** for more accurate measurements.
- Components were chosen based on availability. You can change the package size as long as the component values stay the same.
- The MOSFETs **must** be mounted on a large, actively cooled heatsink with PWM fans.
- There are wire jumpers **must** be added to the board their locations are in Jumper_Location1 and Jumper_Location2 images in Photos folder.
- You have to burn the **Calibration** code **DC_Load_CAL** first to get the right reading in voltage and current measurement.

---

## What's New

See the [changelog](CHANGELOG.md) for the latest updates.

---

## DIY Sample
![](https://github.com/AhmedHafez2000/DC-Load/blob/main/Photos/IMG_4.jpg?raw=true)
![](https://github.com/AhmedHafez2000/DC-Load/blob/main/Photos/IMG_5.jpg?raw=true)
![](https://github.com/AhmedHafez2000/DC-Load/blob/main/Photos/IMG_9.jpg?raw=true)
![](https://github.com/AhmedHafez2000/DC-Load/blob/main/Photos/IMG_PD.jpg?raw=true)
![](https://github.com/AhmedHafez2000/DC-Load/blob/main/Photos/IMG_wat.jpg?raw=true)

---


## 2D PCB
![2D PCB](https://github.com/AhmedHafez2000/DC-Load/blob/main/PCB/2D-Top.png?raw=true)
![2D PCB](https://github.com/AhmedHafez2000/DC-Load/blob/main/PCB/2D-Bot.png?raw=true)

---

## 3D PCB
![3D PCB](https://github.com/AhmedHafez2000/DC-Load/blob/main/PCB/3D-Top.png?raw=true)
![3D PCB](https://github.com/AhmedHafez2000/DC-Load/blob/main/PCB/3D-Bot.png?raw=true)