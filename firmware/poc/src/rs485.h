#ifndef POC_RS485_H
#define POC_RS485_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int poc_rs485_init(void);
size_t poc_rs485_read(uint8_t *destination, size_t capacity);
bool poc_rs485_take_error(void);
void poc_rs485_diagnostic_record(const uint8_t *data, size_t length, int64_t now_ms);
void poc_rs485_diagnostic_tick(int64_t now_ms);

#endif
