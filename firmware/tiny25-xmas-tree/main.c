#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>

#define byte uint8_t

const byte ledMask[] PROGMEM = {
	0x11, 0x11,
	0x12, 0x12,
	0x18, 0x18,

	0x09, 0x09,
	0x0a, 0x0a,

	0x03, 0x03,


	0x11,
	0x12,
	0x18,

	0x09,
	0x0a,

	0x03,

	0x11,
	0x12,
	0x18,
	
	0x09,
	0x0a,
	
	0x03

};

const char ledPlus[] PROGMEM = {
	0x01, 0x10,
	0x02, 0x10,
	0x08, 0x10,

	0x01, 0x08,
	0x02, 0x08,

	0x01, 0x02,
	0x01,
	0x02,
	0x08,

	0x01,
	0x02,

	0x01,
	0x10,
	0x10,
	0x10,
	
	0x08,
	0x08,
	
	0x02

};

volatile byte blink=1;

volatile static byte currentLed=0;

unsigned int random;
byte delayTimer;
inline void init()
{
	// Input/Output Ports initialization
	// Port B initialization
	// Func5=In Func4=Out Func3=Out Func2=In Func1=Out Func0=Out
	// State5=T State4=0 State3=0 State2=P State1=0 State0=0
	PORTB=0x04;
	DDRB=0x1B;

	// Timer/Counter 0 initialization
	// Clock source: System Clock
	// Clock value: 16,000 kHz
	// Mode: Fast PWM top=OCR0A
	// OC0A output: Disconnected
	// OC0B output: Disconnected
	/*
	TCCR0A=0x03;
	TCCR0B=0x0A;
	TCNT0=0x00;
	*/
	OCR0A=0x40;
	OCR0B=0x10;

	// Timer/Counter 1 initialization
	// Clock source: System Clock
	// Clock value: 0,031 kHz
	// Mode: PWMA top=OCR1C
	// OC1A output: Disconnected
	// OC1B output: Disconnected
	// Timer1 Overflow Interrupt: On
	// Compare A Match Interrupt: Off
	// Compare B Match Interrupt: Off
	/*
	PLLCSR=0x00;

	TCCR1=0x4D;
	GTCCR=0x00;
	TCNT1=0x00;
	OCR1A=0x00;
	OCR1B=0x00;
	OCR1C=0x99;
	*/
	// External Interrupt(s) initialization
	// INT0: Off
	// Interrupt on any change on pins PCINT0-5: Off
	GIMSK=0x00;
	MCUCR=0x00;

	// Timer(s)/Counter(s) Interrupt(s) initialization
	//TIMSK=0x0E;

	// Universal Serial Interface initialization
	// Mode: Disabled
	// Clock source: Register & Counter=no clk.
	// USI Counter Overflow Interrupt: Off
	USICR=0x00;

	// Analog Comparator initialization
	// Analog Comparator: Off
	ACSR=0x80;
	ADCSRB=0x00;



	// Watchdog Timer initialization
	// Watchdog Timer Prescaler: OSC/128k
	// Watchdog Timer interrupt: On
	asm("wdr");
	WDTCR=0x1E - 2;
	WDTCR=0x4E - 2;


}


// Watchdog timeout interrupt service routine
ISR(WDT_vect)
{
	WDTCR|=0x40;

	if (delayTimer)
	{
		random+=delayTimer;
		delayTimer--;
	}
	else
	{
		currentLed ++;
		if (currentLed>23) currentLed =0;
		blink=1;
		OCR0B=0x30;
		random=random*currentLed;
		delayTimer=1+((random/11)&0x7);

	}

}

ISR(TIM0_COMPB_vect)  // run with global interrupt enable
{
	PORTB = 0;
	DDRB = 0;

}

ISR(TIM0_OVF_vect)  // run with global interrupt enable
{
	OCR0B--;
	if (!OCR0B)
	blink=0;
	unsigned char led;
	led = pgm_read_byte(&ledMask[currentLed]);
	DDRB = led;
	led = pgm_read_byte(&ledPlus[currentLed]);
	PORTB = led;
	
}

ISR(TIM1_OVF_vect)  // run with global interrupt enable
{
	asm("nop");
}

void main (void)
{
	init();
	sei();
	while (1)
	{


		if (blink)
		{
			TCCR0A=0x03;
			TCCR0B=0x0A;
			TCNT0=0x00;
			TIMSK=0x0E;

			while (blink)
			{
				
				set_sleep_mode(SLEEP_MODE_IDLE);
				sleep_enable();
				sleep_cpu();
				sleep_disable();
				sei();
			}
			asm("cli");
			TIMSK=0x00;
			TCCR0A=0x00;
			TCCR0B=0x00;
			TCNT0=0x00;
			PORTB=0;
			DDRB=0;
			sei();
			set_sleep_mode(SLEEP_MODE_PWR_DOWN);
			sleep_enable();
			sleep_cpu();
			sleep_disable();
			sei();
		}
	}

}

