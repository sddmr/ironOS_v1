#pragma once
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t* addr;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    uint8_t  bpp;
    uint8_t  type; // 1 indexed color, 2 direct color
    uint32_t red_pos, red_mask;
    uint32_t green_pos, green_mask;
    uint32_t blue_pos, blue_mask;
} fb_t;

extern fb_t fb;

void fb_init_from_multiboot(void* mb_info);
void fb_clear(uint32_t color);
void fb_putpixel(int x, int y, uint32_t color);
void fb_fill_rect(int x, int y, int w, int h, uint32_t color);
void fb_rounded_rect(int x,int y,int w,int h,int r,uint32_t color);
void fb_draw_text(int x, int y, const char* s, uint32_t color, int scale);
void fb_delay(volatile uint32_t cycles);
uint32_t rgb(uint8_t r, uint8_t g, uint8_t b);
