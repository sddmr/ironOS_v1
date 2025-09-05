#include "framebuffer.h"
#include "font8x8.h"

fb_t fb = {0};

static uint32_t pack_color(uint8_t r, uint8_t g, uint8_t b) {
    if (fb.bpp == 32) {
        uint32_t col = (r << fb.red_pos) | (g << fb.green_pos) | (b << fb.blue_pos);
        return col;
    } else if (fb.bpp == 24) {
        uint32_t col = (r << fb.red_pos) | (g << fb.green_pos) | (b << fb.blue_pos);
        return col;
    } else {
        // fallback grayscale
        uint8_t gray = (uint8_t)((r + g + b) / 3);
        return gray;
    }
}

uint32_t rgb(uint8_t r, uint8_t g, uint8_t b) { return pack_color(r,g,b); }

void fb_init_from_multiboot(void* info) {
    // parse multiboot2 tags to find framebuffer info (tag type 8)
    uint8_t* p = (uint8_t*)info;
    p += 8; // skip total_size + reserved
    while (1) {
        uint32_t type = *(uint32_t*)p;
        uint32_t size = *(uint32_t*)(p + 4);
        if (type == 0) break; // end
        if (type == 8) {
            uint8_t* q = p + 8;
            uint64_t addr = *(uint64_t*)(q + 0);
            fb.addr = (uint8_t*)(uintptr_t)addr;
            fb.pitch = *(uint32_t*)(q + 8);
            fb.width = *(uint32_t*)(q + 12);
            fb.height= *(uint32_t*)(q + 16);
            fb.bpp   = *(uint8_t*)(q + 20);
            fb.type  = *(uint8_t*)(q + 21);
            fb.red_pos   = *(uint8_t*)(q + 22);
            fb.green_pos = *(uint8_t*)(q + 23);
            fb.blue_pos  = *(uint8_t*)(q + 24);
            break;
        }
        // align to 8
        p += (size + 7) & ~7;
    }
    // Fallback if not provided
    if (!fb.addr) {
        fb.addr = (uint8_t*)0xA0000;
        fb.width = 640; fb.height = 480; fb.pitch = 640; fb.bpp = 8;
        fb.red_pos = 0; fb.green_pos = 0; fb.blue_pos = 0;
    }
}

void fb_putpixel(int x, int y, uint32_t color) {
    if ((unsigned)x >= fb.width || (unsigned)y >= fb.height) return;
    uint8_t* row = fb.addr + y * fb.pitch;
    if (fb.bpp == 32) {
        ((uint32_t*)row)[x] = color;
    } else if (fb.bpp == 24) {
        uint8_t* px = row + x * 3;
        px[0] = (color >> fb.blue_pos) & 0xFF;
        px[1] = (color >> fb.green_pos) & 0xFF;
        px[2] = (color >> fb.red_pos) & 0xFF;
    } else if (fb.bpp == 8) {
        row[x] = (uint8_t)color;
    }
}

void fb_clear(uint32_t color) {
    for (uint32_t y=0; y<fb.height; ++y)
        for (uint32_t x=0; x<fb.width; ++x)
            fb_putpixel(x,y,color);
}

void fb_fill_rect(int x, int y, int w, int h, uint32_t color) {
    for (int j=0; j<h; ++j)
        for (int i=0; i<w; ++i)
            fb_putpixel(x+i, y+j, color);
}

static void circle8(int xc,int yc,int x,int y,uint32_t c){
    fb_putpixel(xc+x, yc+y, c);
    fb_putpixel(xc-x, yc+y, c);
    fb_putpixel(xc+x, yc-y, c);
    fb_putpixel(xc-x, yc-y, c);
    fb_putpixel(xc+y, yc+x, c);
    fb_putpixel(xc-y, yc+x, c);
    fb_putpixel(xc+y, yc-x, c);
    fb_putpixel(xc-y, yc-x, c);
}

static void draw_filled_circle(int xc,int yc,int r,uint32_t c){
    int x=0,y=r,d=3-2*r;
    while(y>=x){
        for(int i=xc-x;i<=xc+x;i++){ fb_putpixel(i,yc+y,c); fb_putpixel(i,yc-y,c); }
        for(int i=xc-y;i<=xc+y;i++){ fb_putpixel(i,yc+x,c); fb_putpixel(i,yc-x,c); }
        x++;
        if(d>0){ y--; d=d+4*(x-y)+10; } else { d=d+4*x+6; }
    }
}

void fb_rounded_rect(int x,int y,int w,int h,int r,uint32_t color){
    fb_fill_rect(x+r,y, w-2*r, h, color);
    fb_fill_rect(x, y+r, r, h-2*r, color);
    fb_fill_rect(x+w-r, y+r, r, h-2*r, color);
    draw_filled_circle(x+r, y+r, r, color);
    draw_filled_circle(x+w-r-1, y+r, r, color);
    draw_filled_circle(x+r, y+h-r-1, r, color);
    draw_filled_circle(x+w-r-1, y+h-r-1, r, color);
}

void fb_draw_text(int x, int y, const char* s, uint32_t color, int scale){
    for (const char* p=s; *p; ++p){
        unsigned char ch = (unsigned char)*p;
        const uint8_t* glyph = font8x8_basic[ch];
        for (int row=0; row<8; ++row){
            uint8_t bits = glyph[row];
            for (int col=0; col<8; ++col){
                if (bits & (1 << col)){
                    for (int dy=0; dy<scale; ++dy)
                        for (int dx=0; dx<scale; ++dx)
                            fb_putpixel(x + (col*scale)+dx, y + (row*scale)+dy, color);
                }
            }
        }
        x += 8*scale + scale; // spacing
    }
}

void fb_delay(volatile uint32_t cycles){
    while (cycles--) { __asm__ __volatile__("pause"); }
}
