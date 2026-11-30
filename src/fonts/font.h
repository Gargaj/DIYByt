#ifndef FONT_CHARACTER
typedef struct FONT_CHARACTER
{
  char id;
  unsigned short x;
  unsigned short y;
  unsigned short width;
  unsigned short height;
  unsigned short xoffset;
  unsigned short yoffset;
  unsigned short xadvance;
} FONT_CHARACTER;

typedef struct FONT
{
  const unsigned char * bitmap;
  int width;
  int height;
  const FONT_CHARACTER * characters;
  int characterCount;
} FONT;
#endif