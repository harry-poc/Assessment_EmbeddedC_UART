#ifndef UART_FRAME_H
#define UART_FRAME_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FRAME_SYNC ((uint8_t)0xA5)
#define FRAME_MAX_PAYLOAD 32u

typedef struct {
    uint8_t length;
    uint8_t payload[FRAME_MAX_PAYLOAD];
} frame_t;

typedef struct {
    uint8_t state;      /* 0: sync, 1: length, 2: payload, 3: checksum */
    uint8_t length;
    uint8_t received;
    uint8_t checksum;
    uint8_t buffer[FRAME_MAX_PAYLOAD];
} frame_parser_t;

void frame_parser_init(frame_parser_t *parser);
bool frame_parser_push(frame_parser_t *parser, uint8_t byte, frame_t *out);
/* On success, returns bytes written; on bad input or insufficient output buffer, returns 0. */
size_t frame_encode(const uint8_t *payload, uint8_t length, uint8_t *out, size_t out_capacity);
#endif
