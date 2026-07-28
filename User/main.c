#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Key.h"
#include "MyRTC.h"
#include "LED.h"
#include "delay.h"
#include "menu.h"
#include "game.h"

static Screen_t next_screen;

void screen_proc()
{
	next_screen = screen_table[current_screen].key_handler();
	if (next_screen != current_screen)
	{
		current_screen = next_screen;
	}
	screen_table[current_screen].UI_Screen();
}

void Time_Read()
{
	if (current_screen != SCREEN_SETTING)
		MyRTC_ReadTime();
}

int main()
{
	Peripheral_Init();
	OLED_Init();
	while (1)
	{
		Time_Read();
		screen_proc();
	}
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		Key_Tick();
		Watch_logic();
		if (current_screen == SCREEN_GAME)
			Game_count();
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}








































