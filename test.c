#include <msp430.h>

#define TASK1_BIT (0x01 << 5)
#define TASK2_LED (0x01 << 2)
#define TASK2_BUTTON (0x01 << 4)

#define TASK_CLASS0 0
#define TASK_CLASS1 1
#define TASK_CLASS2 2

#define CLASS2_DELAY 5000
#define CLASS1_DELAY 10000
#define CLASS0_DELAY 40000

#define True 1
#define False 0

unsigned int task1_class;
unsigned int task2_class;

volatile unsigned int CH2;

void save_context(void) {

}

void atomic_task1(unsigned int BIT) {

    //P1OUT |= BIT;
    P1DIR |= BIT;

    P1OUT ^= BIT;

}

void atomic_task2(unsigned int BIT, unsigned int B) {

    P1DIR |= B;
    P1OUT &= ~BIT;
    P1DIR &= ~BIT;
    P1REN |= BIT;
    P1OUT |= BIT;

    if (!(P1IN & BIT)) {
        P1OUT |= B;
    }
    else {
        P1OUT &= ~B;
    }

}

void delay(unsigned int T) {
    
    volatile unsigned int i;

    for (i = 0; i < T; i++) {

    }
}

void set_vlo_to_aclk(void) {

    BCSCTL3 |= LFXT1S_2;

}

void stab(void) {

    IFG1 &= ~OFIFG;

    volatile unsigned int i;

    do {
        IFG1 &= ~OFIFG;
        delay(10);
    } while (IFG1 & OFIFG);

}

void DCO1MHZ_init(void) {

    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL = CALDCO_1MHZ;

}

void timer_init(void) {

    TA0CCR0 = 20000;
    TA0CCTL0 = CCIE;

    TA0CTL = TACLR | TASSEL_2 | ID_0 | MC_2;
}

void main(void) {

    WDTCTL = WDTPW | WDTHOLD;

    task1_class = TASK_CLASS2;
    task2_class = TASK_CLASS1;

    set_vlo_to_aclk();
    DCO1MHZ_init();
    stab();

    timer_init();

    __bis_SR_register(GIE);

    while(1) {

        __bis_SR_register(LPM0_bits);

        switch (CH2) {
            case False:
                atomic_task2(TASK2_BUTTON, TASK2_LED);
                break;
            case True:
                atomic_task1(TASK1_BIT);
                break;
        }
    }
}

void __attribute__((interrupt(TIMER0_A0_VECTOR))) isr1(void) {
    
    if (CH2) {
        switch (task2_class) {
            case TASK_CLASS1:
                TA0CCR0 = TAR + CLASS1_DELAY;
                break;
            case TASK_CLASS2:
                TA0CCR0 = TAR + CLASS2_DELAY;
                break;
            case TASK_CLASS0:
                TA0CCR0 = TAR + CLASS0_DELAY;
                break;
        }

        CH2 = False;
    }
    else {
        switch (task1_class) {
            case TASK_CLASS1:
                TA0CCR0 = TAR + CLASS1_DELAY;
                break;
            case TASK_CLASS2:
                TA0CCR0 = TAR + CLASS2_DELAY;
                break;
            case TASK_CLASS0:
                TA0CCR0 = TAR + CLASS0_DELAY;
                break;
        }

        CH2 = True;
    }

    __bic_SR_register_on_exit(LPM0_bits);
}