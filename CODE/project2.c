#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
unsigned char mode = 0; //0 up 1 down
unsigned char hours=0,minutes=0,seconds=0;
unsigned char pause = 0;
unsigned char buzzer_active = 0;

void timeupdate(void)
{
	if(mode==0)
	{
		seconds++;
		if(seconds==60)
			{minutes++;
			seconds=0;
			}
		if(minutes==60)
			{hours++;
			minutes=0;
			}
		if(hours==24)

		{
			hours=0;
		}
	}
	else
	{
		if(hours==0 && minutes==0 &&seconds==0)
		{
			buzzer_active = 1;
		}
		else
		{
			if (seconds == 0) {
				seconds = 59;
				if (minutes == 0) {
					minutes = 59;
					if (hours > 0) hours--;
				} else minutes--;
			} else {
				seconds--;
			}
		}
	}
}

ISR(TIMER1_COMPA_vect)
{
	if(!pause)
		timeupdate();
}

ISR(INT0_vect)
{
	hours=0,minutes=0,seconds=0;
	buzzer_active = 0;
	PORTD &= ~(1<<PD0); // buzzer off
}
ISR(INT1_vect)
{
	pause=1;
}

ISR(INT2_vect)
{
	pause=0;
}
void external_interrupts_initial(void)
{
	MCUCR |= (1<<ISC11) |(1<<ISC10) ;//RISING EDGE OF PAUSE
	MCUCR |= (1<<ISC01); //FALLING EDGE OF RESET
	MCUCSR &= ~(1<<ISC2); //FALLING EDFE OF RESUME
	GICR |= (1<<INT1) |(1<<INT2) |(1<<INT0) ;//enable the 3 interrupts

}
void timer1_initialize(void)
{
	TCCR1A=0;
	TCCR1B |= (1<<CS12) | (1<<WGM12); // prescaler = 256, CTC mode
    OCR1A = 62499;
	TIMSK |= (1<<OCIE1A);
}
void display(void)
{
	unsigned char time[6];
	time[0]=hours/10;
	time[1]=hours%10;
	time[2]=minutes/10;
	time[3]=minutes%10;
	time[4]=seconds/10;
	time[5]=seconds%10;
	for(int i=0 ;i<6;i++)
	{
		PORTA =(1<<i);
		PORTC =time[i];
		_delay_ms(2);
		PORTA =0x00;
	}
}


int main()
{
	//pins (input|output)
	DDRC |= 0x0F ; //decoder
	DDRD &= ~(1<<2) ; //reset pull up
	DDRD &= ~(1<<3) ; //pause pull down
	DDRB &= ~(1<<2) ; //resume pull up
	DDRB &= ~(1<<7) ; //toggle modes
	DDRB &= ~(1<<1) ; //hours increment
	DDRB &= ~(1<<0) ; //hours decrement
	DDRB &= ~(1<<4) ; //minutes increment
	DDRB &= ~(1<<3) ; //minutes decrement
	DDRB &= ~(1<<6) ; //seconds increment
	DDRB &= ~(1<<5) ; //seconds decrement
	DDRD |=(1<<0)  ;//buzzer
	DDRD |=(1<<4)  ;//count up led (red)
	DDRD |=(1<<5)  ;//count down led (yellow)
	DDRA |= 0x3F  ;//digit enable pins
	PORTD |= (1<<PD2);   // enable pull-up for reset
	PORTB |= (1<<PB2);   // enable pull-up for resume
	PORTB |= (1<<PB7);   // enable pull-up for toggle
	PORTB |= (1<<PB0) | (1<<PB1) | (1<<PB3) | (1<<PB4) | (1<<PB5) | (1<<PB6); // enable pull-ups for adjust buttons
	/////////////////
	SREG|=(1<<7);
	timer1_initialize();
	external_interrupts_initial();

for(;;)
{
if(!(PINB&(1<<0)))
{
	_delay_ms(30);
	if(!(PINB&(1<<0)))
	{
		if(hours>0) hours--;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<0))) display();
}

if(!(PINB&(1<<1)))
{
	_delay_ms(30);
	if(!(PINB&(1<<1)))
	{
		hours++;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<1))) display();
}

if(!(PINB&(1<<4)))
{
	_delay_ms(30);
	if(!(PINB&(1<<4)))
	{
		minutes++;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<4))) display();
}

if(!(PINB&(1<<6)))
{
	_delay_ms(30);
	if(!(PINB&(1<<6)))
	{
		seconds++;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<6))) display();
}

if(!(PINB&(1<<3)))
{
	_delay_ms(30);
	if(!(PINB&(1<<3)))
	{
		if(minutes>0) minutes--;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<3))) display();
}

if(!(PINB&(1<<5)))
{
	_delay_ms(30);
	if(!(PINB&(1<<5)))
	{
		if(seconds>0) seconds--;
		buzzer_active = 0;
	}
	while(!(PINB&(1<<5))) display();
}

if (!(PINB & (1<<7)))
{
	_delay_ms(30);
	if(!(PINB & (1<<7)))
	{
		mode = !mode;
		buzzer_active = 0;
	}
	while(!(PINB & (1<<7))) display();
}

display();

if(mode==0)
{
	 PORTD |= (1<<PD4);
	 PORTD &= ~(1<<PD5);
}
else
{
	 PORTD |= (1<<PD5);
	 PORTD &= ~(1<<PD4);
}

if(buzzer_active)
{
	PORTD |= (1<<PD0);
}
else
{
	PORTD &= ~(1<<PD0);
}

}
}
