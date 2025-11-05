#include "update.h"

extern Sprite *spaceship;
extern Sprite *background;
extern Sprite *menubg;
extern Sprite *startgame;
extern Sprite *rulesbutton;
extern Sprite *zero;
extern Sprite *nine;
extern Sprite *zero;
extern Sprite *one;
extern Sprite *two;
extern Sprite *three;
extern Sprite *four;
extern Sprite *five;
extern Sprite *six;
extern Sprite *seven;
extern Sprite *eight;
extern Sprite *nine;
extern Sprite *asteroid;
extern Sprite *alien;
extern Sprite *projectile;
extern Sprite *gameover;
extern Sprite *finalscore;
extern Sprite *rules;
extern Sprite *mouse;

MenuState menuState = START;
SystemState systemState = RUNNING;

uint8_t *draw_framebuf;
uint8_t *main_framebuf;
uint8_t *second_framebuf;
uint8_t *background_buffer;
uint32_t framebuf_size;
extern vbe_mode_info_t mode_info;

int score = 0;

int move_spaceship(uint8_t scancode, int16_t *x, int16_t *y) {
    if (menuState != INGAME)
        return 0;

    int moved = 0;

    switch(scancode) {
        case W_KEY: // w
            (*y) -= 20;
            if (*y < 0) {
                *y = 0;
                break;
            }
            moved = 1;
            break;
        case A_KEY: // a
            (*x) -= 20;
            if (*x < 0) {
                *x = 0;
                break;
            }
            moved = 1;
            break;
        case S_KEY: // s
            (*y) += 20;
            if (*y > 480) {
                *y = 480;
                break;
            }
            moved = 1;
            break;
        case D_KEY: // d 
            (*x) += 20;
            if (*x > 720) {
                *x = 720;
                break;
            }
            moved = 1;
            break;
        default:
            break;
    }

    if (moved) {
        refresh_screen();
        if (draw_sprite_xpm(spaceship, *x, *y, draw_framebuf) != 0) return 1;
  }

    return 0;
}

/*ASTEROID FUNCTIONS*/

bool asteroid_created = false;
int x_asteroid, y_asteroid;

int create_asteroid(){
    y_asteroid = 0;
    x_asteroid = rand() % 700;

    asteroid_created = true;
    return draw_sprite_xpm(asteroid, x_asteroid, y_asteroid, draw_framebuf);
}

int move_asteroid(int *x, int *y, int16_t *x_ship, int16_t *y_ship){
    if (menuState != INGAME){
        return 0;
    }

    *y += 40;

    if (*y < 660){
        refresh_screen();
        if (draw_sprite_xpm(spaceship, *x_ship, *y_ship, draw_framebuf) != 0) return 1;
        if (draw_sprite_xpm(asteroid, *x, *y, draw_framebuf)) return 1;
        return 0;
    }

    asteroid_created = false;
    score += 50;
    refresh_screen();
    if (draw_sprite_xpm(spaceship, *x_ship, *y_ship, draw_framebuf) != 0) return 1;
    return 0;
}

bool check_collision_asteroid(int x_asteroid, int y_asteroid, int16_t x_ship, int16_t y_ship){
    bool overlap_x = (x_ship < x_asteroid + 130) && (x_asteroid < x_ship + 80);
    bool overlap_y = (y_ship < y_asteroid + 116) && (y_asteroid < y_ship + 120);

    return overlap_x && overlap_y;
}

/*ALIEN FUNCTIONS*/

bool alien_created, alien_pursuing;
int x_alien, y_alien, turn_counter = 0;

int create_alien(){
    srand(time(NULL));

    x_alien = 0;
    y_alien = rand() % 201;

    alien_created = true;
    return draw_sprite_xpm(alien, x_alien, y_alien, draw_framebuf);
}

int move_alien(int *x, int *y, int16_t *x_ship, int16_t *y_ship){
    if (!alien_pursuing){
        if (turn_counter >= 3){
            *x -= 20;
            if ((*x < *x_ship - 20) && (*x < *x_ship + 20)){
                *x = *x_ship;
                alien_pursuing = true;
            }
        } else if (turn_counter % 2 == 0){
            *x += 40;
            if (*x >= 680){
                turn_counter++;
            }
        } else{
            *x -= 40;
            if (*x <= 40){
                turn_counter++;
            }
        }

        refresh_screen();
        if (draw_sprite_xpm(spaceship, *x_ship, *y_ship, draw_framebuf) != 0) return 1;
        if (draw_sprite_xpm(alien, *x, *y, draw_framebuf))
        copy_to_main_framebuf();
        return 0;
    }

    *x = *x_ship;
    *y += 20;

    refresh_screen();
    if (draw_sprite_xpm(spaceship, *x_ship, *y_ship, draw_framebuf) != 0) return 1;
    if (draw_sprite_xpm(alien, *x, *y, draw_framebuf) != 0) return 1;
    return 0;
}

bool check_collision_alien(int x_alien, int y_alien, int16_t x_ship, int16_t y_ship){
    bool overlap_x = (x_ship < x_alien + 100) && (x_alien < x_ship + 80);
    bool overlap_y = (y_ship < y_alien + 75) && (y_alien < y_ship + 120);

    return overlap_x && overlap_y;
}

extern int16_t x, y;
extern int x_asteroid, y_asteroid;

void eliminate_alien(){
    alien_created = false;
    alien_pursuing = false;
    turn_counter = 0;
    if (asteroid_created){
        refresh_screen();
        draw_sprite_xpm(spaceship, x, y, draw_framebuf);
        draw_sprite_xpm(asteroid, x_asteroid, y_asteroid, draw_framebuf);
        return;
    }

    refresh_screen();
    draw_sprite_xpm(spaceship, x, y, draw_framebuf);
    return;
}

