#ifndef HOST_ESP_ERR_H
#define HOST_ESP_ERR_H
typedef int esp_err_t;
#define ESP_OK 0
void host_esp_error_check(esp_err_t error);
#define ESP_ERROR_CHECK(call) do { host_esp_error_check(call); } while (0)
#endif
