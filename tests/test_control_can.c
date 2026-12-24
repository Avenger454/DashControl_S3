#include <stdio.h>
#include <string.h>
#include "../main/control_can.c"
int main(void)
{
 assert(!control_can_ready()&&control_can_speedo_page(0)==CONTROL_CAN_FAILED);
 fake_fail_install=true;assert(!control_can_init()&&submissions==0);
 fake_fail_install=false;fake_fail_start=true;assert(!control_can_init()&&uninstalls==1&&submissions==0);
 fake_fail_start=false;assert(control_can_init()&&control_can_ready()&&submissions==0);
 assert(control_can_speedo_page(2)==CONTROL_CAN_FAILED&&submissions==0);
 assert(control_can_speedo_page(1)==CONTROL_CAN_SUBMITTED&&submissions==1);
 uint8_t expected[]={1,0x80,1,1,0,0,0,0};
 assert(last_message.identifier==0x510&&last_message.data_length_code==8&&!last_message.extd&&!last_message.rtr);
 assert(!memcmp(last_message.data,expected,8));
 fake_fail_send=true;assert(control_can_speedo_page(0)==CONTROL_CAN_FAILED&&submissions==1);
 fake_fail_send=false;assert(control_can_speedo_page(0)==CONTROL_CAN_SUBMITTED&&submissions==2);
 expected[3]=0;expected[6]=1;assert(!memcmp(last_message.data,expected,8));
 fake_state=TWAI_STATE_BUS_OFF;
 assert(!strcmp(state_name(fake_state),"bus-off"));
 assert(control_can_speedo_page(1)==CONTROL_CAN_FAILED&&submissions==2);
 fake_state=TWAI_STATE_RECOVERING;
 assert(!control_can_ready());
 fake_started=false;
 assert(control_can_speedo_page(1)==CONTROL_CAN_FAILED&&submissions==2);
 fake_started=true;
 fake_state=0;assert(control_can_speedo_page(1)==CONTROL_CAN_FAILED&&submissions==2);
 puts("PASS no startup TX, GPIO43/44, NO_ACK single-shot, literal page frames, request failure handling");
}
