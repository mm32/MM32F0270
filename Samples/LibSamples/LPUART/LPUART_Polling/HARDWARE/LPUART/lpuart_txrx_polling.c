////////////////////////////////////////////////////////////////////////////////
/// @file     lpuart_txrx_polling.c
/// @author   AE TEAM
/// @brief    PWM output.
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
#define _LPUART_TXRX_POLLING_C_

// Files includes
#include "delay.h"
#include "lpuart_txrx_polling.h"

////////////////////////////////////////////////////////////////////////////////
/// @addtogroup MM32_Example_Layer
/// @{
////////////////////////////////////////////////////////////////////////////////
/// @addtogroup MAIN
/// @{

////////////////////////////////////////////////////////////////////////////////
/// @addtogroup MAIN_Exported_Constants
/// @{

////////////////////////////////////////////////////////////////////////////////
/// @brief  LPUART1 Pin Config
/// @param  None
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void LPUART1_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;


    RCC_AHBPeriphClockCmd(RCC_AHBENR_GPIOA, ENABLE);

    GPIO_PinAFConfig(GPIOA, GPIO_PinSource4, GPIO_AF_3);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_3);

    //LPUART1_TX   GPIOA.4
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    //LPUART1_RX    GPIOA.5
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_FLOATING;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  Serial port initialization configuration
/// @note    It must be careful of the Chip Version.
/// @param  baudrate: Baud rate
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void LPUART_Polling_Init(void)
{
    LPUART_InitTypeDef init_struct;
    RCC_APB2PeriphClockCmd(RCC_APB2ENR_SYSCFG, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1ENR_PWR, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1ENR_BKP, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2ENR_LPUART1, ENABLE);

    PWR_BackupAccessCmd(ENABLE);
    RCC->BDCR |= RCC_BDCR_BDRST;
    RCC->BDCR &= ~RCC_BDCR_BDRST;
//    RCC->CFGR2 &= ~RCC_CFGR2_LPUARTSEL;
    RCC_LSEConfig(RCC_LSE_ON);
    DELAY_Ms(1000);
    while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET){}

    LPUART1_GPIO_Init();
    init_struct.LPUART_Clock_Source    = 0;
    init_struct.LPUART_BaudRate        = LPUART_Baudrate_9600;
    init_struct.LPUART_WordLength      = LPUART_WordLength_8b;
    init_struct.LPUART_StopBits        = LPUART_StopBits_1;
    init_struct.LPUART_Parity          = LPUART_Parity_No;
    init_struct.LPUART_MDU_Value       = 0x952;
    init_struct.LPUART_RecvEventCfg    = LPUART_RecvEvent_Start_Bit;

    LPUART_Init(LPUART1, &init_struct);
    LPUART_Cmd(LPUART1, ENABLE);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  received data.
/// @note   None.
/// @param  uart: UART1/UART2
/// @retval temp :data.
////////////////////////////////////////////////////////////////////////////////
u8 Input_Byte(LPUART_TypeDef* lpuart)
{
    u8 temp;
    while(1) {
        if(LPUART_GetFlagStatus(lpuart, LPUART_LPUSTA_RXF)) {
            //read LPUART_LPUSTA_RXF bit and clear
            temp = (u8)LPUART_ReceiveData(lpuart);
            break;
        }
    }
    if(temp == 0xd) {
        return 0;
    }
    return temp;
}

////////////////////////////////////////////////////////////////////////////////
/// @brief  send byte.
/// @note   None.
/// @param  dat(A byte data).
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void Output_Byte(LPUART_TypeDef* lpuart, u8 dat)
{
    while(!LPUART_GetFlagStatus(lpuart, LPUART_LPUSTA_TXE));
    LPUART_SendData(lpuart, dat);
}



////////////////////////////////////////////////////////////////////////////////
/// @brief  Output received data.
/// @note   None.
/// @param  uart: UART1/UART2
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void LPUART_RxTx_Transmit_Test(void)
{
    u8 temp = 0;
    u8 i;
    LPUART_Polling_Init();
    for(i = 0; i < 10; i++) {
        Output_Byte(LPUART1, 0x55);
    }
    while(1) {
        temp = Input_Byte(LPUART1);
        if(temp != 0) {
            Output_Byte(LPUART1, temp);
        }
    }

}


/// @}


/// @}

/// @}

