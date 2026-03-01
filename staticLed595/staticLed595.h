/*-----------------------------------------------
 
  引脚定义如下：1-VSS 2-VDD 3-V0 4-RS 5-R/W 6-E 7-14 DB0-DB7 15-BLA 16-BLK
------------------------------------------------*/
#include "stm32f10x.h"  //包含头文件，一般情况不需要改动，头文件包含特殊功能寄存器的定义


#ifndef __staticLed595_H__
#define __staticLed595_H__
#include "sys.h"
#define  uchar  unsigned  char
#define  uint   unsigned  int
//sbit DAT=P1^5;   
//sbit CLK=P1^6;
//sbit ST=P1^7;



/* 定义LED连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
#define HC595_CLK_PORT      GPIOC
#define HC595_CLK_CLK  RCC_APB2Periph_GPIOC
#define HC595_CLK_PIN  GPIO_Pin_8

#define HC595_ST_PORT      GPIOC
#define HC595_ST_CLK  RCC_APB2Periph_GPIOC
#define HC595_ST_PIN  GPIO_Pin_9

#define HC595_DIN_PORT      GPIOC
#define HC595_DIN_CLK  RCC_APB2Periph_GPIOC
#define HC595_DIN_PIN  GPIO_Pin_10		        




#define ST      PCout(9)
#define CLK     PCout(8)
#define DAT     PCout(10)

void display(uchar *buf,uchar len);
void HC595_GPIO_Config(void);
#endif


