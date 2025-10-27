////////////////////////////////////////////////////////////////////////////////
/// @file    lpuart_txrx_polling.h
/// @author  AE TEAM
/// @brief   THIS FILE PROVIDES ALL THE SYSTEM FIRMWARE FUNCTIONS.
////////////////////////////////////////////////////////////////////////////////
/// @attention
///
/// THE EXISTING FIRMWARE IS ONLY FOR REFERENCE, WHICH IS DESIGNED TO PROVIDE
/// CUSTOMERS WITH CODING INFORMATION ABOUT THEIR PRODUCTS SO THEY CAN SAVE
/// TIME. THEREFORE, MINDMOTION SHALL NOT BE LIABLE FOR ANY DIRECT, INDIRECT OR
/// CONSEQUENTIAL DAMAGES ABOUT ANY CLAIMS ARISING OUT OF THE CONTENT OF SUCH
/// HARDWARE AND/OR THE USE OF THE CODING INFORMATION CONTAINED HEREIN IN
/// CONNECTION WITH PRODUCTS MADE BY CUSTOMERS.
///
/// <H2><CENTER>&COPY; COPYRIGHT MINDMOTION </CENTER></H2>
////////////////////////////////////////////////////////////////////////////////


// Define to prevent recursive inclusion
#ifndef __LPUART_TXRX_POLLING_H
#define __LPUART_TXRX_POLLING_H
// Files includes
#include "hal_conf.h"
#include  "stdio.h"
#include "string.h"

#define LPUART_REC_LEN            200
#define EN_LPUART1_RX             1

#ifdef _LPUART_TXRX_POLLING_C_
#define GLOBAL







#else
#define GLOBAL extern







#endif



#undef GLOBAL



void LPUART_Polling_Init(void);

void LPUART_RxTx_Transmit_Test(void);
u8 Input_Byte(LPUART_TypeDef* lpuart);
void Output_Byte(LPUART_TypeDef* lpuart, u8 dat);
/// @}


/// @}

/// @}


////////////////////////////////////////////////////////////////////////////////
#endif
////////////////////////////////////////////////////////////////////////////////
