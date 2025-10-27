# TIM1_DMA_UPData

## Introduction

This demo shows the  TIM's  DMA update feature.
Update the contents of the TIM1_CCR1, TIM1_CCR2, and TIM1_CCR3 registers when an update event occurs. 
TIM1 generates a fixed-cycle PWM in the program, and DMA is used to change the duty cycle of the PWM. Every time the timer generates an overflow event (that is, the count is completed), it requests a DMA to carry a piece of data. The data is arranged in the data[] array to generate the required timing.

## Note

1. Connect the logic analyzer or oscilloscope to monitor the output signal of PA8, PA9, PA10.

## Run

PWM duty cycle output of each channel:

OC1 output PWM duty cycle is 20% and 80% (TIM1_CH1,  PA8)
OC2 output PWM duty cycle is 30% and 70% (TIM1_CH2,  PA9)
OC3 output PWM duty cycle is 40% and 60% (TIM1_CH3,  PA10)

