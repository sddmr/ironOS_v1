#include <stdint.h>
#include "framebuffer.h"

static void draw_welcome_screen(){
    // Black background
    fb_clear(rgb(0,0,0));
    // Big "IronOS" and "Welcome" in pixel style
    const char* t1 = "IronOS";
    const char* t2 = "Welcome";
    int scale1 = 12;  // big
    int scale2 = 6;   // smaller
    int x1 = (int)(fb.width*0.25);
    int y1 = (int)(fb.height*0.35);
    fb_draw_text(x1, y1, t1, rgb(255,255,255), scale1);
    fb_draw_text(x1 + 40, y1 + 9*scale1 + 20, t2, rgb(200,200,200), scale2);
}

static uint8_t clampi(int v){ if(v<0) return 0; if(v>255) return 255; return (uint8_t)v; }

static void draw_home_gradient(){
    // approximate the teal->black->green diagonal gradient
    for (uint32_t y=0; y<fb.height; ++y){
        for (uint32_t x=0; x<fb.width; ++x){
            float fx = (float)x / (float)fb.width;
            float fy = (float)y / (float)fb.height;
            float t1 = 1.0f - (fx*0.9f + (1.0f-fy)*0.6f);
            float t2 = fx*0.9f;
            int r = 0;
            int g = (int)(255.0f * (t2));
            int b = (int)(255.0f * (t1));
            if (g<0) g=0; if(g>255) g=255;
            if (b<0) b=0; if(b>255) b=255;
            fb_putpixel(x,y, rgb((uint8_t)r,(uint8_t)g,(uint8_t)b));
        }
    }
}

static void draw_home_icons(){
    // Bottom pill with two icons
    int pill_w = (int)(fb.width*0.2);
    int pill_h = (int)(fb.height*0.08);
    int x = (fb.width - pill_w)/2;
    int y = (int)(fb.height*0.82);
    fb_rounded_rect(x,y,pill_w,pill_h,pill_h/2, rgb(255,255,255));

    // gear (left)
    int cx = x + pill_w/3;
    int cy = y + pill_h/2;
    // simple gear
    for(int r=12; r>6; --r){
        for(int a=0;a<360;a+=10){
            int ox = (int)(r * __builtin_cosf(a*3.14159f/180.0f));
            int oy = (int)(r * __builtin_sinf(a*3.14159f/180.0f));
            fb_putpixel(cx+ox, cy+oy, rgb(80,80,80));
        }
    }
    // center hole
    for(int r=0;r<4;++r){
        for(int a=0;a<360;a+=6){
            int ox = (int)(r * __builtin_cosf(a*3.14159f/180.0f));
            int oy = (int)(r * __builtin_sinf(a*3.14159f/180.0f));
            fb_putpixel(cx+ox, cy+oy, rgb(230,230,230));
        }
    }

    // arc-reactor like icon (right)
    int cx2 = x + 2*pill_w/3;
    int cy2 = cy;
    for(int r=1; r<=12; ++r){
        for(int a=0;a<360;a+=2){
            int ox = (int)(r * __builtin_cosf(a*3.14159f/180.0f));
            int oy = (int)(r * __builtin_sinf(a*3.14159f/180.0f));
            fb_putpixel(cx2+ox, cy2+oy, rgb(80,80,80));
        }
    }
    // inner triangle style
    for(int i=0;i<20;i++){
        fb_putpixel(cx2-2+i, cy2, rgb(80,80,80));
        fb_putpixel(cx2-10+i/2, cy2+8-i/2, rgb(80,80,80));
        fb_putpixel(cx2+10-i/2, cy2+8-i/2, rgb(80,80,80));
    }

    // version text bottom-right
    const char* ver = "ironos_v1";
    fb_draw_text(fb.width - 9*8*2 - 10, fb.height - 8*2 - 10, ver, rgb(240,240,240), 2);
}

void kernel_main(uint32_t magic, void* mb_info){
    (void)magic;
    fb_init_from_multiboot(mb_info);

    // Welcome splash (black)
    draw_welcome_screen();
    fb_delay(150000000);

    // Home screen
    draw_home_gradient();
    draw_home_icons();

    // Halt loop
    for(;;){ __asm__ __volatile__("hlt"); }
}
