#include "stm32f10x.h" 

#include "ADC0809.h"
#include "bsp_delay.h"
uchar temp;
void ADC0809_DATA_IN(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IN_FLOATING;// GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_DATA_PORT, &GPIO_InitStructure);	
}

void ADC0809_DATA_OUT(void)
{
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
//		RCC_APB2PeriphClockCmd( LCD1602_DATA_CLK , ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_DATA_PORT, &GPIO_InitStructure);	
}
void write_adc0809(void)
{
	ADC0809_DATA_OUT();
	ADC0809_CS=0;
	delay_us(100);
	DataOut=0;
	ADC0809_WR=0;
	delay_us(100);
	ADC0809_WR=1;
	delay_us(100);
	ADC0809_CS=1;
}
uchar read_adc0809(void)
{
	uchar ad;
	ADC0809_DATA_IN();
	ADC0809_CS=0;
	delay_us(100);
	ADC0809_RD=0;
	delay_us(100);
	ad=DataIn;	
	ADC0809_RD=1;
	delay_us(100);
	ADC0809_CS=1;
	return (ad);
}
uchar read_0809(uchar add)
{ 
	ADC0809_WR=1;
	ADC0809_RD=1;
	switch(add){
		case 0: ADD_A=0;ADD_B=0;ADD_C=0;break; //选择通道0
		case 1: ADD_A=1;ADD_B=0;ADD_C=0;break; //选择通道0
		case 2: ADD_A=0;ADD_B=1;ADD_C=0;break; //选择通道0
		case 3: ADD_A=1;ADD_B=1;ADD_C=0;break; //选择通道0
		case 4: ADD_A=0;ADD_B=0;ADD_C=1;break; //选择通道0
		case 5: ADD_A=1;ADD_B=0;ADD_C=1;break; //选择通道0
		case 6: ADD_A=0;ADD_B=1;ADD_C=1;break; //选择通道0
		case 7: ADD_A=1;ADD_B=1;ADD_C=1;break; //选择通道0
		default:break;
	}
	write_adc0809();
	while(EOC!=0);
	temp=read_adc0809();
	return(temp);   	
}


void ADC0809_GPIO_INIT(void)
{
	/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( ADC0809_DATA_CLK | ADD_A_CLK|ADD_B_CLK|ADD_C_CLK|ADC0809_CS_CLK|ADC0809_WR_CLK|ADC0809_RD_CLK|ADC0809_EOC_CLK | RCC_APB2Periph_AFIO, ENABLE);
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_DATA_PORT, &GPIO_InitStructure);		
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADD_A_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADD_A_PORT, &GPIO_InitStructure);	

		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADD_B_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADD_B_PORT, &GPIO_InitStructure);	
		
			/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADD_C_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADD_C_PORT, &GPIO_InitStructure);	
		
			/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_CS_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_CS_PORT, &GPIO_InitStructure);	
		
					/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_WR_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_WR_PORT, &GPIO_InitStructure);
		
					/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_RD_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_RD_PORT, &GPIO_InitStructure);
		
		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IN_FLOATING;// GPIO_Mode_IPU; 
					/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = ADC0809_EOC_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(ADC0809_EOC_PORT, &GPIO_InitStructure);
}




