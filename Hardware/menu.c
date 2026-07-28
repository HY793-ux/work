#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "MyRTC.h"
#include "Key.h"
#include "LED.h"
#include "OLED_Data.h"
#include "timer.h"
#include "menu.h"
#include "MPU6050.h"
#include <math.h>
#include "delay.h"
#include "game.h"

/* 外设参数常量 */
#define MPU6050_SAMPLE_DIV    10    // MPU6050采样分频（定时器tick数）

/* 秒表参数常量 */
#define WATCH_TICKS_PER_SEC  995    // 秒表1秒对应的定时器tick数

/* 菜单图标数量 */
#define MENU_ICON_COUNT        7    // 主菜单图标总数

/* 设置项数量 */
#define SETTING_ITEM_COUNT     7    // 设置菜单项目数

Screen_control screen_table[]={
	[SCREEN_CLOCK]={UI_CLOCK,CLOCK_keyhandler},
	[SCREEN_SETTING]={UI_Set,Set_keyhandler},
	[SCREEN_MENU]={UI_Menu,Menu_keyhandler},
	[SCREEN_STOPWATCH]={UI_stopwatch,Watch_keyhandler},
	[SCREEN_LED]={UI_Led,Led_keyhandler},
	[SCREEN_MPU6050]={UI_MPU6050,MPU6050_keyhandler},
	[SCREEN_GAME]={UI_Game,Game_keyhandler},
	[SCREEN_IMAGE]={UI_image,Image_keyhandler},
	[SCREEN_LEVEL]={UI_level,level_keyhandler}
};

Screen_t current_screen = SCREEN_CLOCK;

void Peripheral_Init(void)
{
	MyRTC_Init();
	Key_Init();
	LED_Init();
	Timer_Init();
	MPU6050_Init();
}

void UI_CLOCK()
{
	OLED_Printf(0,0,OLED_6X8,"%d-%d-%d",MyRTC_Time[0],MyRTC_Time[1],MyRTC_Time[2]);
	OLED_Printf(16,16,OLED_12X24,"%02d:%02d:%02d",MyRTC_Time[3],MyRTC_Time[4],MyRTC_Time[5]);
	OLED_ShowString(0,48,"�˵�",OLED_8X16);
	OLED_ShowString(96,48,"����",OLED_8X16);
	OLED_Update();
}

static uint8_t clock_key = 1;

Screen_t CLOCK_keyhandler()
{
	uint8_t clockflag=0;
	
	clockflag=Key_GetNum();
	if(clockflag==1)
	{
		clock_key--;
		if(clock_key==0)
			clock_key=2;
	}
	if(clockflag==2)
	{
		clock_key++;
		if(clock_key==3)
			clock_key=1;
	}
	if(clockflag==3)
	{
		if(clock_key==1)
		{
			OLED_Clear();
			return SCREEN_MENU;
		}
		else if(clock_key==2)
		{
			OLED_Clear();
			return SCREEN_SETTING;
		}
	}
	switch(clock_key)
	{
		case 1:
			OLED_ReverseArea(0,48,32,16);
			OLED_Update();
		break;
		case 2:
			OLED_ReverseArea(96,48,32,16);
			OLED_Update();
		break;
	}
	return SCREEN_CLOCK;
}

static uint8_t set_key = 1;
static uint8_t num_key3 = 0;

void UI_Set()
{
	if(set_key<=4)
	{
		OLED_Clear();
		OLED_ShowImage(0,0,16,16,Return);
		OLED_Printf(0,16,OLED_8X16,"��:%4d",MyRTC_Time[0]);
		OLED_Printf(0,32,OLED_8X16,"��:%2d",MyRTC_Time[1]);
		OLED_Printf(0,48,OLED_8X16,"��:%2d",MyRTC_Time[2]);
	}
	else
	{
		OLED_Clear();
		OLED_Printf(0,16,OLED_8X16,"ʱ:%2d",MyRTC_Time[3]);
		OLED_Printf(0,32,OLED_8X16,"��:%2d",MyRTC_Time[4]);
		OLED_Printf(0,48,OLED_8X16,"��:%2d",MyRTC_Time[5]);
	}
	OLED_Update();
}

