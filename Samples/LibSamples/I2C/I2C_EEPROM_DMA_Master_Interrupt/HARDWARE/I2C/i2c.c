////////////////////////////////////////////////////////////////////////////////
/// @file    i2c.c
/// @author  AE TEAM
/// @brief    In window comparator mode,The transformation results are detected
///           Set the threshold value from 0 to 3V, and connect PB6 and PA0 with
///           jumper cap to see the effect.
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
#define _I2C_C_

// Files includes
#include "i2c.h"


////////////////////////////////////////////////////////////////////////////////
/// @addtogroup MM32_Hardware_Abstract_Layer
/// @{

////////////////////////////////////////////////////////////////////////////////
/// @addtogroup BKP
/// @{

////////////////////////////////////////////////////////////////////////////////
/// @addtogroup BKP_Exported_Functions
/// @{

u8 gTxBuff[8] = {0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 1, 2};
u8 gRxBuff[8] ;
vs8 gRxFlag;

////////////////////////////////////////////////////////////////////////////////
/// @brief  This function of DMA1_Channel2_3_IRQHandler.
/// @note   None.
/// @param  None.
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void DMA1_Channel2_3_IRQHandler()
{
    if(DMA_GetITStatus(DMA1_IT_TC3)) {
        gRxFlag = 1;
        DMA_ClearITPendingBit(DMA1_IT_TC3);
    }
}



