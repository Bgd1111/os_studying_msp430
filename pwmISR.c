#include <msp430.h>

void main(void) {
	WDTCTL = WDTHOLD | WDTPW;

	BCSCTL1 &= ~0x0F;

	P1DIR |= BIT5;
	P1OUT |= BIT5;

	TA0CCR0 = 300;
	TA0CCR1 = 0;
	TA0CCTL1 = CCIE;
	TA0CCTL0 = CCIE;

	TA0CTL = TASSEL_2 | ID_1 | MC_1 | TACLR;
	__bis_SR_register(GIE);
	for (;;) {
		//__bis_SR_register(LPM0_bits);
	}
}

void __attribute__((interrupt(TIMER0_A0_VECTOR))) isr1(void) {
	P1OUT |= BIT5;

	if (TA0CCR1 < TA0CCR0 - 2) { 
		TA0CCR1 += 2;
	}
}


void __attribute__((interrupt(TIMER0_A1_VECTOR))) isr2(void) {
	unsigned i = TAIV;

	P1OUT &= ~BIT5;
}