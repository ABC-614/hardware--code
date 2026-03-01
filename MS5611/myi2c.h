#ifndef __MYI2C_H__
#define __MYI2C_H__
#include "sys.h"

//IO方向设置
#define	sad_OUT() { GPIO_InitTypeDef  GPIO_InitStructure;GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;GPIO_InitStructure.GPIO_Mode =GPIO_Mode_Out_PP;GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; GPIO_Init(GPIOC, &GPIO_InitStructure);}
#define	sad_IN() { GPIO_InitTypeDef  GPIO_InitStructure;GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; GPIO_Init(GPIOC, &GPIO_InitStructure);}              

//IO操作函数	 
#define I2C_SCL    PCout(3) //SCL
#define I2C_SDA    PCout(4) //SDA	 
#define read_SDA   PCin(4)  //输入SDA 

//IIC所有操作函数
void I2C_Init(void);                //初始化IIC的IO口				 
void I2C_Start(void);				//发送IIC开始信号
void I2C_Stop(void);	  			//发送IIC停止信号
void I2C_Send_Byte(u8 txd);			//IIC发送一个字节
u8 I2C_Read_Byte(u8 ack);//IIC读取一个字节
u8 I2C_Wait_Ack(void); 				//IIC等待ACK信号
void I2C_Ack(void);					//IIC发送ACK信号
void I2C_NAck(void);				//IIC不发送ACK信号

void I2C_Write_One_Byte(u8 daddr,u8 addr,u8 data);
u8 I2C_Read_One_Byte(u8 daddr,u8 addr);	 
u8 I2C_Readkey(u8 I2C_Addr);

u8 I2C_ReadOneByte(u8 I2C_Addr,u8 addr);
u8 I2CwriteByte(u8 dev, u8 reg, u8 data);
u8 I2CwriteBytes(u8 dev, u8 reg, u8 length, u8* data);
u8 I2CwriteBits(u8 dev,u8 reg,u8 bitStart,u8 length,u8 data);
u8 I2CwriteBit(u8 dev,u8 reg,u8 bitNum,u8 data);
u8 I2CreadBytes(u8 dev, u8 reg, u8 length, u8 *data);

#endif

//------------------End of File----------------------------














