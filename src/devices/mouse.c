#include <lcom/lcf.h>

#include "mouse.h"
#include "i8042.h"

int m_hook_id = 3;
uint8_t current_byte;
uint8_t byte_index = 0;
uint8_t bytes[3];
struct packet mouse_packet; 

int (mouse_subscribe_int)(uint8_t *bit_no){
    if (bit_no == NULL) return 1;
    *bit_no = BIT(m_hook_id);
    if (sys_irqsetpolicy(12,IRQ_REENABLE | IRQ_EXCLUSIVE,&m_hook_id) != 0) return 1;
    return 0;
}

int (mouse_unsubscribe_int)(){
    if (sys_irqrmpolicy(&m_hook_id) != 0) return 1;
    return 0;
}

void (mouse_ih)(){
  if (m_read_command_output(0x60,&current_byte) != 0) return;
}

int (m_read_command_output)(uint8_t port, uint8_t *output){
    if (output == NULL) return 1;
    
    uint8_t status;
    uint8_t attemps = 10;

    while (attemps){
    if (util_sys_inb(KB_STAT_REG,&status) != 0) return 1;

    if ((status & OB_FULL) != 0){
        if (util_sys_inb(port,output) != 0) return 1;

        if (!(status & BIT(5)) != 0) return 1;

        return 0;
    }
    attemps--;
    tickdelay(micros_to_ticks(DELAY_US));
    }

    return 1;
}

int (m_write_command_output)(uint8_t port, uint8_t commandbyte){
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

int (send_mouse_command)(uint8_t command){
    uint8_t attemps = 10;
    uint8_t mouse_feedback;

    while (attemps != 0 && mouse_feedback != ACK){
    if (m_write_command_output(KBC_IN_CMD, MOUSE_WRITE_BYTE) != 0) return 1;
    if (m_write_command_output(KBC_OUT_CMD, command) != 0) return 1;

    tickdelay(micros_to_ticks(DELAY_US));

    if (util_sys_inb(KBC_OUT_CMD, &mouse_feedback) != 0) return 1;
    if (mouse_feedback == ACK) return 0;
    attemps--;
  } 
  return 1;
}

void (mouse_bytes_to_packet)(){

  for (int i = 0 ; i < 3 ; i++) {
    mouse_packet.bytes[i] = bytes[i];
  }

  mouse_packet.lb = bytes[0] & LB;
  mouse_packet.mb = bytes[0] & MB;
  mouse_packet.rb = bytes[0] & RB;
  mouse_packet.x_ov = bytes[0] & X_OVFL;
  mouse_packet.y_ov = bytes[0] & Y_OVFL;
  mouse_packet.delta_x = (bytes[0] & MSB_X_DELTA) ? (0xFF00 | bytes[1]) : bytes[1];
  mouse_packet.delta_y = (bytes[0] & MSB_Y_DELTA) ? (0xFF00 | bytes[2]) : bytes[2];
}

void sync_mouse() {
    if ((current_byte & BIT(3)) && byte_index == 0) {
        bytes[0] = current_byte;
        byte_index++;
    }

    else if (byte_index > 0 && byte_index < 3) {                           
        bytes[byte_index] = current_byte;
        byte_index++;
    }
    else if (byte_index >= 3 || !(current_byte & BIT(3))) {
        byte_index = 0;
    }
}




