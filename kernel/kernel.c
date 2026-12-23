#include <stdint.h>
#include <stddef.h>
#include "limine.h"

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(3);
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request fb_req = {
  .id = LIMINE_FRAMEBUFFER_REQUEST_ID, .revision = 0
};
__attribute__((used, section(".limine_requests_start")))
static volatile LIMINE_REQUESTS_START_MARKER;
__attribute__((used, section(".limine_requests_end")))
static volatile LIMINE_REQUESTS_END_MARKER;

static inline void outb(uint16_t port, uint8_t value) {
  __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static void serial_init(void) {
  outb(0x3f9, 0x00); outb(0x3fb, 0x80);
  outb(0x3f8, 0x03); outb(0x3f9, 0x00);
  outb(0x3fb, 0x03); outb(0x3fa, 0xc7); outb(0x3fc, 0x0b);
}
static void serial_write(const char *s) {
  for (; *s; ++s) {
    while ((inb(0x3fd) & 0x20) == 0) { }
    outb(0x3f8, (uint8_t)*s);
  }
}
static inline uint8_t inb(uint16_t port) {
  uint8_t value;
  __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
  return value;
}

static void rect(struct limine_framebuffer *fb, uint64_t x, uint64_t y,
                 uint64_t w, uint64_t h, uint32_t c) {
  if (!fb || fb->bpp != 32) return;
  for (uint64_t yy=y; yy<y+h && yy<fb->height; yy++) {
    volatile uint32_t *p=(volatile uint32_t *)((uint8_t *)fb->address+yy*fb->pitch);
    for (uint64_t xx=x; xx<x+w && xx<fb->width; xx++) p[xx]=c;
  }
}
static void border(struct limine_framebuffer *f,int x,int y,int w,int h,uint32_t c) {
  rect(f,x,y,w,2,c); rect(f,x,y+h-2,w,2,c);
  rect(f,x,y,2,h,c); rect(f,x+w-2,y,2,h,c);
}
/* Compact 5x7 glyphs for the desktop labels. */
static const uint8_t glyphs[36][7] = {
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14}
};
static void label(struct limine_framebuffer *f,int x,int y,const char *s,uint32_t c) {
  for(;*s;s++,x+=6) {
    char ch=*s; int n=-1;
    if(ch>='A'&&ch<='Z') n=ch-'A';
    else if(ch>='0'&&ch<='9') n=26+ch-'0';
    else if(ch==' ') continue;
    if(n<0) continue;
    for(int r=0;r<7;r++) for(int b=0;b<5;b++)
      if(glyphs[n][r]&(1u<<(4-b))) rect(f,x+b,y+r,1,1,c);
  }
}
void kmain(void) {
  serial_init();
  serial_write("C00L_OS: kernel entry\r\n");
  if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
    serial_write("C00L_OS: unsupported Limine base revision\r\n");
    for (;;) __asm__ volatile ("hlt");
  }
  if(fb_req.response && fb_req.response->framebuffer_count) {
    serial_write("C00L_OS: framebuffer received\r\n");
    struct limine_framebuffer *f=fb_req.response->framebuffers[0];
    const uint32_t red=0xE00018,white=0xFFFFFF,gray=0x202020,black=0;
    rect(f,0,0,f->width,f->height,black);
    rect(f,0,f->height-34,f->width,34,gray);
    border(f,4,(int)f->height-30,82,26,red);
    label(f,14,(int)f->height-22,"COOL OS",white);
    rect(f,12,12,f->width-24,34,black);
    border(f,12,12,f->width-24,34,red);
    label(f,24,24,"COOL OS DESKTOP",white);
    const char *apps[]={"NOTEPAD","MINESWEEPER","TERMINAL","FILES","SETTINGS","BROWSER"};
    int cw=f->width>800?160:120;
    for(int i=0;i<6;i++) {
      int x=24+(i%3)*cw, y=68+(i/3)*82;
      rect(f,x+8,y+4,30,25,gray); border(f,x+8,y+4,30,25,red);
      label(f,x,y+38,apps[i],white);
    }
    int py=(int)f->height-112;
    if(py>240) {
      border(f,12,py,(int)f->width-24,54,red);
      label(f,24,py+12,"WELCOME TO COOL OS",white);
      label(f,24,py+30,"NATIVE OS EARLY BUILD",white);
    }
  }
  serial_write("C00L_OS: desktop rendered; kernel halted\r\n");
  for(;;) __asm__ volatile("hlt");
}
