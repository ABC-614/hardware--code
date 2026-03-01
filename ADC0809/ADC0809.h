/*-----------------------------------------------
 
  引脚定义如下：1-VSS 2-VDD 3-V0 4-RS 5-R/W 6-E 7-14 DB0-DB7 15-BLA 16-BLK
------------------------------------------------*/
#include "stm32f10x.h"  //包含头文件，一般情况不需要改动，头文件包含特殊功能寄存器的定义
#include "sys.h"

#ifndef __ADC0809_H__
#define __ADC0809_H__
#define  uchar  unsigned  char
#define  uint   unsigned  int

#define ADC0809_DATA_PORT    	GPIOE		              /* GPIO端口 */
#define ADC0809_DATA_CLK 	    RCC_APB2Periph_GPIOE		/* GPIO端口时钟 */
#define ADC0809_DATA_PIN		  GPIO_Pin_All			        

#define ADD_A_PORT    	GPIOB		              /* GPIO端口 */
#define ADD_A_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADD_A_PIN		    GPIO_Pin_2

#define ADD_B_PORT    	GPIOB		              /* GPIO端口 */
#define ADD_B_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADD_B_PIN		    GPIO_Pin_3

#define ADD_C_PORT    	GPIOB		              /* GPIO端口 */
#define ADD_C_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADD_C_PIN		    GPIO_Pin_4

#define ADC0809_CS_PORT    	GPIOB		              /* GPIO端口 */
#define ADC0809_CS_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADC0809_CS_PIN		  GPIO_Pin_5

#define ADC0809_WR_PORT    	GPIOB		              /* GPIO端口 */
#define ADC0809_WR_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADC0809_WR_PIN		  GPIO_Pin_6

#define ADC0809_RD_PORT    	GPIOB		              /* GPIO端口 */
#define ADC0809_RD_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADC0809_RD_PIN		  GPIO_Pin_7

#define ADC0809_EOC_PORT    	GPIOB		              /* GPIO端口 */
#define ADC0809_EOC_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define ADC0809_EOC_PIN		    GPIO_Pin_8


#define ADD_A     PBout(2)
#define ADD_B     PBout(3)
#define ADD_C     PBout(4)

#define ADC0809_CS PBout(5)
#define ADC0809_WR PBout(6)
#define ADC0809_RD PBout(7)
#define EOC        PBin(8)

#define DataOut    *((unsigned volatile int*)0x4001180C)  //GPIOE_ODR    				
#define DataIn     *((unsigned volatile int*)0x40011808)  //GPIOE_IDR

void ADC0809_GPIO_INIT(void);
unsigned char read_0809(uchar add);
   
#endif
