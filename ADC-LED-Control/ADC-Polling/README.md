# LED scanner with ADC polling

Turn one knob to change the time between LED steps. The light travels from D8 to D11 and back without pausing twice at either end.

![Running LED sequence on the breadboard](Media/demo.gif)

[Full demo, silent MP4](Media/demo.mp4) · [Setup photo](Media/setup.webp) · [Firmware](Core/Src/main.c) · [CubeMX configuration](ADC-Polling.ioc)

## Wiring

![Potentiometer and LED connections](Media/wiring.svg)

| Function | Nucleo header | MCU pin |
| --- | --- | --- |
| Speed, 10 kΩ wiper | A0 | PA0 / ADC1 IN0 |
| LEDs 1–4 | D8, D9, D10, D11 | PA9, PC7, PB6, PA7 |
| Onboard LD2 | D13 | PA5 |

Connect the outer terminals of each potentiometer to 3V3 and GND. Each output drives one red LED through its own 220 Ω resistor. Connect all cathodes to GND.

## How it works

ADC1 uses 12-bit right-aligned samples. For a raw speed reading from 0 to 4095, the firmware computes:

```c
uint32_t interval_ms = 50U + (950U * raw) / 4095U;
```

Multiplying first preserves the fractional part until the final integer division. Readings of 0, 2048 and 4095 give 50, 525 and 1000 ms per step.

The CPU starts one ADC1 conversion on PA0, polls for completion, reads the result and stops the ADC. It then lights one LED for the calculated interval using `HAL_Delay()`. A knob adjustment takes effect at the next step.

**Try it.** Watch D8 → D9 → D10 → D11 → D10 → D9 → D8. Move A0 from the grounded end toward 3.3 V. The sequence should slow from about 50 ms to 1 s per step.

**Before regenerating code** This project's `main.c` is handwritten. Build the checked-in sources directly. Back up the file before generating from CubeMX because regeneration can replace the application logic.

## Build and run

1. Open STM32CubeIDE. Choose **File → Import → General → Existing Projects into Workspace**.
2. Select the `ADC-Polling` folder containing `.project` and finish the import.
3. Connect the NUCLEO-F401RE through ST-LINK, build the project and run it.

The project includes its HAL and CMSIS drivers. Clock settings are 84 MHz SYSCLK and 21 MHz ADC clock with 480 sampling cycles. The prototype was demonstrated on a NUCLEO-F401RE.
