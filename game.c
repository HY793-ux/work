#include <STC89C5xRC.H>
#include "game.h"
#include "key.h"
#include <stdlib.h>

#define MAX_SEGMENTS 64

idata unsigned char toward_last=3,toward_current=3,key_toward=0; //移动方向
volatile locat site;	//头节点位置 — volatile: 中断写头坐标，主循环读来显示
locat foodsite; //食物位置
locat volatile xdata bodysite[MAX_SEGMENTS]; //蛇身位置 — xdata装得下64节，volatile: 中断更新蛇身，主循环读来显示
idata unsigned char nodenum=0;	//蛇身节点数
idata unsigned char temp_x,temp_y;	//食物初始生成坐标
code unsigned char Y[9]={0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x00};	//纵向坐标转换数组，放code省idata
volatile unsigned char idata crashflag[MAX_SEGMENTS]={0};	//标志蛇身节点是否激活 — volatile: 中断读、主循环写
volatile unsigned char idata frame[MAX_SEGMENTS]={0};	//蛇身移动坐标帧同步 — volatile: 中断写、主循环读
bit lock_x=0;	//横向按键锁
bit lock_y=0;	//纵向按键锁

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
	bit conflictflag=0;
	unsigned char n;
	if(site.locat_X==foodsite.locat_X&&site.locat_Y==foodsite.locat_Y)
	{
		nodenum++;
		crashflag[nodenum-1]=1;
		do{
				conflictflag=0;
				temp_x=rand()%8;
				temp_y=rand()%8;
				if(temp_x==site.locat_X&&temp_y==site.locat_Y)
					conflictflag=1;
				for(n=0;n<nodenum;n++)
				{
					if(temp_x==bodysite[n].locat_X&&temp_y==bodysite[n].locat_Y)
					{
						conflictflag=1;
						break;
					}
				}				
			}
		while(conflictflag);
		foodsite.locat_X=temp_x;
		foodsite.locat_Y=temp_y;	
	}
		MatrixLED_ShowColumn(foodsite.locat_X,Y[foodsite.locat_Y]);
}

void body_handler()
{
	unsigned char pointer;
	for(pointer=0;pointer<MAX_SEGMENTS;pointer++)
	{
		if(frame[pointer]==1)
		{
			MatrixLED_ShowColumn(bodysite[pointer].locat_X,Y[bodysite[pointer].locat_Y]);
		}
	}
}

void dead_detect()
{
	unsigned char p,q;
	for(p=0;p<MAX_SEGMENTS;p++)
			{
				if(crashflag[p]==1)
				{
					if(site.locat_X==bodysite[p].locat_X&&site.locat_Y==bodysite[p].locat_Y)
					{
						nodenum=0;
						toward_last=toward_current=3;
						key_toward=0;
						for(q=0;q<MAX_SEGMENTS;q++)
						{
							crashflag[q]=0;
							frame[q]=0;
						}
						headlocation_init();
					}
				}
			}
}

void move_scene()
{
	unsigned char i;
	for(i=MAX_SEGMENTS-1;i>=1;i--)
	{
		if(crashflag[i]==1)
		{
			bodysite[i].locat_X=bodysite[i-1].locat_X;
			bodysite[i].locat_Y=bodysite[i-1].locat_Y;
			frame[i]=1;
		}
	}
	if(crashflag[0]==1)
	{
		bodysite[0].locat_X=site.locat_X;
		bodysite[0].locat_Y=site.locat_Y;
		frame[0]=1;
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
	dead_detect();
}

void key_handler()
{
	toward_last=toward_current;
	toward_current=get_keynum();
	if(toward_last==1||toward_last==2)
	{
		lock_x=1;
		lock_y=0;
	}
	else if(toward_last==3||toward_last==4)
	{
		lock_x=0;
		lock_y=1;
	}
	if(lock_x==0&&lock_y==1)
	{
		if(toward_current==1)
			key_toward=1;
		else if(toward_current==2)
			key_toward=2;
	}
	else if(lock_x==1&&lock_y==0)
	{
		if(toward_current==3)
			key_toward=3;
		else if(toward_current==4)
			key_toward=4;
	}	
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
		key_handler();
		keycount=0;
	}
}























