/**************************************************************************//**
 * @file     lcdzone.h
 * @version  V1.00
 * @brief    RHE6616TP01(8-COM, 40-SEG, 1/4 Bias) LCD zone header file
 *
 * SPDX-License-Identifier: Apache-2.0
 * @copyright (C) 2022 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#ifndef __LCDZONE_H
#define __LCDZONE_H

#ifdef __cplusplus
extern "C"
{
#endif

/** @addtogroup Library Library
  @{
*/

/** @addtogroup LCDLIB LCD Library
  @{
*/

/** @addtogroup LCDLIB_EXPORTED_CONSTANTS LCD Zone Exported Constants
  @{
*/
/*---------------------------------------------------------------------------------------------------------*/
/*  Digit Zone Constant Definitions                                                                        */
/*---------------------------------------------------------------------------------------------------------*/
#define ZONE_SevenSeg_DIGIT										0


/*---------------------------------------------------------------------------------------------------------*/
/*  COM and SEG Position of Symbol Constant Definitions                                                    */
/*---------------------------------------------------------------------------------------------------------*/
#define SYMBOL_Battery							((17)<<4 | (3)<<0)
#define SYMBOL_ZERO									((17)<<4 | (0)<<0)
#define SYMBOL_TARE									((18)<<4 | (3)<<0)
#define SYMBOL_lb										((20)<<4 | (3)<<0)
#define SYMBOL_g										((20)<<4 | (2)<<0)
#define SYMBOL_kg										((20)<<4 | (1)<<0)
#define SYMBOL_oz										((20)<<4 | (0)<<0)
#define SYMBOL_SIGN									((17)<<4 | (1)<<0)
#define SYMBOL_FIRST								((17)<<4 | (2)<<0)
#define SYMBOL_P1										((4)<<4 | (0)<<0)
#define SYMBOL_P2										((6)<<4 | (0)<<0)
#define SYMBOL_P3										((8)<<4 | (0)<<0)
#define SYMBOL_P4										((10)<<4 | (0)<<0)
#define SYMBOL_P5										((12)<<4 | (0)<<0)
#define SYMBOL_P6										((14)<<4 | (0)<<0)


/*@}*/ /* end of group LCDLIB_EXPORTED_CONSTANTS */



/** @addtogroup LCDLIB_EXPORTED_STRUCTS LCD Zone Exported Structs
  @{
 */
typedef struct
{
    unsigned char   u8LCDDispTableNum;          /*!< LCD Display Table Number */
    unsigned char   u8GetLCDComSegNum;          /*!< LCD Com Seg Table Number */
    unsigned short  *pu16LCDDispTable;          /*!< LCD Display Table Pointer */
    unsigned char   *pu8GetLCDComSeg;           /*!< LCD Com Seg Table Pointer */

} LCD_ZONE_INFO_T;

/*@}*/ /* end of group LCDLIB_EXPORTED_STRUCTS */



/** @addtogroup LCDLIB_EXPORTED_CONSTANTS LCD Zone Exported Constants
  @{
*/

#define ZONE_SevenSeg_DIG_CNT										6
#define ZONE_SevenSeg_SEG_NUM										7



/*@}*/ /* end of group LCDLIB_EXPORTED_CONSTANTS */


/** @addtogroup LCDLIB_EXPORTED_STRUCTS LCD Zone Exported Structs
  @{
 */

/**************************************************************************//**
*
* Defines each text's segment (alphabet+numeric) in terms of COM and SEG numbers,
* Using this way that text segment can be consisted of each bit in the
* following bit pattern:
*
*              A
*         -----------
*         |\   |   /|
*         F G  H  I B
*         |  \ | /  |
*         --J-- --K--
*         |   /| \  |
*         E  L M  N C
*         | /  |   \|
*         -----------
*              D
*
*              0
*         -----------
*         |\   |   /|
*        5| 6  7  8 |1
*         |  \ | /  |
*         --9-- -10--
*         |   /| \  |
*        4| 11 12 13|2
*         | /  |   \|
*         -----------
*              3
*
*****************************************************************************/


/**************************************************************************//**
*
* Defines each text's segment (numeric) in terms of COM and BIT numbers,
* Using this way that text segment can be consisted of each bit in the
* following bit pattern:
*
*         ---A---
*         |     |
*         F     B
*         |     |
*         ---G---
*         |     |
*         E     C
*         |     |
*         ---D---
*
*         ---0---
*         |     |
*         5     1
*         |     |
*         ---6---
*         |     |
*         4     2
*         |     |
*         ---3---
*
*****************************************************************************/

static const char acSevenSegDigitRawData[ZONE_SevenSeg_DIG_CNT][ZONE_SevenSeg_SEG_NUM][2] =
{
	{
		{3, 4}, 		{2, 4}, 		{1, 4}, 		{0, 1}, 		{1, 1}, 		{3, 1}, 		{2, 1}, 
	},
	{
		{3, 6}, 		{2, 6}, 		{1, 6}, 		{0, 5}, 		{1, 5}, 		{3, 5}, 		{2, 5}, 
	},
	{
		{3, 8}, 		{2, 8}, 		{1, 8}, 		{0, 7}, 		{1, 7}, 		{3, 7}, 		{2, 7}, 
	},
	{
		{3, 10}, 		{2, 10}, 		{1, 10}, 		{0, 9}, 		{1, 9}, 		{3, 9}, 		{2, 9}, 
	},
	{
		{3, 12}, 		{2, 12}, 		{1, 12}, 		{0, 11}, 		{1, 11}, 		{3, 11}, 		{2, 11}, 
	},
	{
		{3, 14}, 		{2, 14}, 		{1, 14}, 		{0, 13}, 		{1, 13}, 		{3, 13}, 		{2, 13}, 
	},
};

/**************************************************************************//**
*
* Defines segments for the alphabet - ASCII table 0x20 to 0x7A
* Bit pattern below defined for alphabet (text segments)
*
*****************************************************************************/


/**************************************************************************//**
* Defines segments for the numeric display
*****************************************************************************/

static const unsigned short auSevenSegDigitMap[] =
{
    0x3F, /* 0 */
    0x06, /* 1 */
    0x5B, /* 2 */
    0x4F, /* 3 */
    0x66, /* 4 */
    0x6D, /* 5 */
    0x7D, /* 6 */
    0x07, /* 7 */
    0x7F, /* 8 */
    0x6F, /* 9 */
};

static const LCD_ZONE_INFO_T g_LCDZoneInfo[] =
{
		{ZONE_SevenSeg_DIG_CNT,			ZONE_SevenSeg_SEG_NUM,			(unsigned short *)auSevenSegDigitMap,			(unsigned char *)acSevenSegDigitRawData},

};

/*@}*/ /* end of group LCDLIB_EXPORTED_STRUCTS */

/*@}*/ /* end of group LCDLIB */
    
/*@}*/ /* end of group Library */
    
#ifdef __cplusplus
}
#endif
    
#endif  /* __LCDZONE_H */