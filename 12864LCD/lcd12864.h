#ifndef __LCD__H
#define __LCD__H

/*=======================   端口定义   =======================*/
#define  DI_L GPIO_ResetBits(GPIOB, GPIO_Pin_7)
#define  DI_H GPIO_SetBits(GPIOB, GPIO_Pin_7)
#define  RW_L GPIO_ResetBits(GPIOB, GPIO_Pin_8)
#define  RW_H GPIO_SetBits(GPIOB, GPIO_Pin_8)
#define  EN_L GPIO_ResetBits(GPIOB, GPIO_Pin_9)
#define  EN_H GPIO_SetBits(GPIOB, GPIO_Pin_9)
#define  CS1_L GPIO_ResetBits(GPIOB, GPIO_Pin_10)
#define  CS1_H GPIO_SetBits(GPIOB, GPIO_Pin_10)
#define  CS2_L GPIO_ResetBits(GPIOB, GPIO_Pin_11)
#define  CS2_H GPIO_SetBits(GPIOB, GPIO_Pin_11)
#define  RST_L GPIO_ResetBits(GPIOB, GPIO_Pin_12)
#define  RST_H GPIO_SetBits(GPIOB, GPIO_Pin_12)
#define  DataPort_in GPIO_ReadInputData(GPIOE)
#define  DataPort_out(n) GPIO_Write(GPIOE, n)

#define output_data_port GPIOE                   /* GPIO端口 */
#define output_data_clk  RCC_APB2Periph_GPIOE		/* GPIO端口时钟 */
#define output_data_pin  GPIO_Pin_All

#define control_port GPIOB                   /* GPIO端口 */
#define control_port_clk  RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define control_port_pin  GPIO_Pin_All

#define  uchar  unsigned char
#define  uint   unsigned int
void LCD_GPIO_Config(void);
/*=======================   定义LCD大小   ====================*/
#define  LCD_X_MAX   128    //   定义液晶x轴的像素数 
#define  LCD_Y_MAX   64     //   定义液晶y轴的像素数 *

//ASCII 字模宽度及高度
#define ASC_CHR_WIDTH   8
#define ASC_CHR_HEIGHT  16
#define HZ_CHR_WIDTH    16
#define HZ_CHR_HEIGHT   16

//函数原形                              

void LCD_Init(void);   //初始化函数

/***********************************************************************************/
/*  清除显示函数                                                                   */
/*  函数功能：清除屏幕显示                                                         */
/*  参数：screen：0-全屏, 1-左半屏, 2-左半屏                                       */
/***********************************************************************************/
void LCD_Clr(uchar screen);

/***********************************************************************************/
/*  字符显示函数                                                                   */
/*  函数功能：在指定位置显示字符                                                   */
/*  参数：x：   字符起始位置x坐标0-120（字母、数字），0-112（汉字）                */
/*        y：   字符起始位置y坐标(0 <= y <= 6)                                     */
/*        mode：显示模式；1 正常显示；0 反白显示                                   */
/*        *fmt：显示内容                                                           */     
/***********************************************************************************/
void Out_Char(uchar x, uchar y, uchar mode, char *fmt);   

/***********************************************************************************/
/*  图片显示函数                                                                   */
/*  函数功能：在指定位置显示指定大小的图片                                         */
/*  参数：dot_x：图片左上角在屏幕上的x坐标(0 <= dot_x < 128)                       */
/*        dot_y：图片左上角在屏幕上的y坐标(0 <= dot_y <= 7)                        */
/*        bmp_x：待显示的图片水平方向上的点数(0 < bmp_x <= 128)                    */
/*        bmp_x：待显示的图片垂直方向上的点数(0 < bmp_y <= 64)                     */
/*        mode： 显示模式；1 正常显示；0 反白显示                                  */
/*        *dat： 图片数据                                                          */     
/***********************************************************************************/
void Out_Bmp(uchar dot_x, uchar dot_y, uchar bmp_x, uchar bmp_y, uchar mode, uchar *dat);

//画点函数(横坐标x:0~127; 列坐标y:0~63;标志attr:=1, 画点;=0,消点)
 void LCD_draw_pixel(uchar x, uchar y, uchar attr) ;
 
 //在指定位置上画线 （x0，y0）——（x1，y1）；color——0白，1黑
 void LCD_DrawLine_R(uchar x0,uchar y0,uchar x1,uchar y1,uchar color);
 
 /*画矩形*/	
void drawrec_12864(uchar x1,uchar y1,uchar x2,uchar y2,uchar type);
//画圆
void draw_circle(int x0,int y0,int r,int colour);

#endif


