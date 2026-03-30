#ifndef SX1278_H
#define SX1278_H

#include <stdint.h>

void lora_init();
void lora_send(uint8_t *data, uint8_t len);
int lora_receive(uint8_t *buf);
void lora_set_rx_mode();

#endif