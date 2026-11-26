#include "diagnostics.h"
#include "frame.h"
#include "network.h"
#include "rs485.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(poc_main, LOG_LEVEL_INF);

#define POC_RX_BATCH_LIMIT 8U

int main(void)
{
	int64_t next_alive = 0;
	bool network_ready;
	struct poc_frame_parser parser;
	uint8_t rx_bytes[64];

	diagnostics_init();
	if (poc_frame_self_test()) {
		LOG_INF("Frame/CRC target self-test PASS");
	} else {
		LOG_ERR("Frame/CRC target self-test FAIL");
	}
	poc_frame_parser_init(&parser);
	if (poc_rs485_init() != 0) {
		LOG_ERR("RS-485 UART setup failed; network heartbeat remains active");
	}
	network_ready = poc_network_init() == 0;
	if (!network_ready) {
		LOG_ERR("Network setup failed; M0 heartbeat remains active");
	}
	for (;;) {
		int64_t now = k_uptime_get();

		if (poc_rs485_take_error()) {
			poc_frame_parser_abort(&parser);
		}
		for (unsigned int batch = 0U; batch < POC_RX_BATCH_LIMIT; ++batch) {
			size_t received = poc_rs485_read(rx_bytes, sizeof(rx_bytes));

			if (received == 0U) {
				break;
			}
			if (poc_rs485_take_error()) {
				poc_frame_parser_abort(&parser);
				break;
			}
			poc_rs485_diagnostic_record(rx_bytes, received, now);
			for (size_t i = 0U; i < received; ++i) {
				struct poc_frame frame;
				enum poc_sequence_state sequence_state;

				bool ready = poc_frame_parser_feed(&parser, rx_bytes[i], now, &frame,
							   &sequence_state);

				while (ready) {
					poc_network_forward(&frame, sequence_state);
					ready = poc_frame_parser_next(&parser, &frame, &sequence_state);
				}
			}
		}
		poc_rs485_diagnostic_tick(now);
		poc_frame_parser_tick(&parser, now);

		if (now >= next_alive) {
			diagnostics_tick();
			next_alive = now + 1000;
		}
		if (network_ready) {
			poc_network_tick();
		}
		k_sleep(K_MSEC(10));
	}
	return 0;
}
