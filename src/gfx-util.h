extern unsigned char CP852_font[ 2048 ];

void font8x8_drawchar( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, char c);
void font8x8_drawstring( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, const char * fmt, ...);
void font8x8half_drawchar( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, char c);
void font8x8half_drawstring( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, const char * fmt, ...);