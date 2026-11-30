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
      unsigned int color = get_wlan_status() == WLAN_CONNECTING ? GFX_RGB( 255, 255, 0 ) : GFX_RGB( 255, 0, 0 );
      for ( int y = 0; y < 4; y++ )
      {
        for ( int x = 0; x < 4; x++ )
        {
          vscr[ x + SCRX - 8 + ( y + SCRY - 8 ) * SCRX ] = GFX_RGB( 255, 0, 0 );
        }
      }
    }

    gfx_blit( vscr );
  }
}
