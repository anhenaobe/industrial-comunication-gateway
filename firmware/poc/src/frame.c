#include "frame.h"

#include <string.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(poc_frame, LOG_LEVEL_INF);

uint16_t poc_crc16_ccitt_false(const uint8_t *data, size_t length)
{
	uint16_t crc = 0xFFFFU;

	for (size_t i = 0; i < length; ++i) {
		crc ^= (uint16_t)data[i] << 8;
		for (unsigned int bit = 0; bit < 8U; ++bit) {
			crc = (crc & 0x8000U) != 0U ?
				(uint16_t)((crc << 1) ^ 0x1021U) : (uint16_t)(crc << 1);
		}
	}
	return crc;
}

static void discard_prefix(struct poc_frame_parser *parser, size_t amount)
{
	if (amount >= parser->count) {
		parser->count = 0U;
		return;
	}
	parser->count -= amount;
	memmove(parser->candidate, parser->candidate + amount, parser->count);
}

static void seek_sof(struct poc_frame_parser *parser)
{
	while (parser->count > 0U) {
		if (parser->candidate[0] != POC_FRAME_SOF_0) {
			discard_prefix(parser, 1U);
			continue;
		}
		if (parser->count == 1U || parser->candidate[1] == POC_FRAME_SOF_1) {
			return;
		}
		discard_prefix(parser, 1U);
	}
}

void poc_frame_parser_init(struct poc_frame_parser *parser)
{
	memset(parser, 0, sizeof(*parser));
}

static enum poc_sequence_state track_sequence(struct poc_frame_parser *parser,
					       uint32_t sequence)
{
	enum poc_sequence_state state;

	if (!parser->sequence_valid) {
		parser->sequence_valid = true;
		state = POC_SEQUENCE_FIRST;
	} else if (sequence == parser->last_sequence) {
		parser->stats.duplicates++;
		return POC_SEQUENCE_DUPLICATE;
	} else if (sequence == parser->last_sequence + 1U) {
		state = POC_SEQUENCE_IN_ORDER;
	} else {
		parser->stats.discontinuities++;
		state = POC_SEQUENCE_DISCONTINUITY;
	}
	parser->last_sequence = sequence;
	return state;
}

bool poc_frame_parser_next(struct poc_frame_parser *parser, struct poc_frame *frame,
			   enum poc_sequence_state *sequence_state)
{
	size_t expected;
	uint16_t payload_length;
	uint16_t received_crc;
	uint16_t calculated_crc;

	for (;;) {
		seek_sof(parser);
		if (parser->count < 2U + POC_FRAME_HEADER_SIZE) {
			return false;
		}
		if (parser->candidate[2] != POC_FRAME_VERSION) {
			parser->stats.malformed++;
			discard_prefix(parser, 1U);
			continue;
		}
		payload_length = ((uint16_t)parser->candidate[7] << 8) | parser->candidate[8];
		if (payload_length > POC_FRAME_MAX_PAYLOAD) {
			parser->stats.malformed++;
			discard_prefix(parser, 1U);
			continue;
		}
		expected = 2U + POC_FRAME_HEADER_SIZE + payload_length + 2U;
		if (parser->count < expected) {
			return false;
		}
		received_crc = ((uint16_t)parser->candidate[expected - 2U] << 8) |
			       parser->candidate[expected - 1U];
		calculated_crc = poc_crc16_ccitt_false(parser->candidate + 2U,
						      POC_FRAME_HEADER_SIZE + payload_length);
		if (received_crc == calculated_crc) {
			break;
		}
		parser->stats.crc_rejected++;
		LOG_WRN("Frame rejected: CRC expected=%04x received=%04x",
			calculated_crc, received_crc);
		discard_prefix(parser, 1U);
	}
	frame->version = parser->candidate[2];
	frame->sequence = ((uint32_t)parser->candidate[3] << 24) |
			  ((uint32_t)parser->candidate[4] << 16) |
			  ((uint32_t)parser->candidate[5] << 8) |
			  parser->candidate[6];
	frame->length = payload_length;
	if (payload_length > 0U) {
		memcpy(frame->payload, parser->candidate + 9U, payload_length);
	}
	discard_prefix(parser, expected);
	seek_sof(parser);
	parser->stats.accepted++;
	*sequence_state = track_sequence(parser, frame->sequence);
	LOG_INF("Frame accepted seq=%u length=%u sequence_state=%d",
		frame->sequence, frame->length, *sequence_state);
	return true;
}

