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
  time_t time_sec = to_ms_64_since_boot( get_absolute_time() ) / 1000;
  time_sec += current_time_sec;

  struct tm ltime;
  pico_localtime_r( &time_sec, &ltime );

  font8x8_drawstring( vscr, CP852_font, 0, 0, clock_synced ? 0xFF4488FF : 0xFFFFFFFF, "%02d:%02d:%02d", ltime.tm_hour, ltime.tm_min, ltime.tm_sec );
  font8x8_drawstring( vscr, CP852_font, 0, 8, clock_synced ? 0xFF4488FF : 0xFFFFFFFF, "%d", ltime.tm_year + 1900 );
  font8x8_drawstring( vscr, CP852_font, 0, 16, clock_synced ? 0xFF4488FF : 0xFFFFFFFF, "%02d/%02d", ltime.tm_mon + 1, ltime.tm_mday );
}