#ifndef DC_TRANSPORT_H
#define DC_TRANSPORT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 发送函数指针 */
typedef int (*dc_sender_fnt)(const uint8_t *data, size_t length);

/* 设置当前传输后端的发送函数；传入 NULL 表示暂时不可发送。 */
void dc_transport_set_sender(dc_sender_fnt sender);

/* 通过当前绑定的后端发送数据，成功返回发送字节数，失败返回负数。 */
int dc_sender(const uint8_t *data, size_t length);

/* 将接收到的数据压入队列 */
void dc_receiver(const uint8_t *data, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif
