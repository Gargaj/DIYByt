#include "pico/cyw43_arch.h"
#include "wlan.h"

#define _STR(x) #x
#define STR(x) _STR(x)
#define WIFI_SSID_STR STR(WIFI_SSID)
#define WIFI_PWD_STR STR(WIFI_PWD)

e_wlan_status wlan_status = WLAN_UNINITED;

e_wlan_status get_wlan_status()
{
  return wlan_status;
}

int check_wlan()
{
  int result = PICO_OK;
  switch ( wlan_status )
  {
    case WLAN_UNINITED:
    {
      cyw43_arch_enable_sta_mode();
      wlan_status = WLAN_DISCONNECTED;
    }
    break;
    case WLAN_DISCONNECTED:
    {
      result = cyw43_arch_wifi_connect_async( WIFI_SSID_STR, WIFI_PWD_STR, CYW43_AUTH_WPA2_AES_PSK );
      wlan_status = WLAN_CONNECTING;
    }
    break;
    case WLAN_CONNECTING:
    {
      cyw43_arch_poll();
      if ( cyw43_wifi_link_status( &cyw43_state, CYW43_ITF_STA ) == CYW43_LINK_JOIN )
      {
        wlan_status = WLAN_CONNECTED;
      }
    }
    break;
    case WLAN_CONNECTED:
    {
      cyw43_arch_poll();
      if ( cyw43_wifi_link_status( &cyw43_state, CYW43_ITF_STA ) != CYW43_LINK_JOIN )
      {
        wlan_status = WLAN_DISCONNECTED;
      }
    }
    break;
  }
  return result;
}