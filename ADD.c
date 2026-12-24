#include <msp430.h>
#include "ADD.h"

void delay(unsigned int time) {

    volatile unsigned int i;

    for (i = 0; i < time; i++) {
        
    }
}

void ports_init(void) {

    P1DIR |= DEB;
    P1SEL |= (RX | TX);
    P1SEL2 |= (RX | TX);

}

void wdt_as_timer(unsigned int del) {

    WDTCTL = WDTPW | WDTTMSEL | WDTCNTCL;

    switch (del) {
        case 0:
            WDTCTL |= (WDTIS0 | WDTPW);
            break;
        case 1:
            WDTCTL |= (WDTIS1 | WDTPW);
            break;
    }
    
    IE1 |= WDTIE;

}