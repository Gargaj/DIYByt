#define SCRX 64
#define SCRY 32

#define GFX_RGB(r,g,b) ((r) | ((g)<<8) | ((b)<<16))

void gfx_init();
void gfx_blit( unsigned int * vscr );