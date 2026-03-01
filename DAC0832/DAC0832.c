

#include "DAC0832.h"


void write_0832(uchar DA_data)
{ 
	DAC0832_CS=0;
	delay_ms(1);
	GPIO_Write(DAC0832_DATA_PORT,DA_data);
	DAC0832_WR=0;
		delay_ms(1);
	__NOP();__NOP();__NOP();__NOP();
	DAC0832_WR=1;
		delay_ms(1);
	DAC0832_CS=1;
}

void DAC0832_GPIO_Config(void)
{
/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( DAC0832_DATA_CLK | DAC0832_CS_CLK|DAC0832_WR_CLK , ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DAC0832_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DAC0832_DATA_PORT, &GPIO_InitStructure);		
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DAC0832_CS_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DAC0832_CS_PORT, &GPIO_InitStructure);	

		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DAC0832_WR_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DAC0832_WR_PORT, &GPIO_InitStructure);	
		DAC0832_CS=1;
		DAC0832_WR=1;
}





