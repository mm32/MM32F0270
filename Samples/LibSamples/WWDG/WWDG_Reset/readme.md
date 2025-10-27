# WWDG_Reset

## Introduction

This demo shows the  WWDG's reset feature.
After WWDG is started in the program, the dog feeding operation is executed in the loop. 

## Note

1. There is an ''WWDG_SetCounter(0x7e)'' in the while loop of the main function, and the program keeps feeding the dog. If want WWDG reset, mask "WWDG_SetCounter(0x7e)".

## Run

The program keeps feeding the dog without resetting, serial port print "uart ok!" once.

Mask the ’WWDG_SetCounter(0x7e);‘ in the while loop，the program don't feeding the dog, WWDG reset, serial port keeps printing "uart ok!".
