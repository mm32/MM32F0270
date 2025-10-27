# TIM_Sync_Prescaler

## Introduction

This demo shows the TIM's timer synchronization prescaler function.

Configuration TIM1 as the prescaler of TIM2. TIM1 is the master mode, the update event (100ms) of TIM1 is used as the trigger input, and TIM1 outputs a periodic signal at each update event.  TIM2 is configured as slave mode, select TIM1 trigger source as TIM1_TRGO, select external trigger mode 1.

TIM1 generates an update event every 1ms, and the TIM2 count increases by 1 until TIM2 generates an update event.

## Run

The level of LED1 is inverted every 100ms, and the level of LED2 is inverted once after the level of LED1 is inverted 20 times.

