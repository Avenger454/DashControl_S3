#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>
typedef struct {int value;bool checked;} lv_obj_t;
typedef struct {void *user_data;lv_obj_t *target;} lv_event_t;
#define LV_STATE_CHECKED 1
#define LV_ANIM_OFF 0
static lv_obj_t mode_obj,caption_obj,brightness_obj;
static lv_obj_t *mode_value=&mode_obj,*mode_caption=&caption_obj,*brightness_value=&brightness_obj;
static unsigned last_page,backlight;
static void *lv_event_get_user_data(lv_event_t *e){return e->user_data;}
static lv_obj_t *lv_event_get_target(lv_event_t *e){return e->target;}
static int lv_slider_get_value(lv_obj_t *o){return o->value;}
static bool lv_obj_has_state(lv_obj_t *o,int state){(void)state;return o->checked;}
static void lv_slider_set_value(lv_obj_t *o,int value,int anim){(void)anim;o->value=value;}
static void Set_Backlight(unsigned n){backlight=n;}
static void lv_label_set_text_fmt(lv_obj_t *o,const char *fmt,...){assert(o);(void)fmt;}
#if DASH_CONTROL_CAN_BENCH
#include "control_can.h"
static unsigned send_count,last_request;
static control_can_result_t mock_result=CONTROL_CAN_SUBMITTED;
control_can_result_t control_can_speedo_page(unsigned page){send_count++;last_request=page;return mock_result;}
#endif
#include "actions_under_test.h"
static void show(unsigned page){last_page=page;}
static void click(unsigned id){lv_event_t e={.user_data=(void *)(uintptr_t)id};action(&e);}
int main(void){
 assert(mode==1&&brightness==75&&day_brightness==75&&!night);
#if DASH_CONTROL_CAN_BENCH
 assert(send_count==0);
#endif
 for(unsigned i=0;i<20;i++)click(MODE_PREV);assert(mode==1);
 for(unsigned i=0;i<20;i++)click(MODE_NEXT);assert(mode==8);
 for(unsigned i=0;i<20;i++)click(MODE_PREV);assert(mode==1);
 for(unsigned i=0;i<4;i++){
 click(GAUGE_0+i);assert(selected_gauge==i&&last_page==GAUGE_PAGE);
 assert(selected_page[i]==0);
#if DASH_CONTROL_CAN_BENCH
 if(i==0){
  click(PAGE_PREV);assert(selected_page[i]==1&&last_request==1&&send_count==1&&page_request==CONTROL_CAN_SUBMITTED);
  click(PAGE_NEXT);assert(selected_page[i]==0&&last_request==0&&send_count==2);
  mock_result=CONTROL_CAN_FAILED;click(PAGE_NEXT);assert(selected_page[i]==1&&last_request==1&&send_count==3&&page_request==CONTROL_CAN_FAILED);
  mock_result=CONTROL_CAN_SUBMITTED;continue;
 }
#endif
 click(PAGE_PREV);assert(selected_page[i]==2);
 click(PAGE_NEXT);assert(selected_page[i]==0);click(PAGE_NEXT);assert(selected_page[i]==1);
 }
 click(DEFAULTS);
#if DASH_CONTROL_CAN_BENCH
 assert(last_page==GAUGE_PAGE&&selected_gauge==0&&send_count==4&&last_request==0&&page_request==CONTROL_CAN_SUBMITTED);
#else
 assert(last_page==GAUGES);
#endif
 for(unsigned i=0;i<4;i++)assert(selected_page[i]==0);
 click(HOME);assert(last_page==HOME);click(SETTINGS);assert(last_page==SETTINGS);
 lv_obj_t slider={.value=85},sw={.checked=true};lv_event_t slide={.target=&slider};
 brightness_changed(&slide);assert(brightness==85&&day_brightness==85&&backlight==85);
 lv_event_t toggle={.target=&sw,.user_data=&slider};night_changed(&toggle);
 assert(night&&brightness==20&&backlight==20&&slider.value==20);
 slider.value=30;brightness_changed(&slide);assert(day_brightness==85&&brightness==30&&backlight==30);
 sw.checked=false;night_changed(&toggle);assert(!night&&brightness==85&&backlight==85&&slider.value==85);
#if DASH_CONTROL_CAN_BENCH
 assert(send_count==4); /* No transmission mode, other gauge or brightness TX. */
 puts("PASS BENCH callbacks: only SPEEDO pages/default, no TCU or other controls");
#endif
 puts("PASS actual callbacks: mode 1..8, gauge/page selection, defaults, brightness and night restore (fake LVGL)");return 0;}