////////////////////////////////////////////////////////////////////////////////
/// @brief  I2C GPIO configuration
/// @param  None.
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
static void I2C1_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_AHBPeriphClockCmd(I2C1_SDA_BUSCLK, ENABLE);
    RCC_AHBPeriphClockCmd(I2C1_SCL_BUSCLK, ENABLE);
    GPIO_PinAFConfig(I2C1_SCL_PORT, I2C1_SCL_AFSOURCE, I2C1_SCL_AFMODE);
    GPIO_PinAFConfig(I2C1_SDA_PORT, I2C1_SDA_AFSOURCE, I2C1_SDA_AFMODE);
    GPIO_InitStruct.GPIO_Pin  = I2C1_SCL_PIN;
    //Set GPIO spped
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_20MHz;
    //Keep the bus free which means SCK & SDA is high
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(I2C1_SCL_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin  = I2C1_SDA_PIN;
    GPIO_Init(I2C1_SDA_PORT, &GPIO_InitStruct);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief    Set the device address
/// @note     None.
/// @param    I2Cx:where x can be 1 or 2 to select the I2C peripheral
/// @param    deviceaddr:device address.
/// @retval   None.
////////////////////////////////////////////////////////////////////////////////
void I2C_SetDeviceAddr(I2C_TypeDef* I2Cx, u8 deviceaddr)
{
    //Disable I2C
    I2C_Cmd(I2Cx, DISABLE);
    //Set the device address
    I2C_Send7bitAddress(I2Cx, deviceaddr);
    //Enable I2C
    I2C_Cmd(I2Cx, ENABLE);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  Serial port initialization configuration
/// @note   None.
/// @param  Speed: I2C_CR_STD
///         ClockSpeed:0-100k, not support 400k.
///         deviceaddr:I2C own address
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
static void I2C_MasterModeInit(u16 Speed, u32 ClockSpeed, u8 deviceaddr)
{
    I2C_InitTypeDef I2C_InitStruct;
    RCC_APB1PeriphClockCmd(RCC_APB1ENR_I2C1, ENABLE);

    I2C_DeInit(I2C1);
    I2C_InitStruct.I2C_Mode = I2C_CR_MASTER;
    I2C_InitStruct.I2C_OwnAddress = deviceaddr;
    I2C_InitStruct.I2C_Speed = Speed;
    I2C_InitStruct.I2C_ClockSpeed = ClockSpeed;
    I2C_Init(I2C1, &I2C_InitStruct);
    I2C_Cmd(I2C1, ENABLE);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  Serial port initialization configuration
/// @note
/// @param  : deviceaddr(device address).
///           Speed: I2C_CR_STD/I2C_CR_FAST
///           ClockSpeed:0-100k/400k
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
void I2C_DMA_NVIC_Init(void)
{
    I2C1_NVIC_Init();
    I2C1_GPIO_Config();
    I2C_MasterModeInit(I2C_CR_FAST, 400000, EEPROM_ADDR);
    I2C_SetDeviceAddr(I2C1, EEPROM_ADDR);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  UART Trasmit by DMA mode initialize
/// @note   first note input memory address and receive bytes counter.
/// @param  None.
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
static void EEPROM_DMA_TxInit(u8* tx_buf, u16 size)
{
    DMA_InitTypeDef DMA_InitStruct;
    //DMA_Channel_TypeDef* dma_rxch;
    DMA_Channel_TypeDef* dma_txch;
//    dma_rxch  =  DMA1_Channel3;
    dma_txch  =  DMA1_Channel2;
    RCC_AHBPeriphClockCmd(RCC_AHBENR_DMA1, ENABLE);
    DMA_DeInit(dma_txch);
    DMA_StructInit(&DMA_InitStruct);
    // Initialize the DMA_PeripheralBaseAddr member
    DMA_InitStruct.DMA_PeripheralBaseAddr = I2C1_BASE + 0x10;
    // Initialize the DMA_MemoryBaseAddr member
    DMA_InitStruct.DMA_MemoryBaseAddr = (u32)tx_buf;
    // Initialize the DMA_DIR member
    DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralDST;
    // Initialize the DMA_BufferSize member
    DMA_InitStruct.DMA_BufferSize = size;
    // Initialize the DMA_PeripheralInc member
    DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    // Initialize the DMA_MemoryInc member
    DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable ;
    // Initialize the DMA_PeripheralDataSize member
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
    // Initialize the DMA_MemoryDataSize member
    DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    // Initialize the DMA_Mode member
    DMA_InitStruct.DMA_Mode = DMA_Mode_Normal;
    // Initialize the DMA_Priority member
    DMA_InitStruct.DMA_Priority = DMA_Priority_Low;
    // Initialize the DMA_M2M member
    DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;
    DMA_InitStruct.DMA_Auto_reload = DMA_Auto_Reload_Disable;
    DMA_Init(dma_txch, &DMA_InitStruct);
    DMA_Cmd(dma_txch, ENABLE);
    // Enable DMA transmission
    I2C1->DMA |= TDMAE_SET;
    //Waiting for the completion of DMA transmission
    while(!DMA_GetFlagStatus(DMA1_FLAG_TC2));
    DMA_Cmd(dma_txch, DISABLE);
    // Disable DMA transmission
    I2C1->DMA &= ~TDMAE_SET;
}
////////////////////////////////////////////////////////////////////////////////
/// @brief  NVIC I2C1 Config
/// @note   None.
/// @param  None.
/// @retval None.
////////////////////////////////////////////////////////////////////////////////
static void I2C1_NVIC_Init(void)
{
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = DMA1_Channel2_3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPriority = 0x02;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief    Use DMA receive data.
/// @note     None.
/// @param    size:Number of data
/// @param    rx_buf:receive data buff
/// @retval   None.
////////////////////////////////////////////////////////////////////////////////
static void EEPROM_DMA_RxInit(u8* rx_buf, u16 size)
{
    u32 ui_Tdata = 0x100;
    DMA_InitTypeDef DMA_InitStruct;
    DMA_Channel_TypeDef* dma_rxch;
    DMA_Channel_TypeDef* dma_txch;
    dma_rxch  =  DMA1_Channel3;
    dma_txch  =  DMA1_Channel2;
    RCC_AHBPeriphClockCmd(RCC_AHBENR_DMA1, ENABLE);
    //Disable DMA transmission
    I2C1->DMA |= RDMAE_SET | TDMAE_SET;
    DMA_DeInit(dma_rxch);
    DMA_StructInit(&DMA_InitStruct);
    // Initialize the DMA_PeripheralBaseAddr member
    DMA_InitStruct.DMA_PeripheralBaseAddr = I2C1_BASE + 0x10;
    // Initialize the DMA_MemoryBaseAddr member
    DMA_InitStruct.DMA_MemoryBaseAddr = (u32)rx_buf;
    // Initialize the DMA_DIR member
    DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralSRC;
    // Initialize the DMA_BufferSize member
    DMA_InitStruct.DMA_BufferSize = size;
    // Initialize the DMA_PeripheralInc member
    DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    // Initialize the DMA_MemoryInc member
    DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable ;
    // Initialize the DMA_PeripheralDataSize member
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    // Initialize the DMA_MemoryDataSize member
    DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    // Initialize the DMA_Mode member
    DMA_InitStruct.DMA_Mode = DMA_Mode_Normal;
    // Initialize the DMA_Priority member
    DMA_InitStruct.DMA_Priority = DMA_Priority_Low;
    // Initialize the DMA_M2M member
    DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;
    DMA_InitStruct.DMA_Auto_reload = DMA_Auto_Reload_Disable;
    DMA_Init(dma_rxch, &DMA_InitStruct);
    DMA_Cmd(dma_rxch, ENABLE);
    DMA_ITConfig(dma_rxch, DMA_IT_TC, ENABLE);
    I2C_DMACmd(I2C1, ENABLE);

    DMA_DeInit(dma_txch);
    // Initialize the DMA_PeripheralBaseAddr member
    DMA_InitStruct.DMA_PeripheralBaseAddr = I2C1_BASE + 0x10;
    // Initialize the DMA_MemoryBaseAddr member
    DMA_InitStruct.DMA_MemoryBaseAddr = (u32)&ui_Tdata;
    // Initialize the DMA_DIR member
    DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralDST;
    // Initialize the DMA_BufferSize member
    DMA_InitStruct.DMA_BufferSize = size;
    // Initialize the DMA_PeripheralInc member
    DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    // Initialize the DMA_MemoryInc member
    DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Disable  ;
    // Initialize the DMA_PeripheralDataSize member
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
    // Initialize the DMA_MemoryDataSize member
    DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Word;
    // Initialize the DMA_Mode member
    DMA_InitStruct.DMA_Mode = DMA_Mode_Normal;
    // Initialize the DMA_Priority member
    DMA_InitStruct.DMA_Priority = DMA_Priority_Low;
    // Initialize the DMA_M2M member
    DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;
    DMA_InitStruct.DMA_Auto_reload = DMA_Auto_Reload_Disable;
    DMA_Init(dma_txch, &DMA_InitStruct);
    DMA_Cmd(dma_txch, ENABLE);
    while(gRxFlag == 0) ;
    DMA_Cmd(dma_rxch, DISABLE);
    I2C1->DMA &= ~(RDMAE_SET | TDMAE_SET);
}
////////////////////////////////////////////////////////////////////////////////
/// @brief    I2C use DMA send data
/// @note     None.
/// @param    device_id:Slave address
/// @param    mem_byte_addr:Write data
/// @param    tx_count:Number of data
/// @param    tx_data:data
/// @retval   None.
////////////////////////////////////////////////////////////////////////////////
static void EEPROM_DMA_Write(u16 tx_count, u8* tx_data )
{
    u8 byte = 0;
    EEPROM_DMA_TxInit((u8*)&byte, 1);
    EEPROM_DMA_TxInit(tx_data, tx_count);
    while(!(I2C1->SR & 0x4));
    I2C_GenerateSTOP( I2C1, ENABLE );
}
////////////////////////////////////////////////////////////////////////////////
/// @brief    I2C use DMA receive data
/// @note     None.
/// @param    device_id:Slave address 
/// @param    mem_byte_addr:Write data
/// @param    rx_count:Number of data
/// @param    rx_data:data
/// @retval   None.
////////////////////////////////////////////////////////////////////////////////
static void EEPROM_DMA_Read(u16 rx_count, u8* rx_data )
{
    u8 byte = 0;
    EEPROM_DMA_TxInit((u8*)&byte, 1);
    EEPROM_DMA_RxInit(rx_data, rx_count);
    while(!(I2C1->SR & 0x4));
    I2C_GenerateSTOP( I2C1, ENABLE );
}
////////////////////////////////////////////////////////////////////////////////
/// @brief    I2C DMA NVIC test
/// @note     Write and read data from EEPROM.
/// @param    None.
/// @retval   None.
////////////////////////////////////////////////////////////////////////////////
void I2C_DMA_NVIC_Test(void)
{
    u32 i = 10000;
    EEPROM_DMA_Write(8, gTxBuff );
    while(i--);
    for(i = 0; i < 8 ; i ++) {
        printf("TX data%d is: %x \r\n", i, gTxBuff[i]);
    }
    EEPROM_DMA_Read( 8, gRxBuff );
    for(i = 0; i < 8; i++) {
        printf("RX data%d is  : %x \r\n", i, gRxBuff[i]);
    }
    printf("i2c1 dma test over\r\n");
}

/// @}

/// @}

/// @}
