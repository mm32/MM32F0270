# UART_idleframe_Interrupt

## Introduction

This demo shows the UART's interrupt feature.. 
After the RXD of UART receives the data, it sends the same data through TXD by interrupt method.

Send byte is not more than 10.

## Run

Send '1234567890' to MCU by serial debuggin assistant , and show the receive data '1234567890'.

Shown as follows:  

→◇1234567890
←◆1234567890

→◇123456789
←◆123456789

→◇12345678
←◆12345678

