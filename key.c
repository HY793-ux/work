#include <STC89C5xRC.H>
#include "key.h"

sbit RCK=P3^5;		//RCLK
sbit SCK=P3^6;		//SRCLK
sbit SER=P3^4;		//SER

#define MATRIX_LED_PORT		P0

unsigned char key()
{
	if(P30==0)
		return 1;
	else if(P31==0)
		return 2;
	else if(P32==0)
		return 3;
	else if(P33==0)
		return 4;
	else
		return 0;
}

unsigned char get_keynum()
{
	static unsigned char key_last,key_current,realkey=3;
	key_last=key_current;
	key_current=key();
	if(key_last!=0&&key_current==0)
	{
		realkey=key_last;
		key_last=key_current=0;
	}
	return realkey;
}




void _74HC595_WriteByte(unsigned char Byte)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		SER=Byte&(0x80>>i);
		SCK=1;
		SCK=0;
	}
	RCK=1;
	RCK=0;
}

void MatrixLED_Init()
{
	SCK=0;
	RCK=0;
}

void MatrixLED_ShowColumn(unsigned char Column,Data)
{
	_74HC595_WriteByte(Data);
	MATRIX_LED_PORT=~(0x80>>Column);
	MATRIX_LED_PORT=0xFF;
}



















