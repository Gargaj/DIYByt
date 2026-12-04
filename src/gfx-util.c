#include <stdio.h>
#include <stdarg.h>
#include "gfx.h"
#include "gfx-util.h"

void font8x8_drawchar( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, char c )
{
  for ( int y = 0; y < 8; y++ )
  {
    for ( int x = 0; x < 8; x++ )
    {
      if ( font[ c * 8 + y ] & ( 1 << ( 7 - x ) ) )
      {
        vscr[ ox + x + ( oy + y ) * SCRX ] = color;
      }
    }
  }
}

void font8x8_drawstring( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, const char * fmt, ... )
{
  va_list args;

  char str[ 256 ] = { 0 };
  va_start( args, fmt );
  vsnprintf( str, 256U, fmt, args );
  va_end( args );

  for ( int i = 0; i < 256 && str[ i ]; i++ )
  {
    font8x8_drawchar( vscr, font, ox, oy, color, str[ i ] );
    ox += 8;
  }
}

void font8x8half_drawchar( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, char c )
{
  for ( int y = 0; y < 8; y++ )
  {
    for ( int x = 0; x < 4; x++ )
    {
      if ( font[ c * 8 + y ] & ( 1 << ( 7 - ( x * 2 ) ) ) )
      {
        vscr[ ox + x + ( oy + y ) * SCRX ] = color;
      }
    }
  }
}

void font8x8half_drawstring( unsigned int * vscr, char * font, int ox, int oy, unsigned int color, const char * fmt, ... )
{
  va_list args;

  char str[ 256 ] = { 0 };
  va_start( args, fmt );
  vsnprintf( str, 256U, fmt, args );
  va_end( args );

  for ( int i = 0; i < 256 && str[ i ]; i++ )
  {
    font8x8half_drawchar( vscr, font, ox, oy, color, str[ i ] );
    ox += 4;
  }
}

const FONT_CHARACTER * font_drawchar( unsigned int * vscr, const FONT * font, int ox, int oy, unsigned int color, char c )
{
  for ( int i = 0; i < font->characterCount; i++ )
  {
    unsigned char * colorptr = (unsigned char *)&color;
    const FONT_CHARACTER * character = &font->characters[ i ];
    if ( character->id == c )
    {
      for ( int y = 0; y < character->height; y++ )
      {
        for ( int x = 0; x < character->width; x++ )
        {
          unsigned char v = font->bitmap[ character->x + x + ( character->y + y ) * font->width ];
          unsigned char * dstptr = (unsigned char *)&vscr[ ox + x + character->xoffset + ( oy + y + character->yoffset ) * SCRX ];
          dstptr[ 0 ] = ( colorptr[ 0 ] * v ) >> 8;
          dstptr[ 1 ] = ( colorptr[ 1 ] * v ) >> 8;
          dstptr[ 2 ] = ( colorptr[ 2 ] * v ) >> 8;
          dstptr[ 3 ] = ( colorptr[ 3 ] * v ) >> 8;
        }
      }

      return character;
    }
  }
  return NULL;
}

void font_drawstring( unsigned int * vscr, const FONT * font, int ox, int oy, unsigned int color, const char * text )
{
  for ( int i = 0; i < 256 && text[ i ]; i++ )
  {
    const FONT_CHARACTER * character = font_drawchar( vscr, font, ox, oy, color, text[ i ] );
    if ( character )
    {
      ox += character->xadvance;
    }
  }
}

void font_drawstringfmt( unsigned int * vscr, const FONT * font, int ox, int oy, unsigned int color, const char * fmt, ... )
{
  va_list args;

  char str[ 256 ] = { 0 };
  va_start( args, fmt );
  vsnprintf( str, 256U, fmt, args );
  va_end( args );

  font_drawstring( vscr, font, ox, oy, color, str );
}

int font_getwidth( const FONT * font, const char * text )
{
  int result = 0;
  for ( int s = 0; s < 256 && text[ s ]; s++ )
  {
    for ( int i = 0; i < font->characterCount; i++ )
    {
      const FONT_CHARACTER * character = &font->characters[ i ];
      if ( character->id == text[ s ] )
      {
        result += character->xadvance;
        break;
      }
    }
  }
  return result;
}
