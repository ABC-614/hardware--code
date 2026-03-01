#include "tlc2543.h"
//#include "delay.h"

u8 Select_channel[11]={ 0x08,0x18,0x28,0x38,0x48,0x58,0x68,0x78,0x88,0x98,0xa8}; 
u16 ad;
static u8 i;

u16 read2543(u8 port)
{
		ad=0;
	port=Select_channel[port];
//	while(EOC==0);
		CS=1;
		delay_us(10);
	CS=0;
	CLK_2543=0;
	for(i=0;i<12;i++)
	{
//		{if(D_Out) 
//			ad|=0x01;}
		if(port&0x80)
		{D_In=1;}
		else
		{D_In=0;}
		if(D_Out) ad|=0x01;

		CLK_2543=1;
		port<<=1;
		ad<<=1;
//		if(D_Out) ad|=0x01;
		CLK_2543=0;
		}
//	delay_us(10);
		CS=1;	
	ad>>=1;
	return(ad);

}
void TLC_IO(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_12;	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure); 
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10|GPIO_Pin_11;	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOC, &GPIO_InitStructure); 
	
}
