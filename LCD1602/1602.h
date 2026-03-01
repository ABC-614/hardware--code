/*-----------------------------------------------
  名称：LCD1602.h
  论坛：www.doflye.net
  编写：shifang
  日期：2009.5
  修改：无
  内容：
  引脚定义如下：1-VSS 2-VDD 3-V0 4-RS 5-R/W 6-E 7-14 DB0-DB7 15-BLA 16-BLK
------------------------------------------------*/
#include "stm32f10x.h" //包含头文件，一般情况不需要改动，头文件包含特殊功能寄存器的定义
#include "sys.h"
#include "bsp_delay.h"
#define uchar unsigned char
#define uint unsigned int
#ifndef __1602_H__
#define __1602_H__

/* 定义LED连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
#define LCD1602_DATA_PORT    	GPIOD		              /* GPIO端口 */
#define LCD1602_DATA_CLK 	    RCC_APB2Periph_GPIOD		/* GPIO端口时钟 */
#define LCD1602_DATA_PIN			  GPIO_Pin_All			        

#define LCD1602_RS_PORT    	  GPIOC			              /* GPIO端口 */
#define LCD1602_RS_CLK 	      RCC_APB2Periph_GPIOC		/* GPIO端口时钟 */
#define LCD1602_RS_PIN		    GPIO_Pin_8

#define LCD1602_RW_PORT    	  GPIOC			              /* GPIO端口 */
#define LCD1602_RW_CLK 	      RCC_APB2Periph_GPIOC		/* GPIO端口时钟 */
#define LCD1602_RW_PIN		    GPIO_Pin_9

#define LCD1602_EN_PORT    	  GPIOC			              /* GPIO端口 */
#define LCD1602_EN_CLK 	      RCC_APB2Periph_GPIOC		/* GPIO端口时钟 */
#define LCD1602_EN_PIN		    GPIO_Pin_10

#define RS PCout(8)
#define RW PCout(9)
#define EN PCout(10)

#define DataPort    *((unsigned volatile int*)0x4001140C)  //GPIOD_ODR    0x4001140C				
#define DataPIN     *((unsigned volatile int*)0x40011408)  //GPIOD_IDR

void DispStr(unsigned char x,unsigned char y,unsigned char *ptr);
void DispNChar(unsigned char x,unsigned char y, unsigned char n,unsigned char *ptr);
void LocateXY(unsigned char x,unsigned char y);
void Disp1Char(unsigned char x,unsigned char y,unsigned char data1);
void LcdReset(void);
void LcdWriteCommand(unsigned char cmd,unsigned char chk);
void LcdWriteData( unsigned char data1 );
void WaitForEnable(void);
void LcdClear(void);
void LCD1602_GPIO_INIT(void);
void LCD1602_DATA_IN(void);
void LCD1602_DATA_OUT(void);
	

#define LCD_Init          LcdReset
#define LCD_Write_Char    Disp1Char
#define LCD_Write_String  DispStr
#define LCD_Clear         LcdClear
   
#endif
