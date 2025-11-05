#include "devices/keyboard.h"
#include "devices/timer.h"
#include "devices/video_gr.h"
#include <lcom/lcf.h>
#include "game/update.h"
#include "game/sprite.h"
#include "game/macros.h"
#include "devices/mouse.h"

extern uint8_t scancode;
extern Sprite *spaceship;
extern Sprite *background;
extern vbe_mode_info_t mode_info;
extern struct packet mouse_packet;
extern uint8_t byte_index;
extern int timer_counter;
extern int score;
int16_t x = 380, y = 480;
extern bool asteroid_created;
extern int x_asteroid;
extern int y_asteroid;
extern bool alien_created;
extern int x_alien;
extern int y_alien;
extern SystemState systemState;
extern MenuState menuState;
extern int score;

int projectile_x[MAX_PROJECTILES];
int projectile_y[MAX_PROJECTILES];
int projectile_velocity = -5;
bool projectile_active[MAX_PROJECTILES];
int mouse_x = 370, mouse_y = 280;

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    lcf_trace_calls("/home/lcom/labs/shared/proj/src/trace.txt");

    // enables to save the output of printf function calls on a file
    lcf_log_output("/home/lcom/labs/shared/proj/src/output.txt");

    // handles control over to LCF
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    lcf_cleanup();

    return 0;
}

int (proj_main_loop)(int argc, char *argv[]) {
    if (timer_set_frequency(0, 60) != 0) return 1;
    if (set_graphic_mode(DIRECT_COLOR_MODE) != 0) return 1;
    if (double_buffering(DIRECT_COLOR_MODE) != 0) return 1;

    setup_sprites();

    int ipc_status;
    message msg;
    uint8_t irq_set_kbc, irq_set_timer, irq_set_mouse;
    int asteroid_speed = 15;
    int alien_speed = 10;
    
    if (kbc_subscribe_int(&irq_set_kbc) != 0) return 1;
    if (timer_subscribe_int(&irq_set_timer) != 0) return 1;
    if (mouse_subscribe_int(&irq_set_mouse) != 0) return 1;
    if (send_mouse_command(DATA_REPORT_ON) != 0) return 1;

    draw_menu();
    draw_mouse(mouse_x,mouse_y);
    copy_to_main_framebuf();

    while (systemState == RUNNING) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            printf("driver_receive failed");
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE: 
                    if (msg.m_notify.interrupts & irq_set_kbc) {
                        kbc_ih();
                        update_state_kbd(scancode);
                        if (menuState == INGAME) {
                            move_spaceship(scancode, &x, &y);
                            if (check_collision_asteroid(x_asteroid, y_asteroid, x, y)) {
                                menuState = GAMEOVER;
                            }
                            copy_to_main_framebuf();
                        }
                    }

                    if (msg.m_notify.interrupts & irq_set_timer) {
                        if (menuState == INGAME) {
                            timer_int_handler();
                            draw_score(score);
                            if (alien_created)
                                draw_alien(x_alien,y_alien);

                            if(asteroid_created)
                                draw_asteroid(x_asteroid,y_asteroid);

                            // Move and draw projectiles
                            for (int i = 0; i < MAX_PROJECTILES; i++) {
                                if (projectile_active[i]) {
                                    projectile_y[i] += projectile_velocity;
                                    draw_projectile(projectile_x[i], projectile_y[i]);
                                    // Check for collision and handle other logic here
                                    if (projectile_active[i] && check_collision_projectile(projectile_x[i], projectile_y[i], x_alien, y_alien)){
                                        eliminate_alien();
                                        score += 100;
                                        projectile_active[i] = false;
                                    }
                                }
                            }

                            // Asteroid creation and movement
                            if (!asteroid_created && (timer_counter % 60 == 0)) {
                                srand(time(NULL));
                                int not_spawn = 0;
                                if (score < 800) {
                                    not_spawn = rand() % 3;
                                }
                                if (!not_spawn) {
                                    create_asteroid();
                                }
                            }
                            if (asteroid_created && (timer_counter % asteroid_speed) == 0) {
                                move_asteroid(&x_asteroid, &y_asteroid, &x, &y);
                                if (score >= 200 && score < 400) {
                                    asteroid_speed = 10;
                                }
                                if (score >= 400) {
                                    asteroid_speed = 7;
                                }
                                if (check_collision_asteroid(x_asteroid, y_asteroid, x, y)) {
                                    menuState = GAMEOVER;
                                }
                            }

                            // Alien creation and movement
                            if (!alien_created && (timer_counter % 60 == 0)) {
                                create_alien();
                            }
                            if (alien_created && (timer_counter % alien_speed == 0)) {
                                move_alien(&x_alien, &y_alien, &x, &y);
                                if (score >= 800){
                                    alien_speed = 5;
                                }
                                if (check_collision_alien(x_alien, y_alien, x, y)) {
                                    menuState = GAMEOVER;
                                }
                            }

                            copy_to_main_framebuf();
                        }
                        if (menuState == GAMEOVER) {
                            draw_gameover_screen();
                        }
                    }
                    if (msg.m_notify.interrupts & irq_set_mouse) {
                        mouse_ih();
                        sync_mouse();
                        if (byte_index == 3) {                     
                            mouse_bytes_to_packet();
                            if (menuState == START){
                                mouse_x += mouse_packet.delta_x;
                                mouse_y -= mouse_packet.delta_y;
                                if (mouse_x <= 0) mouse_x = 0; 
                                if (mouse_y <= 0) mouse_y = 0; 
                                if (mouse_x >= 780) mouse_x = 780; 
                                if (mouse_y >= 580) mouse_y = 580; 
                                draw_mouse(mouse_x,mouse_y);
                                if (mouse_packet.lb) {
                                    handle_mouse_click(mouse_x, mouse_y);
                                }
                            }
                            else if (menuState == INGAME){
                                if (mouse_packet.lb) {
                                int i;
                                for (i = 0; i < MAX_PROJECTILES; i++) {
                                    if (!projectile_active[i]) {
                                        projectile_x[i] = x + 32;
                                        projectile_y[i] = y;
                                        projectile_active[i] = true;
                                        break;
                                    }
                                }
                                
                                if (i == MAX_PROJECTILES) {
                                    // No available projectile slots, ignore new projectile
                                }
                                copy_to_main_framebuf();
                                }
                            }
                            byte_index = 0;
                        }                                        
                    }
                    break;
                default:
                    break;
            }
        }
    }

    if (send_mouse_command(DATA_REPORT_OFF) != 0) return 1;

    if (mouse_unsubscribe_int() != 0) return 1;
    if (kbc_unsubscribe_int() != 0) return 1;
    if (timer_unsubscribe_int() != 0) return 1;

    unset_sprites();
    if (vg_exit()) return 1;

    return 0;
}
