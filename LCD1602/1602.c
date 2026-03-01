
#include "1602.h"
/*
	LcdReset();               //LCD1602初始化
	delay_ms(10);	
	sprintf(temp,"1111111111111111");//更新显示
	DispStr(0,0,(unsigned char *)temp);//打印显示
	sprintf(temp,"1111111111111111");//更新显示
	DispStr(0,1,(unsigned char *)temp);//打印显示
*/

void LCD1602_DATA_IN(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
//		RCC_APB2PeriphClockCmd( LCD1602_DATA_CLK , ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LCD1602_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LCD1602_DATA_PORT, &GPIO_InitStructure);	
}

void LCD1602_DATA_OUT(void)
{
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
//		RCC_APB2PeriphClockCmd( LCD1602_DATA_CLK , ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LCD1602_DATA_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LCD1602_DATA_PORT, &GPIO_InitStructure);	
}

/***********************************************
函数名称：DispStr
功    能：让液晶从某个位置起连续显示一个字符串
参    数：x--位置的列坐标
          y--位置的行坐标
          ptr--指向字符串存放位置的指针
返回值  ：无
***********************************************/
void DispStr(uchar x,uchar y,uchar *ptr) 
{
    uchar *temp;
    uchar i,n = 0;
    
    temp = ptr;
    while(*ptr++ != '\0')   n++;    //计算字符串有效字符的个数
    
    for (i=0;i<n;i++)
    {
//				if((temp[i]&0x30)==0x30)temp[i]=temp[i]&0x36;//**All notes can be deleted and modified**//			
        Disp1Char(x++,y,temp[i]);
        if (x == 0x10)
        {
            break;
        }
    }
}

/*******************************************
函数名称：DispNchar
功    能：让液晶从某个位置起连续显示N个字符
参    数：x--位置的列坐标
          y--位置的行坐标
          n--字符个数
          ptr--指向字符存放位置的指针
返回值  ：无
*******************************************
void DispNChar(uchar x,uchar y, uchar n,uchar *ptr) 
{
    uchar i;
    
    for (i=0;i<n;i++)
    {
        Disp1Char(x++,y,ptr[i]);
        if (x == 0x10)
        {
           x = 0; 
            y ^= 1;
        }
    }
}
*/
/*******************************************
函数名称：LocateXY
功    能：向液晶输入显示字符位置的坐标信息
参    数：x--位置的列坐标
          y--位置的行坐标
返回值  ：无
********************************************/
void LocateXY(uchar x,uchar y) 
{
    uchar temp;

    temp = x&0x0f;
    y &= 0x01;
    if(y)   temp |= 0x40;  //如果在第2行
    temp |= 0x80;

    LcdWriteCommand(temp,1);
}

/*******************************************
函数名称：Disp1Char
功    能：在某个位置显示一个字符
参    数：x--位置的列坐标
          y--位置的行坐标
          data--显示的字符数据
返回值  ：无
********************************************/
void Disp1Char(uchar x,uchar y,uchar data1) 
{
    LocateXY( x, y );			
    LcdWriteData( data1 );		
}

/*******************************************
函数名称：LcdReset
功    能：对1602液晶模块进行复位操作
参    数：无
返回值  ：无
********************************************/
void LcdReset(void) 
{
//    DataDir  = 0xFF;                 //数据端口设为输出状态 
    LcdWriteCommand(0x38, 0);	    //规定的复位操作
    delay_ms(5);
    LcdWriteCommand(0x38, 0);		
    delay_ms(5);
    LcdWriteCommand(0x38, 0);
    delay_ms(5);

    LcdWriteCommand(0x38, 1);		//显示模式设置
    LcdWriteCommand(0x08, 1);		//显示关闭
    LcdWriteCommand(0x01, 1);	    //显示清屏
    LcdWriteCommand(0x06, 1);		//写字符时整体不移动
    LcdWriteCommand(0x0c, 1);		//显示开，不开游标，不闪烁
}

/*------------------------------------------------
                清屏函数
------------------------------------------------*/
void LcdClear(void) 
{ 
	LcdWriteCommand(0x01,1); 
	delay_ms(5);
}

/*******************************************
函数名称：LcdWriteCommand
功    能：向液晶模块写入命令
参    数：cmd--命令，
          chk--是否判忙的标志，1：判忙，0：不判
返回值  ：无
********************************************/
void LcdWriteCommand(uchar cmd,uchar chk) 
{

    if (chk) WaitForEnable();   // 检测忙信号?
    
    RS=0;;	
    RW=0;; 
    delay_us(1);
		LCD1602_DATA_OUT();
    DataPort = cmd;             //将命令字写入数据端口 
    delay_us(1);					
    
    EN=1;;                     //产生使能脉冲信号
    delay_us(1);
    delay_us(1);
    EN=0;;			
}

/*******************************************
函数名称：LcdWriteData
功    能：向液晶显示的当前地址写入显示数据
参    数：data--显示字符数据
返回值  ：无
********************************************/
void LcdWriteData( uchar data1 ) 
{
    WaitForEnable();        //等待液晶不忙
    RS=1;;
    RW=0;; 

    EN=1;;
	
	delay_us(1);
	LCD1602_DATA_OUT();
    DataPort = data1;        //将显示数据写入数据端口
    delay_us(1);
                //产生使能脉冲信号
    delay_us(1); 
    delay_us(1); 
    EN=0;;		
}

/*******************************************
函数名称：WaitForEnable
功    能：等待1602液晶完成内部操作
参    数：无
返回值  ：无
********************************************/
void WaitForEnable(void) 
{
  	unsigned int later=0;
	LCD1602_DATA_IN();
//	DataPort=0xff;
    RS=0;;
    RW=1;;
    delay_us(1);
    EN=1;; 
    delay_us(1);
    delay_us(1);
//    while((DataPIN&Busy)!=0);    
    while(((DataPIN&0x0080)!=0)&&(later<1000))  //检测忙标志
    {
      delay_us(2);
      later++;        
    }
    EN=0;;
//    DataDir|=0xFF;  //将P4口切换为输出状态
}		

void LCD1602_GPIO_INIT(void)
{
/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( LCD1602_RS_CLK | LCD1602_RW_CLK|LCD1602_EN_CLK|LCD1602_DATA_CLK, ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LCD1602_RS_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LCD1602_RS_PORT, &GPIO_InitStructure);	
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LCD1602_RW_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LCD1602_RW_PORT, &GPIO_InitStructure);
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LCD1602_EN_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LCD1602_EN_PORT, &GPIO_InitStructure);
}




