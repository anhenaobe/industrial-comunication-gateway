#ifndef POC_FRAME_H
#define POC_FRAME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define POC_FRAME_SOF_0 0xA5U
#define POC_FRAME_SOF_1 0x5AU
#define POC_FRAME_VERSION 1U
#define POC_FRAME_MAX_PAYLOAD 256U
#define POC_FRAME_HEADER_SIZE 7U
#define POC_FRAME_MAX_WIRE_SIZE (2U + POC_FRAME_HEADER_SIZE + POC_FRAME_MAX_PAYLOAD + 2U)

struct poc_frame {
	uint8_t version;
	uint32_t sequence;
	uint16_t length;
	uint8_t payload[POC_FRAME_MAX_PAYLOAD];
};

enum poc_sequence_state {
	POC_SEQUENCE_FIRST = 0,
	POC_SEQUENCE_IN_ORDER,
	POC_SEQUENCE_DUPLICATE,
	POC_SEQUENCE_DISCONTINUITY,
};

struct poc_frame_stats {
	uint32_t accepted;
	uint32_t crc_rejected;
	uint32_t malformed;
	uint32_t timed_out;
	uint32_t uart_aborts;
	uint32_t duplicates;
	uint32_t discontinuities;
};

struct poc_frame_parser {
	uint8_t candidate[POC_FRAME_MAX_WIRE_SIZE];
	size_t count;
	int64_t last_byte_ms;
	bool sequence_valid;
	uint32_t last_sequence;
	struct poc_frame_stats stats;
};

uint16_t poc_crc16_ccitt_false(const uint8_t *data, size_t length);
void poc_frame_parser_init(struct poc_frame_parser *parser);
bool poc_frame_parser_feed(struct poc_frame_parser *parser, uint8_t byte,
			   int64_t now_ms, struct poc_frame *frame,
			   enum poc_sequence_state *sequence_state);
bool poc_frame_parser_next(struct poc_frame_parser *parser, struct poc_frame *frame,
			   enum poc_sequence_state *sequence_state);
void poc_frame_parser_tick(struct poc_frame_parser *parser, int64_t now_ms);
void poc_frame_parser_abort(struct poc_frame_parser *parser);
bool poc_frame_self_test(void);

#endif
