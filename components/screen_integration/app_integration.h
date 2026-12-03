#ifndef APP_INTEGRATION_H
#define APP_INTEGRATION_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*app_integration_sender_t)(const uint8_t *data, size_t length);

/* 注册 LVGL 按钮映射，并在指定发送函数后端之间切换。 */
void app_integration_init(void);
void app_integration_set_sender(app_integration_sender_t sender);
void app_integration_receiver(uint8_t *data, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif
