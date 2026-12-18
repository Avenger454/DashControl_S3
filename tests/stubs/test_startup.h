#pragma once
#include <stddef.h>
#include <assert.h>
typedef int BaseType_t;
#define pdPASS 1
#define configASSERT(x) assert(x)
static int sequence[16],count;
static inline void I2C_Init(void){sequence[count++]=1;}
static inline void EXIO_Init(void){sequence[count++]=2;}
static inline void LCD_Init(void){sequence[count++]=3;}
static inline void Touch_Init(void){sequence[count++]=4;}
static inline void Set_Backlight(int n){sequence[count++]=n==0?5:9;assert(n==0||n==75);}
static inline void LVGL_Init(void){sequence[count++]=6;}
static inline void ui_init(void){sequence[count++]=7;}
void lvgl_task(void *arg);
static inline int xTaskCreatePinnedToCore(void (*task)(void *),const char *name,unsigned stack,void *arg,unsigned priority,void *handle,int core){
 (void)name;assert(task==lvgl_task&&stack==8192&&arg==NULL&&priority==5&&handle==NULL&&core==1);
 sequence[count++]=8;return pdPASS;
}
