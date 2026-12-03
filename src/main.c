#include <stdio.h>
#include <stdlib.h>
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include "gfx.h"
#include "gfx-util.h"
#include "wlan.h"
#include "panel-clock.h"

int main()
{
  gfx_init();
  cyw43_arch_init();

  setenv( "TZ", "CET-1CEST", 1 );
  tzset();

  unsigned int vscr[ SCRX * SCRY ];
  
  int error = 0;
  while ( 1 )
  {
    int result = check_wlan();
    if ( result != PICO_OK )
    {
      error = result;
    }

    if ( get_wlan_status() == WLAN_CONNECTED )
    {
      clock_update();
    }

    memset( vscr, 0, sizeof( unsigned int ) * SCRX * SCRY );

    clock_draw( vscr );

    if ( get_wlan_status() != WLAN_CONNECTED )
    {
      static const char no_wifi_icon[] =
      {
        1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,1,
        1,0,0,1,1,1,1,0,0,1,
        1,0,1,0,0,0,0,1,0,1,
        1,0,0,0,1,1,0,0,0,1,
        1,0,0,1,0,0,1,0,0,1,
        1,0,0,0,0,0,0,0,0,1,
        1,0,0,0,1,1,0,0,0,1,
        1,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,
      };

      unsigned int color = get_wlan_status() == WLAN_CONNECTING ? GFX_RGB( 255, 127, 0 ) : GFX_RGB( 255, 0, 0 );
      for ( int y = 0; y < 10; y++ )
      {
        for ( int x = 0; x < 10; x++ )
        {
          vscr[ x + SCRX - 15 + ( y + 3 ) * SCRX ] = no_wifi_icon[ x + y * 10 ] ? color : 0;
        }
      }
    }

    gfx_blit( vscr );
  }
}
