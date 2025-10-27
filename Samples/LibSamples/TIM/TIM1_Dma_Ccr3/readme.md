# TIM1_Dma_Ccr3

## Introduction

This demo shows the  TIM1's use DMA mode to update the contents of the TIM1_CCR3 register.

Configure TIM1 to output PWM in the program, and update TIM1_CCR3 by cyclically transmitting the data in data[2] through DMA.  

## Note

1. Connect the logic analyzer or oscilloscope to monitor the output signal of PA10.

## Run

The duty cycle of output PWM of PA10 pin is 50% and 10% alternately.  

