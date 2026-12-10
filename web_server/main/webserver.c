#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_http_server.h"
#include "esp_log.h"

#include "webserver.h"

static const char *TAG = "ESP32 Server";

static int integer;
static char stringg[64];

// Serve the HTML form page.
static esp_err_t get_handler(httpd_req_t *req)
{
    const char resp[] =
        "<!DOCTYPE HTML>\n"
        "<html>\n"
        "<head>\n"
        "    <title>ESP Input Form</title>\n"
        "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
        "</head>\n"
        "<body>\n"
        "\n"
        "    <form id=\"intForm\">\n"
        "        int: <input type=\"text\" id=\"intInput\" name=\"int\">\n"
        "        <input type=\"submit\" value=\"Submit Int\">\n"
        "    </form>\n"
        "    <br>\n"
        "\n"
        "    <form id=\"strForm\">\n"
        "        string: <input type=\"text\" id=\"strInput\" name=\"str\">\n"
        "        <input type=\"submit\" value=\"Submit String\">\n"
        "    </form>\n"
        "    <br>\n"
        "\n"
        "    <div id=\"response\"></div>\n"
        "\n"
        "    <script>\n"
        "        document.getElementById(\"intForm\").addEventListener(\"submit\", function(event) {\n"
        "            event.preventDefault();\n"
        "\n"
        "            var intVal = document.getElementById(\"intInput\").value;\n"
        "            var params = \"int=\" + encodeURIComponent(intVal);\n"
        "\n"
        "            var xhr = new XMLHttpRequest();\n"
        "            xhr.open(\"GET\", \"/get?\" + params, true);\n"
        "\n"
        "            xhr.onreadystatechange = function() {\n"
        "                if (xhr.readyState === 4 && xhr.status === 200) {\n"
        "                    document.getElementById(\"response\").innerHTML = \"Response: \" + xhr.responseText;\n"
        "                }\n"
        "            };\n"
        "\n"
        "            xhr.send();\n"
        "        });\n"
        "\n"
        "        document.getElementById(\"strForm\").addEventListener(\"submit\", function(event) {\n"
        "            event.preventDefault();\n"
        "\n"
        "            var strVal = document.getElementById(\"strInput\").value;\n"
        "            var params = \"str=\" + encodeURIComponent(strVal);\n"
        "\n"
        "            var xhr = new XMLHttpRequest();\n"
        "            xhr.open(\"GET\", \"/get?\" + params, true);\n"
        "\n"
        "            xhr.onreadystatechange = function() {\n"
        "                if (xhr.readyState === 4 && xhr.status === 200) {\n"
        "                    document.getElementById(\"response\").innerHTML = \"Response: \" + xhr.responseText;\n"
        "                }\n"
        "            };\n"
        "\n"
        "            xhr.send();\n"
        "        });\n"
        "    </script>\n"
        "\n"
        "</body>\n"
        "</html>\n"
        "";

    httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

// Parse the query string and store the submitted values.
static esp_err_t get_handler_str(httpd_req_t *req)
{
    char *buf;
    size_t buf_len;

    buf_len = httpd_req_get_hdr_value_len(req, "Host") + 1;
    if (buf_len > 1) {
        buf = malloc(buf_len);
        if (httpd_req_get_hdr_value_str(req, "Host", buf, buf_len) == ESP_OK) {
            ESP_LOGI(TAG, "Host: %s", buf);
        }
        free(buf);
    }

    buf_len = httpd_req_get_url_query_len(req) + 1;
    if (buf_len > 1) {
        buf = malloc(buf_len);
        if (httpd_req_get_url_query_str(req, buf, buf_len) == ESP_OK) {
            ESP_LOGI(TAG, "Found URL query: %s", buf);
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
        }
        free(buf);
    }

    const char resp[] = "The data was sent ...";
    httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

static const httpd_uri_t uri_get = {
    .uri = "/",
    .method = HTTP_GET,
    .handler = get_handler,
    .user_ctx = NULL,
};

static const httpd_uri_t uri_get_input = {
    .uri = "/get",
    .method = HTTP_GET,
    .handler = get_handler_str,
    .user_ctx = NULL,
};

// Start the HTTP server and register both URI handlers.
esp_err_t webserver_start(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    esp_err_t ret = httpd_start(&server, &config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to start server: %s", esp_err_to_name(ret));
        return ret;
    }

    httpd_register_uri_handler(server, &uri_get);
    httpd_register_uri_handler(server, &uri_get_input);
    return ESP_OK;
}
