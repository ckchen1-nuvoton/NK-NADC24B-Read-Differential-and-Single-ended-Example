/******************************************************************************
 * @file     main.c
 * @version  V1.00
 * @brief    This sample code uses NADC24 analog-to-digital converter and M254
 *           microcontroller with different weighing sensors to quickly develop
 *           applications such as weighing scales, counting scales, bench scales,
 *           and refrigerant scales.
 * SPDX-License-Identifier: Apache-2.0
 * @copyright (C) 2023 Nuvoton Technology Corp. All rights reserved.
 ******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include "NuMicro.h"
#include "NADC24B_Driver.h"
#include "arm_math.h"

/*---------------------------------------------------------------------------------------------------------*/
/* Define                                                                                                  */
/*---------------------------------------------------------------------------------------------------------*/
#define CALI_NADC24                         0x00
#define INIT_NADC24                         0x01

#define ADC_CH0                     				0x1C
#define ADC_CH1                     				0xE0
#define ADC_CH2_CH3                  				0x24
#define ADC_CH4_CH5                  				0x48
#define ADC_CH6															0x7C

#define SETTLING_TIME												0x05
#define FULL_RANGE 													8388608.0
#define HALF_RANGE 													4194304.0

/*---------------------------------------------------------------------------------------------------------*/
/* Global variables                                                                                        */
/*---------------------------------------------------------------------------------------------------------*/
static uint32_t u32AdcData = 0;
static int32_t  s32AdcData = 0;
static uint32_t Setting_Time = 0;
static uint32_t Channel_Count = 0;

/*---------------------------------------------------------------------------------------------------------*/
/* Functions                                                                                               */
/*---------------------------------------------------------------------------------------------------------*/
void SYS_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init System Clock                                                                                       */
    /*---------------------------------------------------------------------------------------------------------*/

    /* Enable HIRC clock */
    CLK_EnableXtalRC(CLK_PWRCTL_HIRCEN_Msk);

    /* Waiting for HIRC clock ready */
    CLK_WaitClockReady(CLK_STATUS_HIRCSTB_Msk);

    /* Select HCLK clock source as HIRC and and HCLK clock divider as 1 */
    CLK_SetHCLK(CLK_CLKSEL0_HCLKSEL_HIRC, CLK_CLKDIV0_HCLK(1));

    /* Set both PCLK0 and PCLK1 as HCLK */
    CLK->PCLKDIV = CLK_PCLKDIV_APB0DIV_DIV1 | CLK_PCLKDIV_APB1DIV_DIV1;

    /* Select UART module clock source as HIRC and UART module clock divider as 1 */
    CLK_SetModuleClock(UART0_MODULE, CLK_CLKSEL1_UART0SEL_HIRC, CLK_CLKDIV0_UART0(1));

    /* Select PCLK0 as the clock source of SPI0 */
    CLK_SetModuleClock(SPI0_MODULE, CLK_CLKSEL2_SPI0SEL_PCLK1, MODULE_NoMsk);

    /* Enable UART peripheral clock */
    CLK_EnableModuleClock(UART0_MODULE);

    /* Enable SPI0 peripheral clock */
    CLK_EnableModuleClock(SPI0_MODULE);

    /*---------------------------------------------------------------------------------------------------------*/
    /* Init I/O Multi-function                                                                                 */
    /*---------------------------------------------------------------------------------------------------------*/

    /* Set GPA multi-function pins for UART0 RXD and TXD */
    SYS->GPB_MFPH = (SYS->GPB_MFPH & ~SYS_GPB_MFPH_PB12MFP_Msk) | SYS_GPB_MFPH_PB12MFP_UART0_RXD;
    SYS->GPB_MFPH = (SYS->GPB_MFPH & ~SYS_GPB_MFPH_PB13MFP_Msk) | SYS_GPB_MFPH_PB13MFP_UART0_TXD;

    /* Setup SPI0 multi-function pins */
    SYS->GPA_MFPL &= ~(SYS_GPA_MFPL_PA0MFP_Msk | SYS_GPA_MFPL_PA1MFP_Msk | SYS_GPA_MFPL_PA2MFP_Msk | SYS_GPA_MFPL_PA3MFP_Msk);
    SYS->GPA_MFPL |= SYS_GPA_MFPL_PA0MFP_SPI0_MOSI | SYS_GPA_MFPL_PA1MFP_SPI0_MISO | SYS_GPA_MFPL_PA2MFP_SPI0_CLK | SYS_GPA_MFPL_PA3MFP_SPI0_SS ;
		
    /* NADC24 Ready Pin  */
    GPIO_SetMode(PA, BIT4, GPIO_MODE_INPUT);

    /* Enable SPI0 clock pin (PA2) schmitt trigger */
    PA->SMTEN |= GPIO_SMTEN_SMTEN2_Msk;

    /* Update System Core Clock */
    /* User can use SystemCoreClockUpdate() to calculate SystemCoreClock and CyclesPerUs automatically. */
    SystemCoreClockUpdate();
}

void SPI_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init SPI                                                                                                */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Configure as a master, clock idle low, 8-bit transaction, drive output on falling clock edge and latch input on rising edge. */
    /* Set IP clock divider. SPI clock rate = 5MHz */
    SPI_Open(SPI0, SPI_MASTER, SPI_MODE_0, 8, 5000000);
}

