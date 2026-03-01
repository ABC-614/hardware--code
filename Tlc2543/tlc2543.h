#ifndef	_TLC2543_H_
#define _TLC2543_H_
#endif

#include "stm32f10x.h"
#include "sys.h"
#include "bsp_delay.h"

#define CS         PCout(8)
#define CLK_2543   PCout(9)
#define D_Out      PCin(10)
#define EOC        PCin(11)
#define D_In       PCout(12)

extern u16 read2543(u8 port);
extern void TLC_IO(void);
