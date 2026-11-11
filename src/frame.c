#include "frame.h"
#include <string.h>

void frame_parser_init(frame_parser_t *parser) {
    if (parser != NULL) {
        memset(parser, 0, sizeof(*parser));
    }
}

size_t frame_encode(const uint8_t *payload, uint8_t length, uint8_t *out, size_t out_capacity) {
    if (payload == NULL || out == NULL || length == 0 || length > FRAME_MAX_PAYLOAD ||
        out_capacity < (size_t)length + 3u) {
        return 0;
    }
    out[0] = FRAME_SYNC;
    out[1] = length;
    uint8_t checksum = length;
    for (uint8_t i = 0; i < length; ++i) {
        out[(size_t)i + 2u] = payload[i];
        checksum ^= payload[i];
    }
    out[(size_t)length + 2u] = checksum;
    return (size_t)length + 3u;
}

bool frame_parser_push(frame_parser_t *parser, uint8_t byte, frame_t *out) {
    /* TODO: implement the bounded, incremental parser per README.md. */
    (void)parser;
    (void)byte;
    (void)out;
    return false;
}
