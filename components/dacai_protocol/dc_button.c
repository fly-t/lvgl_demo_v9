#include "dc_button.h"

size_t dc_button_encode_set_state(uint8_t *buffer,
                                  size_t buffer_size,
                                  uint16_t screen_id,
                                  uint16_t control_id,
                                  dc_button_status_t status)
{
    if (buffer == NULL || buffer_size < DC_BUTTON_FRAME_SIZE ||
        (status != DC_BUTTON_RELEASED && status != DC_BUTTON_PRESSED)) {
        return 0U;
    }

    buffer[0] = DC_BUTTON_FRAME_HEADER;
    buffer[1] = DC_BUTTON_COMMAND;
    buffer[2] = DC_BUTTON_SUBCOMMAND_REPORT_STATE;
    buffer[3] = (uint8_t)(screen_id >> 8);
    buffer[4] = (uint8_t)(screen_id & 0xFFU);
    buffer[5] = (uint8_t)(control_id >> 8);
    buffer[6] = (uint8_t)(control_id & 0xFFU);
    buffer[7] = DC_BUTTON_CONTROL_TYPE;
    buffer[8] = DC_BUTTON_SUBTYPE_SWITCH;
    buffer[9] = (uint8_t)status;
    buffer[10] = DC_BUTTON_FRAME_END_0;
    buffer[11] = DC_BUTTON_FRAME_END_1;
    buffer[12] = DC_BUTTON_FRAME_END_2;
    buffer[13] = DC_BUTTON_FRAME_END_3;

    return DC_BUTTON_FRAME_SIZE;
}
