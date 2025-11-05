#include <lcom/lcf.h>
#include "video_gr.h"

vbe_mode_info_t mode_info;
unsigned int bytes_per_pixel;

int (set_graphic_mode)(uint16_t mode){
  reg86_t r;
  
  memset(&r, 0, sizeof(r));

  r.ax = 0x4F02;
  r.bx = 1<<14| mode;
  r.intno = 0x10;

  if( sys_int86(&r) != OK ) {
    printf("\tvg_exit(): sys_int86() failed \n");
    return 1;
  }
  return 0;
}

int (frame_mapping)(uint16_t mode, uint8_t** framebuffer){
  int r;
  struct minix_mem_range mr;

  memset(&mode_info,0,sizeof(mode_info));
  if (vbe_get_mode_info(mode,&mode_info) != 0) return 1;

  bytes_per_pixel = (mode_info.BitsPerPixel + 7) / 8;
  unsigned int framebuffer_size = mode_info.XResolution * mode_info.YResolution * bytes_per_pixel;

  mr.mr_base = mode_info.PhysBasePtr;	
  mr.mr_limit = mr.mr_base + framebuffer_size;  

  if( OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr))){
    printf("sys_privctl (ADD_MEM) failed: %d\n", r);
    return 1;}

  *framebuffer = vm_map_phys(SELF, (void *)mr.mr_base, framebuffer_size);

  if(framebuffer == MAP_FAILED){
    printf("couldn't map video memory");
    return 1;}

  return 0;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color, uint8_t *framebuffer){
  if (x < 0 || y < 0 || x >= mode_info.XResolution || y >= mode_info.YResolution) return 0;
  unsigned int pos = (mode_info.XResolution * y + x) * bytes_per_pixel;
  if (memcpy(&framebuffer[pos],&color,bytes_per_pixel) == NULL) return 1;  
  return 0;
}


int (draw_xpm_pixmap)(xpm_map_t xpm, uint16_t x, uint16_t y, uint8_t* draw_framebuf) {
    xpm_image_t image;
    uint8_t *map = xpm_load(xpm, XPM_INDEXED, &image);
    
    unsigned int pos = (mode_info.XResolution * y + x) * bytes_per_pixel;

    for (int i = 0; i < image.height; i++) {
        for (int j = 0; j < image.width; j++) {
            if (x + j < 0 || x + j >= mode_info.XResolution || y + i < 0 || y + i >= mode_info.YResolution)
                return 1;
                
            if (memcpy(&draw_framebuf[pos], map, bytes_per_pixel) == NULL)
                return 1;

            map++;
            pos += bytes_per_pixel;
        }
        pos += (mode_info.XResolution - image.width) * bytes_per_pixel;
    }
    
    return 0;
}
