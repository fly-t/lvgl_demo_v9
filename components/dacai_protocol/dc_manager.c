#include "dc_manager.h"

#include "dc_transport.h"

int dc_manager_set_button_state(uint16_t screen_id,
                                uint16_t control_id,
                                dc_button_status_t status)
{
    uint8_t frame[DC_BUTTON_FRAME_SIZE];
    size_t length = dc_button_encode_set_state(frame, sizeof(frame),
                                               screen_id, control_id, status);
    if (length == 0U) {
        return -1;
    }

    return dc_transport_send(frame, length);
}
