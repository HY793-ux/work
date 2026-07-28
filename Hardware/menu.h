#ifndef __MENU_H
#define __MENU_H

typedef enum{
	SCREEN_CLOCK,
	SCREEN_SETTING,
	SCREEN_MENU,
	SCREEN_STOPWATCH,
	SCREEN_LED,
	SCREEN_MPU6050,
	SCREEN_GAME,
	SCREEN_IMAGE,
	SCREEN_LEVEL} Screen_t;

typedef void(*UI_Screen)(void);
typedef Screen_t(*key_handler)(void);

typedef struct{
	void(*UI_Screen)(void);
	Screen_t(*key_handler)(void);
}	Screen_control;

void Watch_logic();
void MPU6050_Calculation(void);

void Peripheral_Init(void);

void UI_CLOCK();
void UI_Set();
void UI_Menu();
void UI_stopwatch();
void UI_Led();
void UI_MPU6050();
void UI_Game();
void UI_image();
void UI_level();

extern Screen_t CLOCK_keyhandler();
extern Screen_t Set_keyhandler();
extern Screen_t Menu_keyhandler();
extern Screen_t Watch_keyhandler();
extern Screen_t Led_keyhandler();
extern Screen_t MPU6050_keyhandler();
extern Screen_t Game_keyhandler();
extern Screen_t Image_keyhandler();
extern Screen_t level_keyhandler();

extern Screen_control screen_table[];
extern Screen_t current_screen;
#endif