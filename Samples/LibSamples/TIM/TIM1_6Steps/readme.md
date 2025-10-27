# TIM1_6Steps

## Introduction

This demo shows the  TIM1's 6-step commutation feature.

## Note

1.Connect the logic analyzer or oscilloscope to monitor the output signal of PA8(TIM1_CH1),  PA9(TIM1_CH2),  PA10(TIM1_CH3), PB13(TIM1_CH1N), PB14(TIM1_CH2N), PB15(TIM1_CH3N).

## Run

Observe the output waveform, The six-step PWM output sequence is:  
(CC2N,CC1)-->(CC2N,CC3)-->(CC3,CC1N)-->(CC2,CC1N)-->(CC3N,CC2)-->(CC3N,CC1)  