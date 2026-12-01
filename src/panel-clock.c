#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "pico/time.h"
#include "pico/util/datetime.h"
#include "pico/async_context_threadsafe_background.h"
#include "pico/cyw43_arch.h"

#include "lwip/apps/sntp.h"
#include "lwip/netif.h"

#include "fonts/gobold-thin_20.h"
#include "fonts/gobold-thin_10.h"
#include "fonts/retro-computer_7.h"

#include "gfx.h"
#include "gfx-util.h"

time_t current_time_sec = 0;
char clock_inited = 0;
char clock_synced = 0;

void sntp_set_system_time_us( uint32_t sec, uint32_t us )
{
  clock_synced = 1;
  current_time_sec = sec - 2208988800u - to_ms_64_since_boot( get_absolute_time() ) / 1000;
}

int lasttimer = 0;
void clock_update()
{
  if ( !clock_inited )
  {
    sntp_setoperatingmode( SNTP_OPMODE_POLL );
    sntp_init();

    clock_inited = 1;
  }
}

void clock_draw( unsigned int * vscr )
{
  const uint64_t time_msec = to_ms_64_since_boot( get_absolute_time() );
  if ( !clock_synced )
  {
    char s[] = "SYNCING   ";
    s[ 7 ] = ( ( time_msec % 1000 ) > 250 ) ? '.' : ' ';
    s[ 8 ] = ( ( time_msec % 1000 ) > 500 ) ? '.' : ' ';
    s[ 9 ] = ( ( time_msec % 1000 ) > 750 ) ? '.' : ' ';
    int w = font_getwidth( &retro_computer_7, s );
    font_drawstring( vscr, &retro_computer_7, ( SCRX - w ) / 2, ( SCRY - 8 ) / 2, GFX_RGB( 0xff, 0x00, 0x00 ), s );
    return;
  }

  time_t time_sec = time_msec / 1000;
  time_sec += current_time_sec;

  struct tm ltime;
  pico_localtime_r( &time_sec, &ltime );

  char s[ 16 ];
  snprintf( s, 16, "% 2d%c%02d", ltime.tm_hour, ( time_msec % 1000 ) < 500 ? ' ' : ':', ltime.tm_min );
  int w = font_getwidth( &gobold_thin_20, s );
  font_drawstring   ( vscr, &gobold_thin_20, 50 - w,  0, GFX_RGB( 0x0d, 0xb4, 0xf2 ), s );
  font_drawstringfmt( vscr, &gobold_thin_10, 50    , 12, GFX_RGB( 0xed, 0xa8, 0x14 ), "%02d", ltime.tm_sec );

  static const char * month_names[] = { "JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC" };
  snprintf( s, 16, "%04d %3s %02d", ltime.tm_year + 1900, month_names[ ltime.tm_mon ], ltime.tm_mday );
  w = font_getwidth( &retro_computer_7, s );
  font_drawstring( vscr, &retro_computer_7, ( SCRX - w ) / 2, 22, GFX_RGB( 0x44, 0x44, 0x44 ), s );
}