#ifndef DELAY_H_
#define DELAY_H_

#define RX (0x01 << 1)
#define TX (0x01 << 2)
#define DEB (0x01 << 4)

void delay(unsigned int time);

void wdt_as_timer(unsigned int del);

void ports_init(void);

#endif