Screen_t Set_keyhandler()
{
	uint8_t setflag=0;
	setflag=Key_GetNum();
	if(setflag==1)
	{
		if(num_key3%2==0)
		{
			set_key--;
			if(set_key == 0)
				set_key = SETTING_ITEM_COUNT;
		}
		else
		{
			if(set_key>=2)
				MyRTC_Time[set_key-2]--;
		}
	}
	if(setflag==2)
	{
		if(num_key3%2==0)
		{
			set_key++;
			if(set_key == SETTING_ITEM_COUNT + 1)
				set_key=1;
		}
		else
		{
			if(set_key>=2)
				MyRTC_Time[set_key-2]++;
		}
	}
	if(setflag==3)
	{
		if(set_key==1)
		{
			num_key3=0;
			MyRTC_SetTime();
			OLED_Clear();
			return SCREEN_CLOCK;
		}
		else
			num_key3++;
		if(num_key3==3)
			num_key3=1;
	}
	switch(set_key)
	{
		case 1:
			OLED_ReverseArea(0,0,16,16);
			OLED_Update();
		break;
		case 2:
			OLED_ReverseArea(0,16,16,16);
			OLED_Update();
		break;
		case 3:
			OLED_ReverseArea(0,32,16,16);
			OLED_Update();
		break;
		case 4:
			OLED_ReverseArea(0,48,16,16);
			OLED_Update();
		break;
		case 5:
			OLED_ReverseArea(0,16,16,16);
			OLED_Update();
		break;
		case 6:
			OLED_ReverseArea(0,32,16,16);
			OLED_Update();
		break;
		case 7:
			OLED_ReverseArea(0,48,16,16);
			OLED_Update();
		break;
	}
	return SCREEN_SETTING;
}

static int pointer = 0;
void UI_Menu()
{
	int i;
	OLED_Clear();
	OLED_ShowImage(42,10,44,44,Frame);
	if(pointer==0)
	{
		OLED_ShowImage(48,16,32,32,Menu_Graph[0]);
		OLED_ShowImage(96,16,32,32,Menu_Graph[1]);
	}
	else if(pointer > 0 && pointer < MENU_ICON_COUNT)
	{
		for(i=pointer-1;i<=pointer+1;i++)
		{
			OLED_ShowImage(48*(i-pointer+1),16,32,32,Menu_Graph[i]);
		}
	}
	OLED_Update();
}

Screen_t Menu_keyhandler()
{
	Screen_t Option[MENU_ICON_COUNT]={SCREEN_CLOCK,SCREEN_STOPWATCH,SCREEN_LED,SCREEN_MPU6050,SCREEN_GAME,SCREEN_IMAGE,SCREEN_LEVEL};
	uint8_t key=Key_GetNum();
	
	switch(key)
	{
		case 1:
			pointer--;
		if(pointer < 0)
			pointer=6;
			break;
		case 2:
			pointer++;
		if(pointer > MENU_ICON_COUNT - 1)
			pointer=0;
			break;
		case 3:
				OLED_Clear();
				return Option[pointer];
			break;
	}
	return SCREEN_MENU;
}

static uint8_t hour = 0, min = 0, sec = 0;
static int watch_pointer = 0;
static uint8_t watch_stopflag = 1;

void UI_stopwatch()
{
	uint8_t X[4]={0,8,48,88};
	uint8_t Y[4]={0,44,44,44};
	
	OLED_Clear();
	OLED_ShowImage(0,0,16,16,Return);
	OLED_Printf(32,24,OLED_8X16,"%02d:%02d:%02d",hour,min,sec);
	OLED_ShowString(8,44,"��ʼ",OLED_8X16);
	OLED_ShowString(48,44,"ֹͣ",OLED_8X16);
	OLED_ShowString(88,44,"���",OLED_8X16);
	OLED_ReverseArea(X[watch_pointer],Y[watch_pointer],32,16);
	OLED_Update();
}

void Watch_logic()
{
	static uint16_t count=0;
	if(watch_pointer==1)
		watch_stopflag=0;
	if(watch_pointer==2)
		watch_stopflag=1;
	if(watch_pointer == 3)
	{
		watch_stopflag=1;
		count=0;
		sec=0;
		min=0;
		hour=0;
	}
	if(watch_stopflag==0)
	{
		if(++count == WATCH_TICKS_PER_SEC)
			{
				sec++;
				if(sec==60)
				{
					min++;
					sec=0;
				}
				if(min==60)
				{
					hour++;
					min=0;
				}
				count=0;
			}
	}
}

Screen_t Watch_keyhandler()
{
	uint8_t watch_key=Key_GetNum();
	
	switch(watch_key)
	{
		case 1:
			watch_pointer--;
			if(watch_pointer<0)
				watch_pointer=3;
			break;
		case 2:
			watch_pointer++;
			if(watch_pointer > 3)
				watch_pointer=0;
			break;
		case 3:
			if(watch_pointer==0)
			{
				OLED_Clear();
				return SCREEN_MENU;
			}
			break;
	}
	return SCREEN_STOPWATCH;
}

static int led_pointer = 0;

void UI_Led()
{
	uint8_t X[3]={0,20,72};
	uint8_t Y[3]={0,20,20};
	uint8_t Width[3]={16,16,24};
	
	OLED_Clear();
	OLED_ShowImage(0,0,16,16,Return);
	OLED_ShowString(20,20,"ON",OLED_8X16);
	OLED_ShowString(72,20,"OFF",OLED_8X16);
	OLED_ReverseArea(X[led_pointer],Y[led_pointer],Width[led_pointer],16);
	OLED_Update();
}

Screen_t Led_keyhandler()
{
	uint8_t led_key=Key_GetNum();
	
	switch(led_key)
	{
		case 1:
			led_pointer--;
			if(led_pointer<0)
				led_pointer=2;
			break;
		case 2:
			led_pointer++;
			if(led_pointer>2)
				led_pointer=0;
			break;
		case 3:
			if(led_pointer==0)
			{
				OLED_Clear();
				return SCREEN_MENU;
			}
			break;
	}
	if(led_pointer==1)
		LED2_ON();
	if(led_pointer==2)
		LED2_OFF();
	return SCREEN_LED;
}

static int16_t ax, ay, az, gx, gy, gz;//MPU6050��õ�������ٶȺͽ��ٶ�
static float roll_g, pitch_g, yaw_g;//�����ǽ����ŷ����
static float roll_a, pitch_a;//���ٶȼƽ����ŷ����
static float Roll, Pitch, Yaw;//�����˲����ŷ����
static float a = 0.818f;//�����˲���ϵ��
static float Delta_t = 0.01f;//��������
static float pi = 3.1415927f;

void MPU6050_Calculation(void)
{
	static uint16_t MPU6050_count=0;
	if(++MPU6050_count == MPU6050_SAMPLE_DIV)
	{
		MPU6050_GetData(&ax,&ay,&az,&gx,&gy,&gz);
		
		//ͨ�������ǽ���ŷ����
		roll_g=Roll+(float)gx*Delta_t;
		pitch_g=Pitch+(float)gy*Delta_t;
		yaw_g=Yaw+(float)gz*Delta_t;
			
		//ͨ�����ٶȼƽ���ŷ����
		pitch_a=atan2((-1)*ax,az)*180/pi;
		roll_a=atan2(ay,az)*180/pi;
			
		//ͨ�������˲������������ں�
		Roll=a*roll_g+(1-a)*roll_a;
		Pitch=a*pitch_g+(1-a)*pitch_a;
		Yaw=a*yaw_g;
		
		MPU6050_count=0;
	}
}

void UI_MPU6050()
{
	OLED_Clear();
	OLED_ShowImage(0,0,16,16,Return);
	OLED_Printf(0,16,OLED_8X16,"Roll: %.2f",Roll);
	OLED_Printf(0,32,OLED_8X16,"Pitch:%.2f",Pitch);
	OLED_Printf(0,48,OLED_8X16,"Yaw:  %.2f",Yaw);
	OLED_ReverseArea(0,0,16,16);
	OLED_Update();
}

Screen_t MPU6050_keyhandler()
{
	uint8_t key=Key_GetNum();
	MPU6050_Calculation();
	
	if(key==3)
	{
		OLED_Clear();
		return SCREEN_MENU;
	}
	return SCREEN_MPU6050;
}

void UI_Game()
{
	OLED_Clear();
	if(dead_flag==0)
		all_image();
	if(dead_flag==1)
	{
		OLED_Clear();
		OLED_ShowString(28,24,"Game Over",OLED_8X16);
	}
	OLED_Update();
}

Screen_t Game_keyhandler()
{
	uint8_t key=Key_GetNum();

	if(key==1)
		jump_flag=1;
	if(key==3)
	{
		OLED_Clear();
		dead_flag=0;
		return SCREEN_MENU;
	}
	return SCREEN_GAME;
}

void UI_image()
{
	OLED_Clear();
	OLED_ShowImage(0,15,128,32,LOVE);
	OLED_Update();
}

Screen_t Image_keyhandler()
{
	uint8_t key=Key_GetNum();

	if(key==3)
	{
		OLED_Clear();
		return SCREEN_MENU;
	}
	return SCREEN_IMAGE;
}

void UI_level()
{
	OLED_Clear();
	MPU6050_Calculation();
	OLED_DrawCircle(64,32,30,0);
	OLED_DrawCircle(64-Roll,32+Pitch,4,1);
	OLED_Update();
}

Screen_t level_keyhandler()
{
	uint8_t key=Key_GetNum();
	if(key==3)
	{
		OLED_Clear();
		return SCREEN_MENU;
	}
	return SCREEN_LEVEL;
}










































