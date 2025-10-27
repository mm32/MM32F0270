# COMP_CRV

## Introduction

This demo shows the  COMP's CRV featue.

Configure the comparator reference voltage source to select AVDD, and the external reference voltage to select 1/2AVDD as the reverse input. 
The PA1(COM1P_INP1) is used as a positive phase input. 
The variable 'ucA' gets the result of the comparator.

## Note

1. Connect PA1 to VCC or GND.

## Run

1. Connect PA1 to GND, the non-inverting input is smaller than the inverting input. The serial port with baud rate of 115200 prints out 'the result of the comparator is: 0'.
2. Connect PA1 to VCC, the non-inverting input is greater than the inverting input. The serial port with baud rate of 115200 prints out 'the result of the comparator is: 1'.
