# Speed and direction control with circular DMA

Turn one knob to set the step interval and the other to reverse the running light. Direction changes take effect on the next step, starting from the LED that is already lit.

![Running LED sequence on the breadboard](Media/demo.gif)

[Full demo, silent MP4](Media/demo.mp4) · [Setup photo](Media/setup.webp) · [Firmware](Core/Src/main.c) · [CubeMX configuration](ADC-DMA.ioc)

## Wiring

![Potentiometer and LED connections](Media/wiring.svg)

| Function | Nucleo header | MCU pin |
| --- | --- | --- |
| Speed, 10 kΩ wiper | A0 | PA0 / ADC1 IN0 |
| Direction, 50 kΩ wiper | A1 | PA1 / ADC1 IN1 |
| LEDs 1–4 | D8, D9, D10, D11 | PA9, PC7, PB6, PA7 |
| Onboard LD2 | D13 | PA5 |

Connect the outer terminals of each potentiometer to 3V3 and GND. Each output drives one red LED through its own 220 Ω resistor. Connect all cathodes to GND.

## How it works

ADC1 uses 12-bit right-aligned samples. For a raw speed reading from 0 to 4095, the firmware computes:

```c
uint32_t interval_ms = 50U + (950U * raw) / 4095U;
```

Multiplying first preserves the fractional part until the final integer division. Readings of 0, 2048 and 4095 give 50, 525 and 1000 ms per step.

ADC1 scans PA0 and PA1 in that order. DMA2 Stream 0, Channel 0 writes two 16-bit samples into a circular buffer. Memory increment puts speed in `adcDegerleri[0]` and direction in `adcDegerleri[1]`. The samples are consecutive.

The main loop compares elapsed milliseconds from `HAL_GetTick()` with the current interval. It keeps reading the buffer while an LED is lit. The onboard LD2 mirrors the direction threshold.

| A1 reading | Sequence from D8 | LD2 |
| --- | --- | --- |
| 0–2047 | D8 → D9 → D10 → D11 → D8 | Off |
| 2048–4095 | D8 → D11 → D10 → D9 → D8 | On |

**Try it.** Set A0 near the midpoint. Turn A1 from one end to the other and watch LD2 change state. Then vary A0 with A1 held still. Near 2048, input noise may cause direction changes because this version uses a single threshold.

[DMA configuration](Core/Src/stm32f4xx_hal_msp.c) · [Interrupt handler](Core/Src/stm32f4xx_it.c)

## Build and run

1. Open STM32CubeIDE. Choose **File → Import → General → Existing Projects into Workspace**.
2. Select the `ADC-DMA` folder containing `.project` and finish the import.
3. Connect the NUCLEO-F401RE through ST-LINK, build the project and run it.

The project includes its HAL and CMSIS drivers. Clock settings are 84 MHz SYSCLK and 21 MHz ADC clock with 480 sampling cycles. The prototype was demonstrated on a NUCLEO-F401RE.
