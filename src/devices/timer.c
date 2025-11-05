#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int hook_id = 0;
int timer_counter = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
    uint8_t control_word;
    if (timer_get_conf(timer,&control_word) != 0) return 1;

    control_word = (control_word & 0x0F) | TIMER_LSB_MSB;

    uint32_t initial = TIMER_FREQ / freq;
    uint8_t msb, lsb;

    if (util_get_LSB(initial,&lsb) != 0) return 1;
    if (util_get_MSB(initial,&msb) != 0) return 1;

    uint8_t timerport;
    switch (timer)
    {
    case 0:
        timerport = TIMER_0;
        control_word |= TIMER_SEL0;
        break;
    case 1:
        timerport = TIMER_1;
        control_word |= TIMER_SEL1;
        break;
    case 2:
        timerport = TIMER_2;
        control_word |= TIMER_SEL2;
        break;
    default:
        return 1;
    }

    if (sys_outb(TIMER_CTRL,control_word) != 0) return 1;

    if (sys_outb(timerport,lsb) != 0) return 1;

    if (sys_outb(timerport,msb) != 0) return 1;

    return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) return 1;
    *bit_no = BIT(hook_id);
    if (sys_irqsetpolicy(TIMER0_IRQ,IRQ_REENABLE,&hook_id) != 0) return 1;
    return 0;
}

int (timer_unsubscribe_int)() {
    if (sys_irqrmpolicy(&hook_id) != 0) return 1;
    return 0;
}

void (timer_int_handler)() {
  timer_counter++;
}


int (timer_get_conf)(uint8_t timer, uint8_t *st) {
    if (st == NULL) return 1;

    uint8_t rb_command;

    rb_command = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

    if (sys_outb(TIMER_CTRL, rb_command) != 0) return 1;

    uint8_t timerport;
    switch(timer){
        case 0:
        timerport = TIMER_0;
        break;
        case 1:
        timerport = TIMER_1;
        break;
        case 2:
        timerport = TIMER_2;
        break;
        default:
        return 1;
    }

    if (util_sys_inb(timerport,st) != 0) return 1;

    return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {

    union timer_status_field_val val;

    val.byte = st;

    switch (field){
        case tsf_all:
        timer_print_config(timer,field,val);
        break;
        case tsf_initial:
        st = ((st >> 4) & 0x03);
        if (st == 1) val.in_mode = LSB_only;
        else if (st == 2) val.in_mode = MSB_only;
        else if (st == 3) val.in_mode = MSB_after_LSB;
        else val.in_mode = INVAL_val;
        timer_print_config(timer,field,val);
        break;
        case tsf_mode:
        st = ((st >> 1) & 0x07);
        if (st == 6) val.count_mode = 2;
        else if (st == 7) val.count_mode = 3;
        else val.count_mode = st;
        timer_print_config(timer,field,val);
        break;
        case tsf_base:
        st = (st & TIMER_BCD);
        if (st == 0) val.bcd = false;
        else val.bcd = true;
        timer_print_config(timer,field,val);
        break;
        default:
        return 1;
    }

    return 0;
}

