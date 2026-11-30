typedef enum
{
  WLAN_UNINITED,
  WLAN_DISCONNECTED,
  WLAN_CONNECTING,
  WLAN_CONNECTED
} e_wlan_status;

e_wlan_status get_wlan_status();
int check_wlan();