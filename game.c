#include <STC89C5xRC.H>
#include "game.h"
#include "key.h"
#include <stdlib.h>

unsigned char toward_last=0,toward_current=0,key_toward=0; //移动方向
locat site;	//头节点位置
locat foodsite; //食物位置
locat bodysite[15]; //蛇身位置
unsigned char nodenum=0;	//蛇身节点数
unsigned char pointer,i;
idata const unsigned char Y[9]={0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x00};
idata unsigned char crashflag[15]={0,0,0,0,0,0,0,0,0,0,0,0,0,0};	//碰撞标志位

void headlocation_init()
{
	site.locat_X=0;
	site.locat_Y=0;
}

void foodlocation_init()
{
	foodsite.locat_X=rand()%8;
	foodsite.locat_Y=rand()%8;
}

void food_handler()
{
	if(site.locat_X==foodsite.locat_X&&site.locat_Y==foodsite.locat_Y)
	{
		nodenum++;
		crashflag[nodenum-1]=1;
		foodsite.locat_X=rand()%8;
		foodsite.locat_Y=rand()%8;
	}
		MatrixLED_ShowColumn(foodsite.locat_X,Y[foodsite.locat_Y]);
}

void body_handler()
{
		for(pointer=0;pointer<15;pointer++)
		{
			if(crashflag[pointer]==1)
				MatrixLED_ShowColumn(bodysite[pointer].locat_X,Y[bodysite[pointer].locat_Y]);
		}
}

void move_scene()
{
	for(i=14;i>=1;i--)
	{
		if(crashflag[i]==1)
		{
			bodysite[i].locat_X=bodysite[i-1].locat_X;
			bodysite[i].locat_Y=bodysite[i-1].locat_Y;
		}
	}

	if(crashflag[0]==1)
	{
		bodysite[0].locat_X=site.locat_X;
		bodysite[0].locat_Y=site.locat_Y;
	}
	switch(key_toward)
	{
		case 1:
			site.locat_X++;
			if(site.locat_X>=8)
				site.locat_X=0;
			break;
		case 2:
			site.locat_X--;
			if(site.locat_X<0)
				site.locat_X=7;
			break;
		case 3:
			site.locat_Y++;
			if(site.locat_Y>=8)
				site.locat_Y=0;
			break;
		case 4:
			site.locat_Y--;
			if(site.locat_Y<0)
				site.locat_Y=7;
			break;
	}
}

void game_UI()
{
	MatrixLED_ShowColumn(site.locat_X,Y[site.locat_Y]);
	food_handler();
	body_handler();
}

void game_keyhander()
{
	toward_last=toward_current;
	toward_current=get_keynum();
	if((toward_last==1&&toward_current==2)||(toward_last==toward_current&&toward_current==1))
		key_toward=1;
	else if((toward_last==2&&toward_current==1)||(toward_last==toward_current&&toward_current==2))
		key_toward=2;
	else if((toward_last==3&&toward_current==4)||(toward_last==toward_current&&toward_current==3))
		key_toward=3;
	else if((toward_last==4&&toward_current==3)||(toward_last==toward_current&&toward_current==4))
		key_toward=4;
}

void Timer0_Routine() interrupt 1
{
	static unsigned char count=0,keycount=0;
	TL0 = 0x18;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	if(++count>=250)
	{
		move_scene();
		count=0;
	}
	if(++keycount>=10)
	{
		game_keyhander();
		keycount=0;
	}
}