/*OTHER FUNCTIONS*/

bool check_collision_projectile(int x_projectile, int y_projectile, int x_alien, int y_alien){
    bool overlap_x = (x_alien < x_projectile + 15) && (x_projectile < x_alien + 100);
    bool overlap_y = (y_alien < y_projectile + 60) && (y_projectile < y_alien + 75);
    
    return overlap_x && overlap_y;
}

void update_state_kbd(uint8_t scancode) {
    switch (scancode) {
        case ESC_KEY:
            if (menuState == RULES) {
                menuState = START;
                draw_menu();
                copy_to_main_framebuf();
            } else {
                systemState = EXIT;
            }
            break;
        default:
            break;
    }
}

void draw_rules() {
    if (draw_sprite_xpm(menubg, 0, 0, draw_framebuf) != 0) return;
    if (draw_sprite_xpm(rules, 0, 0, draw_framebuf) != 0) return;
    copy_to_main_framebuf();
}


void draw_digit(int digit, int x, int y) {
    switch (digit) {
        case 0:
            draw_sprite_xpm(zero, x, y, draw_framebuf);
            break;
        case 1:
            draw_sprite_xpm(one, x, y, draw_framebuf);
            break;
        case 2:
            draw_sprite_xpm(two, x, y, draw_framebuf);
            break;
        case 3:
            draw_sprite_xpm(three, x, y, draw_framebuf);
            break;
        case 4:
            draw_sprite_xpm(four, x, y, draw_framebuf);
            break;
        case 5:
            draw_sprite_xpm(five, x, y, draw_framebuf);
            break;
        case 6:
            draw_sprite_xpm(six, x, y, draw_framebuf);
            break;
        case 7:
            draw_sprite_xpm(seven, x, y, draw_framebuf);
            break;
        case 8:
            draw_sprite_xpm(eight, x, y, draw_framebuf);
            break;
        case 9:
            draw_sprite_xpm(nine, x, y, draw_framebuf);
            break;
    }
}

void draw_score(int score) {
    int x = 650;
    int y = 20;

    if (score == 0) {
        draw_digit(0, x, y);
        return;
    }

    int digits[10];
    int num_digits = 0;

    while (score > 0) {
        digits[num_digits++] = score % 10;
        score /= 10;
    }

    for (int i = num_digits - 1; i >= 0; i--) {
        draw_digit(digits[i], x, y);
        x += 40;
    }
}

void draw_menu(){
    if (draw_sprite_xpm(menubg, 0, 0, draw_framebuf) != 0) return;
    if (draw_sprite_xpm(startgame, 280, 230, draw_framebuf) != 0) return;
    if (draw_sprite_xpm(rulesbutton, 280, 330, draw_framebuf) != 0) return;
    copy_to_main_framebuf();
}

int double_buffering(uint16_t mode) {
    if (frame_mapping(mode, &main_framebuf) != 0) return 1;
    
    framebuf_size = mode_info.XResolution * mode_info.YResolution * ((mode_info.BitsPerPixel + 7) / 8);
    
    second_framebuf = (uint8_t *) malloc(framebuf_size);
    
    draw_framebuf = second_framebuf;
    
    return 0;
}


void copy_to_main_framebuf() {
    memcpy(main_framebuf, draw_framebuf, framebuf_size);
}

void draw_background() {
    if (!background_buffer) {
        background_buffer = (uint8_t *) malloc(framebuf_size);
        memset(background_buffer, 0, framebuf_size);
        draw_sprite_xpm(background, 0, 0, background_buffer);
    }
    memcpy(draw_framebuf, background_buffer, framebuf_size);
}

void refresh_screen() {
    memcpy(draw_framebuf, background_buffer, framebuf_size);
}

void draw_alien(int x_ali ,int y_ali){
    if (draw_sprite_xpm(alien, x_ali, y_ali, draw_framebuf) != 0) return;
}

void draw_asteroid(int x_ast ,int y_ast){
    if (draw_sprite_xpm(asteroid, x_ast, y_ast, draw_framebuf) != 0) return;
}


void draw_projectile(int x, int y) {
    draw_sprite_xpm(projectile, x, y, draw_framebuf);
}

void draw_gameover_screen() {
    if (draw_sprite_xpm(menubg, 0, 0, draw_framebuf) != 0) return;
    if (draw_sprite_xpm(gameover, 240, 150, draw_framebuf) != 0) return;
    if (draw_sprite_xpm(finalscore, 260, 400, draw_framebuf) != 0) return;
    draw_final_score(score, 420, 400);
    copy_to_main_framebuf();
}

void draw_final_score(int score, int x, int y) {
    if (score == 0) {
        draw_digit(0, x, y);
        return;
    }

    int digits[10];
    int num_digits = 0;

    while (score > 0) {
        digits[num_digits++] = score % 10;
        score /= 10;
    }

    for (int i = num_digits - 1; i >= 0; i--) {
        draw_digit(digits[i], x, y);
        x += 40;
    }
}

void draw_mouse(int x, int y) {
    draw_menu();
    if (draw_sprite_xpm(mouse, x, y, draw_framebuf) != 0) {
        return;
    }
    copy_to_main_framebuf();
}

void handle_mouse_click(int x, int y) {
    if (menuState == START) {
        if (x >= 280 && x <= 460 && y >= 230 && y <= 280) //start button 
        {
            menuState = INGAME;
            draw_background();
            draw_sprite_xpm(spaceship, 380, 480, draw_framebuf);
            copy_to_main_framebuf();
        } else if (x >= 280 && x <= 460 && y >= 330 && y <= 380)//rules button 
        {
            menuState = RULES;
            draw_rules();
            copy_to_main_framebuf();
        }
    }
}
