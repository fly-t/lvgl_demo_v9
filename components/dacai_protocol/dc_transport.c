#include "dc_transport.h"

static dc_transport_sender_t s_sender;

void dc_transport_set_sender(dc_transport_sender_t sender)
{
    s_sender = sender;
}

int dc_transport_send(const uint8_t *data, size_t length)
{
    if (data == NULL || length == 0U || s_sender == NULL) {
        return -1;
    }

    return s_sender(data, length);
}
