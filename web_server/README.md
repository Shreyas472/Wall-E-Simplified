# ESP-IDF Web Server Example

This repository demonstrates how to run an HTTP web server on the ESP32-S3 and receive data from a browser using the ESP-IDF framework.

## Overview

The ESP32-S3 connects to a Wi-Fi network as a station (client) and starts a small HTTP server. The server hosts a page with two forms, one for an integer and one for a string. When a form is submitted, the browser sends the value to the ESP32-S3 as a `GET` request, and the firmware logs and stores the received value.

## Components Used

- ESP32-S3 Development Board (SRA board)
- 2.4 GHz Wi-Fi network
- A phone or computer on the same network, with a browser

## How It Works

1. **Wi-Fi Initialization:** The network stack, default event loop and default station interface are created, and the Wi-Fi driver is initialized.
2. **Wi-Fi Connection:** The station is configured with the SSID and password, then started and connected to the access point.
3. **HTTP Server:** The server is started and two URI handlers are registered: `/` and `/get`.
4. **Serving the Page:** A `GET /` request returns an HTML page with two forms and JavaScript that sends the form data with `XMLHttpRequest`.
5. **Receiving Data:** A `GET /get` request reads the query string, extracts the `int` or `str` parameter, stores it, and replies with `The data was sent ...`.

## Example Code

### `main/main.c`
```c
void app_main(void)
{
    nvs_flash_init();
    wifi_connect();
    webserver_start();
}
```

The Wi-Fi setup is in `main/wifi.c`, and the page and HTTP handlers are in `main/webserver.c`. The matching headers are `main/wifi.h` and `main/webserver.h`.

The query string is parsed in the `/get` handler:
```c
char param[32];
if (httpd_query_key_value(buf, "str", param, sizeof(param)) == ESP_OK) {
    strcpy(stringg, param);
    printf("%s\n", stringg);
    ESP_LOGI(TAG, "The string value = %s", param);
}
if (httpd_query_key_value(buf, "int", param, sizeof(param)) == ESP_OK) {
    integer = atoi(param);
    printf("%d\n", integer);
    ESP_LOGI(TAG, "The int value = %s", param);
}
```

## Explanation of Key Functions

### `wifi_connect()`
This function in `main/wifi.c` performs the Wi-Fi setup in four phases: initialize the network stack and event loop, configure the station with `WIFI_SSID` and `WIFI_PASSWORD`, start the Wi-Fi driver, and connect to the access point. The event handler prints the IP address once the board joins the network.

### `get_handler(httpd_req_t *req)`
This function serves the page at `/`. It sends an HTML document containing two forms and a JavaScript block that intercepts each submit, builds a query string, and sends it to `/get` without reloading the page.

### `get_handler_str(httpd_req_t *req)`
This function handles `/get`. It logs the `Host` header, reads the URL query string, and checks for the `str` and `int` keys. A string is copied into the global `stringg[64]`, an integer is converted with `atoi()` and stored in the global `integer`, and the handler replies with `The data was sent ...`.

### `webserver_start()`
This function in `main/webserver.c` starts the HTTP server with `httpd_start()` and registers the two URI handlers.

## Expected Output

When the board connects, the serial monitor prints the IP address assigned by the network:
```
WiFi connecting ...
WiFi connected ...
WiFi got IP ...
Connected. Open http://192.168.x.x in your browser
```

Open that URL in a browser on the same network to see the form.

Submitting `42` in the integer form then prints:
```
I (1234) ESP32 Server: Host: 192.168.x.x
I (1234) ESP32 Server: Found URL query: int=42
42
I (1234) ESP32 Server: The int value = 42
```

Submitting `hello` in the string form then prints:
```
I (1234) ESP32 Server: Host: 192.168.x.x
I (1234) ESP32 Server: Found URL query: str=hello
hello
I (1234) ESP32 Server: The string value = hello
```

In the browser, the response area below the forms shows:
```
Response: The data was sent ...
```

## Requirements

- ESP-IDF installed and configured (tested with v6.1.1)
- ESP32-S3 board (SRA board)
- 2.4 GHz Wi-Fi network
- A browser on the same network

## Building and Flashing

1. Open `main/wifi.c` and set `WIFI_SSID` and `WIFI_PASSWORD` to your network credentials.
2. Build and flash:

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- The ESP32-S3 and the browser must be on the same network.
- The ESP32-S3 supports only 2.4 GHz Wi-Fi, so use a 2.4 GHz network.
- A phone hotspot is a convenient way to test this. Set the hotspot name and password in `main/wifi.c`, flash the board, then check the hotspot's connected-devices list to confirm the ESP32-S3 has joined. The serial monitor also prints the IP address to open.
- Received strings are limited: `param[32]` in the handler means only the first 31 characters are kept, and `stringg[64]` is the storage buffer.
- The received values are kept in RAM and are lost when the board resets.
- The server only uses plain HTTP and handles `GET` requests; it is meant for learning, not for untrusted networks.

## References

- [ESP-IDF Documentation - HTTP Server](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/protocols/esp_http_server.html)
- [ESP-IDF Documentation - Wi-Fi Station](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/network/esp_wifi.html)
- [ESP-IDF Documentation - Event Loop](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/system/esp_event.html)
- [MDN - XMLHttpRequest](https://developer.mozilla.org/en-US/docs/Web/API/XMLHttpRequest)
- [IDF Examples - HTTP Server](https://github.com/espressif/esp-idf/tree/master/examples/protocols/http_server)