bool poc_frame_parser_feed(struct poc_frame_parser *parser, uint8_t byte,
			   int64_t now_ms, struct poc_frame *frame,
			   enum poc_sequence_state *sequence_state)
{
	if (parser->count == sizeof(parser->candidate)) {
		parser->stats.malformed++;
		discard_prefix(parser, 1U);
		seek_sof(parser);
	}
	parser->candidate[parser->count++] = byte;
	parser->last_byte_ms = now_ms;
	return poc_frame_parser_next(parser, frame, sequence_state);
}

void poc_frame_parser_tick(struct poc_frame_parser *parser, int64_t now_ms)
{
	if (parser->count > 0U && now_ms - parser->last_byte_ms >= CONFIG_POC_FRAME_TIMEOUT_MS) {
		parser->stats.timed_out++;
		LOG_WRN("Incomplete frame timed out (%u buffered bytes)", (unsigned int)parser->count);
		parser->count = 0U;
	}
}

void poc_frame_parser_abort(struct poc_frame_parser *parser)
{
	if (parser->count > 0U) {
		parser->stats.uart_aborts++;
		parser->count = 0U;
	}
}

static bool feed_vector(struct poc_frame_parser *parser, const uint8_t *data,
			 size_t length, struct poc_frame *frame)
{
	enum poc_sequence_state sequence_state;
	bool accepted = false;

	for (size_t i = 0U; i < length; ++i) {
		bool ready = poc_frame_parser_feed(parser, data[i], (int64_t)i, frame,
						   &sequence_state);

		while (ready) {
			if (accepted) {
				return false;
			}
			accepted = true;
			ready = poc_frame_parser_next(parser, frame, &sequence_state);
		}
	}
	return accepted;
}

bool poc_frame_self_test(void)
{
	static const uint8_t valid[] = {
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x07,
		0x54, 0x45, 0x53, 0x54, 0x31, 0x32, 0x33, 0xD8, 0xD1,
	};
	static const uint8_t bad_crc[] = {
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x03,
		0x62, 0x61, 0x64, 0xB1, 0x33,
	};
	static const uint8_t nested[] = {
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B,
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x27,
		0xCF, 0x00, 0x00,
	};
	static const uint8_t nested_two[] = {
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x16,
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x27, 0xCF,
		0xA5, 0x5A, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x10, 0xFF,
		0x00, 0x00,
	};
	struct poc_frame_parser parser;
	struct poc_frame frame;
	enum poc_sequence_state sequence_state;
	uint32_t recovered_sequences[2];
	size_t recovered_count = 0U;

	if (poc_crc16_ccitt_false((const uint8_t *)"123456789", 9U) != 0x29B1U) {
		return false;
	}
	poc_frame_parser_init(&parser);
	if (!feed_vector(&parser, valid, sizeof(valid), &frame) || frame.sequence != 7U ||
	    frame.length != 7U || memcmp(frame.payload, "TEST123", 7U) != 0) {
		return false;
	}
	poc_frame_parser_init(&parser);
	if (feed_vector(&parser, bad_crc, sizeof(bad_crc), &frame) ||
	    parser.stats.crc_rejected != 1U) {
		return false;
	}
	poc_frame_parser_init(&parser);
	if (!feed_vector(&parser, nested, sizeof(nested), &frame) || frame.sequence != 2U ||
	    frame.length != 0U || parser.stats.crc_rejected != 1U) {
		return false;
	}
	poc_frame_parser_init(&parser);
	for (size_t i = 0U; i < sizeof(nested_two); ++i) {
		bool ready = poc_frame_parser_feed(&parser, nested_two[i], (int64_t)i, &frame,
						   &sequence_state);

		while (ready) {
			if (recovered_count >= 2U) {
				return false;
			}
			recovered_sequences[recovered_count++] = frame.sequence;
			ready = poc_frame_parser_next(&parser, &frame, &sequence_state);
		}
	}
	if (recovered_count != 2U || recovered_sequences[0] != 2U ||
	    recovered_sequences[1] != 3U || parser.stats.crc_rejected != 1U) {
		return false;
	}
	return true;
}
