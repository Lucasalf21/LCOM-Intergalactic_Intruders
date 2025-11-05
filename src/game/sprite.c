#include "sprite.h"

Sprite *spaceship;
Sprite *background;
Sprite *menubg;
Sprite *startgame;
Sprite *rulesbutton;
Sprite *zero;
Sprite *one;
Sprite *two;
Sprite *three;
Sprite *four;
Sprite *five;
Sprite *six;
Sprite *seven;
Sprite *eight;
Sprite *nine;
Sprite *asteroid;
Sprite *alien;
Sprite *projectile;
Sprite *gameover;
Sprite *finalscore;
Sprite *rules;
Sprite *mouse;


//função que está nos slides
Sprite *create_sprite_xpm(xpm_map_t sprite){

  Sprite *sp = (Sprite *) malloc (sizeof(Sprite));
  if( sp == NULL ) return NULL;

  xpm_image_t img;
  sp->map = (uint32_t *) xpm_load(sprite, XPM_8_8_8_8, &img);
  sp->height = img.height;
  sp->width = img.width;

  if( sp->map == NULL ) {
    free(sp);
    return NULL;
  }
  return sp;
}

void setup_sprites() {
    spaceship = create_sprite_xpm((xpm_map_t) spaceship_xpm);
    background = create_sprite_xpm((xpm_map_t) background_xpm);
    menubg = create_sprite_xpm((xpm_map_t) menubg_xpm);
    startgame = create_sprite_xpm((xpm_map_t) Start_Game_xpm);
    rulesbutton = create_sprite_xpm((xpm_map_t) rulesbutton_xpm);
    zero = create_sprite_xpm((xpm_map_t)zero_xpm);
    one = create_sprite_xpm((xpm_map_t)one_xpm);
    two = create_sprite_xpm((xpm_map_t)two_xpm);
    three = create_sprite_xpm((xpm_map_t)three_xpm);
    four = create_sprite_xpm((xpm_map_t)four_xpm);
    five = create_sprite_xpm((xpm_map_t)five_xpm);
    six = create_sprite_xpm((xpm_map_t)six_xpm);
    seven = create_sprite_xpm((xpm_map_t)seven_xpm);
    eight = create_sprite_xpm((xpm_map_t)eight_xpm);
    nine = create_sprite_xpm((xpm_map_t)nine_xpm);
    asteroid = create_sprite_xpm((xpm_map_t) asteroid_xpm);
    alien = create_sprite_xpm((xpm_map_t) alien_xpm);
    projectile = create_sprite_xpm((xpm_map_t) projectile_xpm);
    gameover = create_sprite_xpm((xpm_map_t) gameover_xpm);
    finalscore = create_sprite_xpm((xpm_map_t) score_xpm);
    rules = create_sprite_xpm((xpm_map_t) rules_xpm);
    mouse = create_sprite_xpm((xpm_map_t) mouse_xpm);
}

int draw_sprite_xpm(Sprite *sprite, int x, int y, uint8_t* framebuffer) { 
    uint16_t height = sprite->height;
    uint16_t width = sprite->width;
    uint32_t current_color;
    for (int h = 0 ; h < height ; h++) {
      for (int w = 0 ; w < width ; w++) {
        current_color = sprite->map[w + h*width];
        if (current_color == 0xEFFFFE) continue;
        if (vg_draw_pixel(x + w, y + h, current_color, framebuffer) != 0) return 1;
      }
    }
    return 0; 
}

//função que está nos slides
void destroy_sprite(Sprite *sp) {
if( sp == NULL )
return;
if( sp ->map )
free(sp->map);
free(sp);
sp = NULL; // XXX: pointer is passed by value
// should do this @ the caller
}

void unset_sprites(){
  destroy_sprite(spaceship);
  destroy_sprite(background);
  destroy_sprite(menubg);
  destroy_sprite(startgame);
  destroy_sprite(rulesbutton);
  destroy_sprite(zero);
  destroy_sprite(one);
  destroy_sprite(two);
  destroy_sprite(three);
  destroy_sprite(four);
  destroy_sprite(five);
  destroy_sprite(six);
  destroy_sprite(seven);
  destroy_sprite(eight);
  destroy_sprite(nine);
  destroy_sprite(asteroid);
  destroy_sprite(alien);
  destroy_sprite(projectile);
  destroy_sprite(gameover);
  destroy_sprite(finalscore);
  destroy_sprite(rules);
  destroy_sprite(mouse);
}
