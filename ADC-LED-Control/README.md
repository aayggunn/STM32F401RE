# ADC LED Control

I built two versions of a four-LED running light on the NUCLEO-F401RE to compare ADC polling with circular DMA. Both use the same LED outputs and a 10 kΩ potentiometer to adjust the step interval from 50 ms to 1 s. The DMA version adds a second knob to reverse direction while the sequence is running.

| [ADC polling](ADC-Polling/) | [Circular DMA](ADC-DMA/) |
| :---: | :---: |
| ![Single knob controlling LED speed](ADC-Polling/Media/demo.gif) | ![Two knobs controlling speed and direction](ADC-DMA/Media/demo.gif) |
| One ADC sample per LED step | Two channels sampled continuously |
| The light bounces at the ends | The light wraps around in the selected direction |
| [Source](ADC-Polling/Core/Src/main.c) · [Wiring](ADC-Polling/Media/wiring.svg) · [Video](ADC-Polling/Media/demo.mp4) | [Source](ADC-DMA/Core/Src/main.c) · [Wiring](ADC-DMA/Media/wiring.svg) · [Video](ADC-DMA/Media/demo.mp4) |

## Run either version

1. Follow the wiring diagram for the version you want to try. Use a separate 220 Ω resistor for each LED and a common ground.
2. In STM32CubeIDE, choose **File → Import → General → Existing Projects into Workspace** and select the corresponding project folder.
3. Connect the board via ST-LINK, build and run. Turn the speed knob toward 3.3 V to slow the light down.

Each project includes its own CubeMX configuration, HAL and CMSIS drivers. The project READMEs explain the timing calculation and how to test each input.
