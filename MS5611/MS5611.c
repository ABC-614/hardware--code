#include "ms5611.h"

u8 exchange_Pres_num[8];//压力数据
u8 exchange_Temp_num[8];//温度数据

u16 Cal_C[7];  //用于存放PROM中的8组数据
long int D1_Pres,D2_Temp; // 存放数字压力和温度
float Pressure=0;				//温度补偿大气压
double dT,Temperature,Temperature2;//实际和参考温度之间的差异,实际温度,中间值
double OFF,SENS;  //实际温度抵消,实际温度灵敏度

//=========================================================
//******MS561101BA程序********
//=========================================================

void MS561101BA_RESET(void)//如数据读不出来，或程序跑不下去，请注释掉此处while(IIC_Wait_Ack());
{	
	I2C_Start();
	I2C_Send_Byte(MS561101BA_SlaveAddress);
	//while(IIC_Wait_Ack());
	delay_us(100);
	I2C_Send_Byte(MS561101BA_RST);
	//while(IIC_Wait_Ack());
	delay_us(100);
	I2C_Stop();
}

//从PROM读取出厂校准数据
void MS561101BA_PROM_READ(void)
{
	u16 d1,d2;
	u8 i;
	for(i=0;i<=6;i++)
	{
		I2C_Start();
		I2C_Send_Byte(MS561101BA_SlaveAddress);
		while(I2C_Wait_Ack());
		I2C_Send_Byte((MS561101BA_PROM_RD+i*2));
		while(I2C_Wait_Ack());

		I2C_Start();
		I2C_Send_Byte(MS561101BA_SlaveAddress+0x01);
		while(I2C_Wait_Ack());
		d1=I2C_Read_Byte(1);
		d2=I2C_Read_Byte(0);
		I2C_Stop();

		delay_ms(10);

		Cal_C[i]=(d1<<8)|d2;
	}//打印PROM读取出厂校准数据，检测数据传输是否正常
//	printf("C1 =%d  ",Cal_C[1]);
//	printf("C2 =%d  ",Cal_C[2]);
//	printf("C3 =%d  ",Cal_C[3]);
//	printf("C4 =%d  ",Cal_C[4]);
//	printf("C5 =%d  ",Cal_C[5]);
//	printf("C6 =%d\r\n",Cal_C[6]);
}

u32 MS561101BA_DO_CONVERSION(u8 command)
{
	u32 conversion=0;
	u32 conv1,conv2,conv3; 
	I2C_Start();
	I2C_Send_Byte(MS561101BA_SlaveAddress);
	while(I2C_Wait_Ack());
	I2C_Send_Byte(command);	
	while(I2C_Wait_Ack());
	I2C_Stop();

	delay_ms(20);	

	I2C_Start();
	I2C_Send_Byte(MS561101BA_SlaveAddress);
	while(I2C_Wait_Ack());
	I2C_Send_Byte(0x00);
	while(I2C_Wait_Ack());
	I2C_Stop();

	I2C_Start();
	I2C_Send_Byte(MS561101BA_SlaveAddress+1);
	while(I2C_Wait_Ack());
	conv1=I2C_Read_Byte(1);
	conv2=I2C_Read_Byte(1);
	conv3=I2C_Read_Byte(0);
	I2C_Stop();

	conversion= (conv1<<16) + (conv2<<8) + conv3;

	return conversion;
}


//读取数字温度
void MS561101BA_GetTemperature(u8 OSR_Temp)
{
    
	D2_Temp= MS561101BA_DO_CONVERSION(OSR_Temp);	
	delay_ms(10);
	dT=D2_Temp - (long int)(Cal_C[5]<<8);
	Temperature=2000+dT*(Cal_C[6])/8388608.0;
}

//读取数字气压
void MS561101BA_GetPressure(u8 OSR_Pres)
{
	float Aux,OFF2,SENS2;  //温度校验值	
	
	D1_Pres= MS561101BA_DO_CONVERSION(OSR_Pres);
	delay_ms(10); 
	
	OFF=(u32)(Cal_C[2]<<16)+((u32)Cal_C[4]*dT)/128.0;
	SENS=(u32)(Cal_C[1]<<15)+((u32)Cal_C[3]*dT)/256.0;
	//温度补偿
  
	if(Temperature < 2000)// second order temperature compensation when under 20 degrees C
	{
		Temperature2 = (dT*dT) / 0x80000000;
		Aux = (Temperature-2000)*(Temperature-2000);
		OFF2 = 2.5*Aux;
		SENS2 = 1.25*Aux;
		if(Temperature < -1500)
		{
			Aux = (Temperature+1500)*(Temperature+1500);
			OFF2 = OFF2 + 7*Aux;
			SENS2 = SENS + 5.5*Aux;
		}
	}else  //(Temperature > 2000)
	{
		Temperature2 = 0;
		OFF2 = 0;
		SENS2 = 0;
	}
	
	Temperature = Temperature - Temperature2;
	OFF = OFF - OFF2;
	SENS = SENS - SENS2;	

	Pressure=(D1_Pres*SENS/2097152.0-OFF)/32768.0;
}

void MS561101BA_Init(void)
{
	MS561101BA_RESET();
	delay_ms(100);
	MS561101BA_PROM_READ();
	delay_ms(100);
} 

//***************数据转换******************* 
void Exchange_Number(void) 
{ 
	u32 ex_Pressure;	//串口读数转换值
	u32 ex_Temperature; //串口读数转换值

	MS561101BA_GetTemperature(MS561101BA_D2_OSR_4096);
	MS561101BA_GetPressure(MS561101BA_D1_OSR_4096);
	
	ex_Pressure=(long)(Pressure); 
	
	exchange_Pres_num[0]=ex_Pressure/1000000;//+'0';
	exchange_Pres_num[1]=ex_Pressure/100000%10;//,+'0';
	exchange_Pres_num[2]=ex_Pressure/10000%10;//+'0';
	exchange_Pres_num[3]=ex_Pressure/1000%10;//;+'0';
	exchange_Pres_num[4]=ex_Pressure/100%10;//;+'0';
	exchange_Pres_num[5]='.';
	exchange_Pres_num[6]=ex_Pressure/10%10;//;+'0'; 
	exchange_Pres_num[7]=ex_Pressure%10;//;+'0'; 
	//printf("Atm: ");
	//Usart_Send(exchange_Pres_num,8);
	//printf("mbar    ");
	
	ex_Temperature=(long)(Temperature); 
	
	exchange_Temp_num[0]=ex_Temperature/1000000+'0';
	exchange_Temp_num[1]=ex_Temperature/100000%10+'0';
	exchange_Temp_num[2]=ex_Temperature/10000%10+'0';
	exchange_Temp_num[3]=ex_Temperature/1000%10+'0';
	exchange_Temp_num[4]=ex_Temperature/100%10+'0';
	exchange_Temp_num[5]='.';
	exchange_Temp_num[6]=ex_Temperature/10%10+'0'; 
	exchange_Temp_num[7]=ex_Temperature%10+'0'; 
	//printf("Tem: ");
	//Usart_Send(exchange_Temp_num,8);
	//printf("℃\r\n");
  
  delay_ms(500);
} 

		 


