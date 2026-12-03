#include "pico/time.h"
#include "hardware/gpio.h"

#include "gfx.h"

#define HUB75_PIN_R1  0
#define HUB75_PIN_G1  1
#define HUB75_PIN_B1  2
#define HUB75_PIN_R2  3
#define HUB75_PIN_G2  4
#define HUB75_PIN_B2  5
#define HUB75_PIN_A   6
#define HUB75_PIN_B   7
#define HUB75_PIN_C   8
#define HUB75_PIN_D   9
#define HUB75_PIN_E   10
#define HUB75_PIN_CLK 11
#define HUB75_PIN_LAT 12
#define HUB75_PIN_OE  13

#define HUB75_PIN_R1_MASK  (1 << HUB75_PIN_R1  )
#define HUB75_PIN_G1_MASK  (1 << HUB75_PIN_G1  )
#define HUB75_PIN_B1_MASK  (1 << HUB75_PIN_B1  )
#define HUB75_PIN_R2_MASK  (1 << HUB75_PIN_R2  )
#define HUB75_PIN_G2_MASK  (1 << HUB75_PIN_G2  )
#define HUB75_PIN_B2_MASK  (1 << HUB75_PIN_B2  )
#define HUB75_PIN_A_MASK   (1 << HUB75_PIN_A   )
#define HUB75_PIN_B_MASK   (1 << HUB75_PIN_B   )
#define HUB75_PIN_C_MASK   (1 << HUB75_PIN_C   )
#define HUB75_PIN_D_MASK   (1 << HUB75_PIN_D   )
#define HUB75_PIN_E_MASK   (1 << HUB75_PIN_E   )
#define HUB75_PIN_CLK_MASK (1 << HUB75_PIN_CLK )
#define HUB75_PIN_LAT_MASK (1 << HUB75_PIN_LAT )
#define HUB75_PIN_OE_MASK  (1 << HUB75_PIN_OE  )

#define HUB75_ABCDE_MASK (HUB75_PIN_A_MASK | HUB75_PIN_B_MASK | HUB75_PIN_C_MASK | HUB75_PIN_D_MASK | HUB75_PIN_E_MASK)
#define HUB75_RGB1_MASK (HUB75_PIN_R1_MASK | HUB75_PIN_G1_MASK | HUB75_PIN_B1_MASK)
#define HUB75_RGB2_MASK (HUB75_PIN_R2_MASK | HUB75_PIN_G2_MASK | HUB75_PIN_B2_MASK)

#define HUB75_ALLBITS_MASK 0x3FFF

#define BRIGHTNESS 64
#define CYCLES 4
#define CYCLETIME_US 5

// See https://docs.waveshare.com/LED
void gfx_init()
{
  gpio_init_mask( HUB75_ALLBITS_MASK );
  gpio_set_dir_masked( HUB75_ALLBITS_MASK, HUB75_ALLBITS_MASK );

  gpio_put( HUB75_PIN_CLK, 0 );
  gpio_put( HUB75_PIN_LAT, 0 );
  gpio_put( HUB75_PIN_OE, 1 );
}

unsigned char blit_buffer[ SCRX * SCRY / 2 * CYCLES ]; 

void gfx_blit( unsigned int * vscr )
{
  unsigned int * v1 = &vscr[ 0 ];
  unsigned int * v2 = &vscr[ SCRY * SCRX / 2 ];
  unsigned char * dst = blit_buffer;

  for ( int y = 0; y < SCRY / 2; y++ )
  {
    int cycleShift = 8 - CYCLES;
    for ( int c = 0; c < CYCLES; c++ )
    {
      unsigned char * d1 = (unsigned char *)v1;
      unsigned char * d2 = (unsigned char *)v2;
      for ( int x = 0; x < SCRX; x++ )
      {
        unsigned short c = 0;
        c |= ( ( ( (*d1++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_R1_MASK : 0;
        c |= ( ( ( (*d1++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_G1_MASK : 0;
        c |= ( ( ( (*d1++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_B1_MASK : 0;
        c |= ( ( ( (*d2++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_R2_MASK : 0;
        c |= ( ( ( (*d2++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_G2_MASK : 0;
        c |= ( ( ( (*d2++ * BRIGHTNESS) >> 8 ) >> cycleShift ) & 1 ) ? HUB75_PIN_B2_MASK : 0;
        d1++;
        d2++;
        *dst++ = c;
      }

      cycleShift++;
    }

    v1 += SCRX;
    v2 += SCRX;
  }

  dst = blit_buffer;
  for ( int y = 0; y < SCRY / 2; y++ )
  {
    int cycleShift = 8 - CYCLES;
    for ( int c = 0; c < CYCLES; c++ )
    {
      gpio_put( HUB75_PIN_OE, 1 );
      gpio_put_masked( HUB75_ABCDE_MASK, ( y & 0x1F ) << HUB75_PIN_A );
      for ( int x = 0; x < SCRX; x++ )
      {
        gpio_put_masked( HUB75_RGB1_MASK | HUB75_RGB2_MASK, *dst++ );

        gpio_put( HUB75_PIN_CLK, 1 );
        gpio_put( HUB75_PIN_CLK, 0 );
      }

      gpio_put( HUB75_PIN_LAT, 1 );
      gpio_put( HUB75_PIN_LAT, 0 );

      gpio_put( HUB75_PIN_OE, 0 );
      sleep_us( CYCLETIME_US << c );
      gpio_put( HUB75_PIN_OE, 1 );
    }
  }
}
