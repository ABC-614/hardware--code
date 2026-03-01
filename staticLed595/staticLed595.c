
#include "staticLed595.h"

void display(uchar *buf,uchar len)
{   
	uchar c,x; 
	ST=0;
	for(x=0;x<len;x++)
	{
		for(c=0;c<8;c++)
		{   
			CLK=0;
			if((buf[x]&0x01)==0x01)
			{
				DAT=1;
			}
			else
			{
				DAT=0;
			}
			CLK=1;
			buf[x]>>=1;
		}
	}	
	ST=1;
	ST=0;
}

void HC595_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;

		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( HC595_CLK_CLK | HC595_ST_CLK|HC595_DIN_CLK , ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = HC595_CLK_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(HC595_CLK_PORT, &GPIO_InitStructure);	
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = HC595_ST_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(HC595_ST_PORT, &GPIO_InitStructure);		

		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = HC595_DIN_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(HC595_DIN_PORT, &GPIO_InitStructure);	
		
		ST=0;
		CLK=0;
		DAT=0;
}








