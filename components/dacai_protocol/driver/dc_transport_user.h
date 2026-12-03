#ifndef DC_TRANSPORT_H
#define DC_TRANSPORT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#define uchar  unsigned char
#define uint8  unsigned char
#define uint16 unsigned short int
#define uint32 unsigned long
#define int16  short int
#define int32  long


/* 发送函数指针 */
typedef int (*dc_sender_fnt)(const uint8_t *data, size_t length);

/* 设置当前传输后端的发送函数；传入 NULL 表示暂时不可发送。 */
void dc_transport_set_sender(dc_sender_fnt sender);

/* 通过当前绑定的后端发送数据，成功返回发送字节数，失败返回负数。 */
int dc_sender(const uint8_t *data, size_t length);
int dc_sender_char(const uint8_t data);

/* 将接收到的数据压入队列 */
void dc_receiver(const uint8_t *data, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif
