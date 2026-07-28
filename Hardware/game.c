#include "stm32f10x.h"                  // Device header
#include "oled.h"
#include "oled_data.h"
#include <math.h>
#include "game.h"
#include <stdlib.h>
#include "delay.h"

/* 游戏物理常量 */
#define GAME_SCORE_INTERVAL   100    // 分数递增间隔（定时器tick数）
#define GAME_BARRIER_SPEED    10     // 障碍物移动速度（tick数/像素）
#define GAME_CLOUD_SPEED      20     // 云朵移动速度（tick数/像素）
#define GAME_SCREEN_WIDTH     128    // 屏幕宽度
#define GAME_BARRIER_WIDTH    16     // 障碍物宽度
#define GAME_DINO_WIDTH       16     // 恐龙宽度
#define GAME_DINO_X            0     // 恐龙X坐标
#define GAME_DINO_Y           44     // 恐龙地面Y坐标
#define GAME_GROUND_Y         62     // 地面Y坐标
#define GAME_BARRIER_Y        44     // 障碍物Y坐标
#define GAME_JUMP_HEIGHT      28     // 跳跃最大高度（像素）
#define GAME_JUMP_DURATION   1000    // 跳跃持续时间（tick数）
#define GAME_ANIM_CYCLE      1001    // 动画循环周期

static float pai = 3.14159f;
static int score = 0;
static int ground_offset = 0;
static int barrier_offset = 0;
static int cloud_offset = 0;
static int high_offset = 0;
static uint16_t score_pos;
static uint16_t barrier_pos;
static uint16_t cloud_pos;
static uint16_t dino_pos;
static uint16_t high_pos;
static uint8_t barrier_flag;
static uint8_t switch_flag = 0;
uint8_t jump_flag = 0;
uint8_t dead_flag = 0;

typedef struct coordinate{
	uint8_t Xmax;
	uint8_t Xmin;
	uint8_t Ymax;
	uint8_t Ymin;
}	locat;

locat dino_position,barrier_positon;

void position_init()
{
	dino_position.Xmax = GAME_DINO_X + GAME_DINO_WIDTH;
	dino_position.Xmin = GAME_DINO_X;
	dino_position.Ymax = GAME_GROUND_Y - high_offset;
	dino_position.Ymin = GAME_DINO_Y - high_offset;
	barrier_positon.Xmax = GAME_SCREEN_WIDTH + GAME_BARRIER_WIDTH - 1 - barrier_offset;
	barrier_positon.Xmin = GAME_SCREEN_WIDTH - 1 - barrier_offset;
	barrier_positon.Ymax = GAME_GROUND_Y;
	barrier_positon.Ymin = GAME_BARRIER_Y;
}

void iscrash()
{
	/* 标准AABB碰撞检测：X轴和Y轴同时重叠即判定碰撞 */
	uint8_t x_overlap = (dino_position.Xmin < barrier_positon.Xmax) &&
	                    (dino_position.Xmax > barrier_positon.Xmin);
	uint8_t y_overlap = (dino_position.Ymin < barrier_positon.Ymax) &&
	                    (dino_position.Ymax > barrier_positon.Ymin);

	if (x_overlap && y_overlap)
	{
		score = 0;
		ground_offset = 0;
		barrier_offset = 0;
		cloud_offset = 0;
		high_offset = 0;
		jump_flag = 0;
		high_pos = 0;
		dead_flag = 1;
	}
}

void UI_Score()
{
	OLED_ShowNum(96,0,score,5,OLED_6X8);
}

void UI_Ground()
{
	uint8_t i;
	
	for(i=0;i<=127;i++)
	{
		OLED_DisplayBuf[7][i]=Ground[(i+ground_offset)%256];
	}
	ground_offset++;
	if(ground_offset >= 10000000)
		ground_offset = 0;
}

void UI_Barrier()
{
	if(barrier_offset==143)
		barrier_flag=rand()%3;
	OLED_ShowImage(127-barrier_offset,44,16,18,Barrier[barrier_flag]);
}

void UI_Cloud()
{
	OLED_ShowImage(127-cloud_offset,9,16,8,Cloud);
}

void UI_Dino()
{
	if(jump_flag==0)
	{
		if(dino_pos%2==0)
			OLED_ShowImage(0,44,16,18,Dino[1]);
		else
			OLED_ShowImage(0,44,16,18,Dino[0]);
	}
	if(jump_flag==1)
		OLED_ShowImage(0,44-high_offset,16,18,Dino[2]);
}



void Game_count()
{
	if(dead_flag == 0)
	{
		if(++score_pos == GAME_SCORE_INTERVAL)
		{
			score++;
			score_pos = 0;
		}
		if(++barrier_pos == GAME_BARRIER_SPEED)
		{
			barrier_offset++;
			if(barrier_offset == GAME_SCREEN_WIDTH + GAME_BARRIER_WIDTH)
				barrier_offset = 0;
			barrier_pos = 0;
		}
		if(++cloud_pos == GAME_CLOUD_SPEED)
		{
			cloud_offset++;
			if(cloud_offset == GAME_SCREEN_WIDTH + GAME_BARRIER_WIDTH)
				cloud_offset = 0;
			cloud_pos = 0;
		}
		if(++dino_pos == GAME_ANIM_CYCLE)
			dino_pos = 0;
		if(jump_flag == 1)
		{
			if(++high_pos == GAME_ANIM_CYCLE)
			{
				jump_flag = 0;
				high_pos = 0;
			}
			high_offset = (int)(GAME_JUMP_HEIGHT * sin(pai * high_pos / (float)GAME_JUMP_DURATION));
		}
	}
}

void all_image()
{
	UI_Score();
	UI_Ground();
	UI_Barrier();
	UI_Cloud();
	UI_Dino();
	position_init();
	iscrash();
}






























