/*-----------------------------------------------

------------------------------------------------*/
#include "stm32f10x.h" //包含头文件，一般情况不需要改动，头文件包含特殊功能寄存器的定义
#include "sys.h"
#include "bsp_delay.h"

#ifndef __DAC0832_H__
#define __DAC0832_H__
#define  uchar  unsigned  char
#define  uint   unsigned  int


#define DAC0832_DATA_PORT    	GPIOD		              /* GPIO端口 */
#define DAC0832_DATA_CLK 	    RCC_APB2Periph_GPIOD		/* GPIO端口时钟 */
#define DAC0832_DATA_PIN		  GPIO_Pin_All			        

#define DAC0832_CS_PORT    	GPIOC			              /* GPIO端口 */
#define DAC0832_CS_CLK 	    RCC_APB2Periph_GPIOC		/* GPIO端口时钟 */
#define DAC0832_CS_PIN		  GPIO_Pin_8			        

#define DAC0832_WR_PORT    	GPIOC			              /* GPIO端口 */
#define DAC0832_WR_CLK 	    RCC_APB2Periph_GPIOC		/* GPIO端口时钟 */
#define DAC0832_WR_PIN		  GPIO_Pin_9	



#define DAC0832_CS     PCout(8)
#define DAC0832_WR     PCout(9)
//#define DATI   PCout(8)
//#define DATO   GPIO_ReadInputDataBit(DATO_GPIO_PORT,DATO_GPIO_PIN)

void DAC0832_GPIO_Config(void);
void write_0832(uchar DA_data);
   
#endif
