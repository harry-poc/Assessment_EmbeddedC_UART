#include "frame.h"
#include <stdio.h>
#include <string.h>
static int failures = 0;
#define CHECK(expr) do { if (!(expr)) {     fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); ++failures; } } while (0)

static int feed(frame_parser_t *parser, const uint8_t *data, size_t size, frame_t *out) {
    int count = 0;
    for (size_t i = 0; i < size; ++i) {
        if (frame_parser_push(parser, data[i], out)) ++count;
    }
    return count;
}

static void test_encode(void) {
    const uint8_t payload[] = {0x10, 0x20};
    uint8_t output[5] = {0};
    CHECK(frame_encode(payload, 2, output, sizeof(output)) == 5);
    CHECK(output[0] == FRAME_SYNC && output[1] == 2);
    CHECK(output[2] == 0x10 && output[3] == 0x20);
    CHECK(output[4] == (uint8_t)(2 ^ 0x10 ^ 0x20));
    CHECK(frame_encode(payload, 2, output, 4) == 0);
    CHECK(frame_encode(payload, 0, output, sizeof(output)) == 0);
}

static void test_partial_and_noise(void) {
    frame_parser_t parser;
    frame_t frame = {0};
    frame_parser_init(&parser);
    const uint8_t first[] = {0x00, 0xFF, FRAME_SYNC, 2, 0x10};
    const uint8_t second[] = {0x20, (uint8_t)(2 ^ 0x10 ^ 0x20)};
    CHECK(feed(&parser, first, sizeof(first), &frame) == 0);
    CHECK(feed(&parser, second, sizeof(second), &frame) == 1);
    CHECK(frame.length == 2 && frame.payload[0] == 0x10 && frame.payload[1] == 0x20);
}

static void test_recovery(void) {
    frame_parser_t parser;
    frame_t frame = {0};
    frame_parser_init(&parser);
    const uint8_t malformed[] = {FRAME_SYNC, 0, FRAME_SYNC, 33, FRAME_SYNC, 1, 0x09, 0x00};
    CHECK(feed(&parser, malformed, sizeof(malformed), &frame) == 0);
    const uint8_t valid[] = {FRAME_SYNC, 1, 0x09, (uint8_t)(1 ^ 0x09)};
    CHECK(feed(&parser, valid, sizeof(valid), &frame) == 1);
    CHECK(frame.length == 1 && frame.payload[0] == 0x09);
}

static void test_two_frames(void) {
    frame_parser_t parser;
    frame_t frame = {0};
    frame_parser_init(&parser);
    const uint8_t stream[] = {FRAME_SYNC, 1, 0x42, (uint8_t)(1 ^ 0x42),
                              FRAME_SYNC, 1, 0x43, (uint8_t)(1 ^ 0x43)};
    CHECK(feed(&parser, stream, sizeof(stream), &frame) == 2);
    CHECK(frame.length == 1 && frame.payload[0] == 0x43);
}

static void test_max_boundary(void) {
    frame_parser_t parser;
    frame_t frame = {0};
    uint8_t payload[FRAME_MAX_PAYLOAD], encoded[FRAME_MAX_PAYLOAD + 3];
    memset(payload, 0xCC, sizeof(payload));
    frame_parser_init(&parser);
    CHECK(frame_encode(payload, FRAME_MAX_PAYLOAD, encoded, sizeof(encoded)) == sizeof(encoded));
    CHECK(feed(&parser, encoded, sizeof(encoded), &frame) == 1);
    CHECK(frame.length == FRAME_MAX_PAYLOAD);
    CHECK(memcmp(frame.payload, payload, sizeof(payload)) == 0);
}

int main(void) {
    test_encode();
    test_partial_and_noise();
    test_recovery();
    test_two_frames();
    test_max_boundary();
    if (failures != 0) { fprintf(stderr, "%d checks failed\n", failures); return 1; }
    puts("All UART frame tests passed");
    return 0;
}