/*---------------------------------------------------------------------------------------------------------*/
/* Main function                                                                                           */
/*---------------------------------------------------------------------------------------------------------*/
int main(void)
{
	
		uint8_t i, u8RegVal;
		float f32_volt;
	
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Init System, IP clock and multi-function I/O. */
    SYS_Init();

    /* Configure UART0: 115200, 8-bit word, no parity bit, 1 stop bit. */
    UART_Open(UART0, 115200);

    /* Init SPI */
    SPI_Init();

	  /* Initial NADC24B */
		Reset_NADC24B();
    NADC24B_Cali_and_Initial();

    /* IO Interrupt */
    GPIO_SetMode(PA, BIT4, GPIO_MODE_INPUT);
    GPIO_EnableInt(PA, 4, GPIO_INT_FALLING);
    NVIC_EnableIRQ(GPA_IRQn);

    /* Print */
    printf("This example for NK-NADC24F.\n");
    printf("CPU @ %d Hz\n\n", SystemCoreClock);
		
		printf(" Read ADC value based on status flag\n");
		printf(" Read Channel 1 ( Single-End Mode )\n");
		printf(" Read Channel 2 & 3 (Differential Mode)\n");
		printf(" Read Channel 4 & 5 (Differential Mode)\n");
		printf(" Read Channel 6 ( Single-End Mode )\n\n");
		
		/* Auto-Report Data*/
		SPI_Send_ADC_Commnad(ADC_START_CONVERSION_CMD);	
		
    while (1)
    {
			
				/*******************************************************************/
				/* Read Channel 0 ( Single-End Mode ) */
				SPI_SetChannel(ADC_CH0);

				/* Wait for Status Bit 0 to be High */
				Setting_Time = 0; 
				while (Setting_Time < SETTLING_TIME) 
				{
						if (SPI_ReadReg_Bank1(REG_ADDR_ADC_STATUS) & 0x01) // Check Status Bit 0
						{
								Setting_Time++;
						}
				}

				/* Read ADC Data transfer to voltage */
				s32AdcData = -1 * SPI_ReadADCData(ADC_CH0);
				f32_volt = ((float)(s32AdcData + HALF_RANGE) / FULL_RANGE) * 2.4;
				printf("CH[0] = %.2f V\n", f32_volt);
				/*******************************************************************/
				
				/*******************************************************************/
				/* Read Channel 1 ( Single-End Mode ) */
				SPI_SetChannel(ADC_CH1);

				/* Wait for Status Bit 0 to be High */
				Setting_Time = 0; 
				while (Setting_Time < SETTLING_TIME) 
				{
						if (SPI_ReadReg_Bank1(REG_ADDR_ADC_STATUS) & 0x01) // Check Status Bit 0
						{
								Setting_Time++;
						}
				}

				/* Read ADC Data transfer to voltage */
				s32AdcData = SPI_ReadADCData(ADC_CH1);
				f32_volt = ((float)(s32AdcData + HALF_RANGE) / FULL_RANGE) * 2.4;
				printf("CH[1] = %.2f V\n", f32_volt);
				/*******************************************************************/
				
				/*******************************************************************/
				/* Read Channel 2 & Channel 3 (Differential Mode) */
				SPI_SetChannel(ADC_CH2_CH3);

				/* Wait for Status Bit 0 to be High */
				Setting_Time = 0; 
				while (Setting_Time < SETTLING_TIME) 
				{
						if (SPI_ReadReg_Bank1(REG_ADDR_ADC_STATUS) & 0x01) // Check Status Bit 0
						{
								Setting_Time++;
						}
				}

				/* Read ADC Data transfer to voltage */
				s32AdcData = SPI_ReadADCData(ADC_CH2_CH3);
				f32_volt = ((float)s32AdcData / HALF_RANGE) * 1.2;
				printf("CH[2&3] = %.2f V\n", f32_volt);
				/*******************************************************************/
				
				/*******************************************************************/
				/* Read Channel 4 & Channel 5 (Differential Mode) */
				SPI_SetChannel(ADC_CH4_CH5);

				/* Wait for Status Bit 0 to be High */
				Setting_Time = 0; 
				while (Setting_Time < SETTLING_TIME) 
				{
						if (SPI_ReadReg_Bank1(REG_ADDR_ADC_STATUS) & 0x01) // Check Status Bit 0
						{
								Setting_Time++;
						}
				}

				/* Read ADC Data transfer to voltage */
				s32AdcData = SPI_ReadADCData(ADC_CH4_CH5);
				f32_volt = ((float)s32AdcData / HALF_RANGE) * 1.2;
				printf("CH[4&5] = %.2f V\n", f32_volt);
				/*******************************************************************/
				
				/*******************************************************************/
				/* Read Channel 6 ( Single-End Mode ) */
				SPI_SetChannel(ADC_CH6);

				/* Wait for Status Bit 0 to be High */
				Setting_Time = 0; 
				while (Setting_Time < SETTLING_TIME) 
				{
						if (SPI_ReadReg_Bank1(REG_ADDR_ADC_STATUS) & 0x01) // Check Status Bit 0
						{
								Setting_Time++;
						}
				}

				/* Read ADC Data transfer to voltage */
				s32AdcData = -1 * SPI_ReadADCData(ADC_CH6);
				f32_volt = ((float)(s32AdcData + HALF_RANGE) / FULL_RANGE) * 2.4;
				printf("CH[6] = %.2f V\n", f32_volt);
				/*******************************************************************/
	
				
				printf("------------------\n");
				
    }
}

/*** (C) COPYRIGHT 2023 Nuvoton Technology Corp. ***/

