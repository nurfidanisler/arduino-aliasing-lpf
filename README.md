# Aliasing and a Software Anti-Aliasing Filter with Arduino

## Goal
To show that a tone above half the sampling frequency appears at a false frequency (aliasing), and to suppress it with a digital low-pass filter applied before decimation.

## Hardware
Arduino Uno and a microphone sound sensor (analog out -> A0, VCC -> 5V, GND -> GND). Sound source: tones played from a phone held close to the microphone.

![Setup and Serial Monitor output](setup_and_output.png)

## Method
- ADC reference: 1.1 V (`INTERNAL`)
- Amplitude at 1000 Hz measured with the Goertzel algorithm
- Experiment 2: 8000 Hz sampling, decimation by 2 (to 4000 Hz), 1-4-6-4-1 FIR filter

## Results (amplitude read at 1000 Hz, ADC units)

### Experiment 1: fs = 5000 Hz
| Tone | Reading | Comment |
|---|---|---|
| Silence | ~0.0 | |
| 1000 Hz | 3-4 | real signal |
| 4000 Hz | 7.5-8.5 | aliasing: 5000 - 4000 = 1000 Hz |
| 2000 Hz | 0.04-0.08 (1-2 in the first run) | |

### Experiment 2: fs = 4000 Hz (decimated)
| Tone | Unfiltered | Filtered | Remaining (approx.) | Theory |
|---|---|---|---|---|
| Silence | ~0.0 | ~0.0 | | |
| 1000 Hz | 1.8-2.0 | 1.5-1.6 | 80% | 73% |
| 3000 Hz | 4-5 | 0.5-0.6 | 12% | 2% |

## Verification tests

### Synthetic sine (filter and Goertzel code only, no ADC, amplitude 100)
| Tone | Unfiltered | Filtered |
|---|---|---|
| 1000 Hz | 100 | 73 |
| 3000 Hz | 100 | 2 |

### Volume level (3000 Hz, phone in the same position)
| Volume | Unfiltered | Filtered | Remaining (approx.) |
|---|---|---|---|
| Full | 6.5-7.5 | 0.6-0.7 | 9% |
| Half | 1.3-1.4 | 0.03-0.04 | 3% |

## Discussion and limitations
- The filter code agrees with theory. The excess residual at 3000 Hz largely disappears at half volume, which points to nonlinear distortion at high volume. Its source (phone speaker, sensor amplifier or ADC clipping) has not been isolated.
- A software filter does not fully replace an analog anti-aliasing filter: components above 4000 Hz still alias during the 8000 Hz sampling.
- The frequency response of the phone speaker and the sensor was not measured, so amplitudes of different tones cannot be compared directly.
