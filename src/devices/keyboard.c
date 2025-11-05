#include <lcom/lcf.h>

#include "keyboard.h"

int k_hook_id = 1;
uint8_t scancode;

int (kbc_subscribe_int)(uint8_t *bit_no){
    if (bit_no == NULL) return 1;
    *bit_no = BIT(k_hook_id);
    if (sys_irqsetpolicy(1,IRQ_REENABLE | IRQ_EXCLUSIVE,&k_hook_id) != 0) return 1;
    return 0;
}

int (kbc_unsubscribe_int)(){
    if (sys_irqrmpolicy(&k_hook_id) != 0) return 1;
    return 0;
}

void (kbc_ih)(){
    if (read_command_output(OUT_BUF,&scancode) != 0) return;
}

int enable_keyboard_interrupts(){
    uint8_t command;
    if (write_command_output(0x64,0x20) != 0) return 1;
    if (read_command_output(OUT_BUF,&command) != 0) return 1;
    command |= 1;
    if (write_command_output(0x64,0x60) != 0) return 1;
    if (write_command_output(IN_BUF,command) != 0) return 1;
    return 0;
}

int (read_command_output)(uint8_t port, uint8_t *output){
    if (output == NULL) return 1;
    
    uint8_t status, attemps = 10;

    while (attemps){
    if (util_sys_inb(KB_STAT_REG,&status) != 0) return 1;

    if ((status & OB_FULL) != 0){
        if (util_sys_inb(port,output) != 0) return 1;

        if ((status & (PARITY_ERR | TIMEO_ERR)) != 0) return 1;

        return 0;
    }
    attemps--;
    tickdelay(micros_to_ticks(DELAY_US));
    }

    return 1;
}

int write_command_output(uint8_t port, uint8_t commandbyte){
    uint8_t status, attemps = 10;

    while (attemps){
    if (util_sys_inb(KB_STAT_REG,&status) != 0) return 1;

    if ((status & IB_FULL) == 0){
        if (sys_outb(port,commandbyte) != 0) return 1;

        return 0;
    }
    tickdelay(micros_to_ticks(DELAY_US));
    attemps--;
    }

    return 1;
}
