# UART_Interrupt

## Introduction

This demo shows the UART's interrupt feature.. 
After the RXD of UART receives the data, it sends the same data through TXD by interrupt method.

Only sending 10 data in the program will trigger the interrupt.

## Run

Send '1234567890' to MCU by serial debuggin assistant XCOM, and XCOM receive '1234567890'.

Shown as follows:  

→◇1234567890 
←◆1234567890

