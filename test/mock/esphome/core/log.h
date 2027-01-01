#pragma once
#include <cstdio>
#define ESP_LOGI(tag, ...) ((void) snprintf(nullptr, 0, __VA_ARGS__))
#define ESP_LOGW ESP_LOGI
#define ESP_LOGD ESP_LOGI
#define ESP_LOGE ESP_LOGI
#define ESP_LOGCONFIG ESP_LOGI
#define YESNO(b) ((b) ? "YES" : "NO")
#define ONOFF(b) ((b) ? "ON" : "OFF")
#define LOG_UPDATE_INTERVAL(x)
