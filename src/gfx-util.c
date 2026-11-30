#include <stdio.h>
#include <stdarg.h>
#include "gfx.h"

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