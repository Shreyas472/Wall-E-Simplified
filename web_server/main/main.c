#include "nvs_flash.h"

#include "webserver.h"
#include "wifi.h"

void app_main(void)
{
    nvs_flash_init();
    wifi_connect();
    webserver_start();
}
