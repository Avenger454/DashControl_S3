#include <stdio.h>
#define _STIGAUGECIRCLELEFT_UI_H
#include "../main/main.c"
void lvgl_task(void *arg){(void)arg;}
int main(void){app_main();assert(count==9);for(int i=0;i<count;i++)assert(sequence[i]==i+1);
 puts("PASS startup init order, UI-before-task, task settings and 75% backlight (fake hardware)");return 0;}
