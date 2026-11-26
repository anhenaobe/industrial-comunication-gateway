#include "rs485.h"

#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/irq.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/ring_buffer.h>

LOG_MODULE_REGISTER(poc_rs485, LOG_LEVEL_INF);

#define RS485_NODE DT_NODELABEL(usart6)
#define RS485_RING_SIZE 512U
#define RS485_DIAGNOSTIC_SIZE 64U
#define RS485_DIAGNOSTIC_IDLE_MS 20

static const struct device *const rs485_uart = DEVICE_DT_GET(RS485_NODE);
RING_BUF_DECLARE(rs485_ring, RS485_RING_SIZE);
static atomic_t dropped_bytes;
static atomic_t uart_error_pending;
static atomic_t uart_error_flags;
static bool rs485_ready;
static uint8_t diagnostic_bytes[RS485_DIAGNOSTIC_SIZE];
static size_t diagnostic_count;
static uint32_t diagnostic_total;
static int64_t diagnostic_last_byte_ms;

static void rs485_isr(const struct device *device, void *user_data)
{
	uint8_t bytes[32];
	int errors;

	ARG_UNUSED(user_data);
	if (!uart_irq_update(device)) {
		return;
	}
	errors = uart_err_check(device);
	if (errors > 0) {
		atomic_or(&uart_error_flags, errors);
		atomic_set(&uart_error_pending, 1);
	}
	if (!uart_irq_rx_ready(device)) {
		return;
	}
	while (uart_irq_rx_ready(device)) {
		int received = uart_fifo_read(device, bytes, sizeof(bytes));

		if (received <= 0) {
			break;
		}
		uint32_t stored = ring_buf_put(&rs485_ring, bytes, (uint32_t)received);

		if (stored != (uint32_t)received) {
			atomic_add(&dropped_bytes, (atomic_val_t)((uint32_t)received - stored));
			atomic_set(&uart_error_pending, 1);
		}
	}
}

int poc_rs485_init(void)
{
	struct uart_config config = {
		.baudrate = 115200,
		.parity = UART_CFG_PARITY_NONE,
		.stop_bits = UART_CFG_STOP_BITS_1,
		.data_bits = UART_CFG_DATA_BITS_8,
		.flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
	};
	int result;

	if (!device_is_ready(rs485_uart)) {
		LOG_ERR("USART6 device is not ready");
		return -ENODEV;
	}
	result = uart_configure(rs485_uart, &config);
	if (result != 0) {
		LOG_ERR("USART6 configure failed: %d", result);
		return result;
	}
	result = uart_irq_callback_user_data_set(rs485_uart, rs485_isr, NULL);
	if (result != 0) {
		LOG_ERR("USART6 IRQ callback failed: %d", result);
		return result;
	}
	uart_irq_rx_enable(rs485_uart);
	rs485_ready = true;
	LOG_INF("RS-485 RX ready: USART6 PG9, 115200 8N1, RX-only");
	return 0;
}

size_t poc_rs485_read(uint8_t *destination, size_t capacity)
{
	if (!rs485_ready || atomic_get(&uart_error_pending) != 0) {
		return 0U;
	}
	return ring_buf_get(&rs485_ring, destination, (uint32_t)capacity);
}

bool poc_rs485_take_error(void)
{
	atomic_val_t dropped = atomic_set(&dropped_bytes, 0);
	bool pending = atomic_set(&uart_error_pending, 0) != 0;
	atomic_val_t flags = atomic_set(&uart_error_flags, 0);

	if (dropped > 0) {
		LOG_WRN("USART6 RX overflow: dropped %ld bytes", (long)dropped);
	}
	if (flags > 0) {
		LOG_WRN("USART6 error flags=0x%lx", (long)flags);
	}
	if (pending) {
		unsigned int key = irq_lock();

		ring_buf_reset(&rs485_ring);
		irq_unlock(key);
	}
	return pending;
}

void poc_rs485_diagnostic_record(const uint8_t *data, size_t length, int64_t now_ms)
{
	diagnostic_total += (uint32_t)length;
	diagnostic_last_byte_ms = now_ms;
	for (size_t i = 0; i < length && diagnostic_count < sizeof(diagnostic_bytes); ++i) {
		diagnostic_bytes[diagnostic_count++] = data[i];
	}
}

void poc_rs485_diagnostic_tick(int64_t now_ms)
{
	if (diagnostic_count == 0U || now_ms - diagnostic_last_byte_ms < RS485_DIAGNOSTIC_IDLE_MS) {
		return;
	}
	char text[RS485_DIAGNOSTIC_SIZE * 3U + 1U];
	size_t used = 0U;

	for (size_t i = 0; i < diagnostic_count && used + 3U < sizeof(text); ++i) {
		int written = snprintk(text + used, sizeof(text) - used, "%02X%s",
				       diagnostic_bytes[i], i + 1U == diagnostic_count ? "" : " ");

		if (written < 0) {
			break;
		}
		used += (size_t)written;
	}
	LOG_INF("RS-485 RX burst bytes=%u total=%u hex=%s",
		(unsigned int)diagnostic_count, diagnostic_total, text);
	diagnostic_count = 0U;
}
