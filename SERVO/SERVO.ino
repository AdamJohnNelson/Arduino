volatile int TickCount = 0;

int main(void) 
{
  init();
  Serial.begin(9600);
  DDRB  = 0b00000010; // set pin 9 as output
  DDRD  = 0b00000000; // make sure pins 2,3,4 are input
  PORTD = 0b00011100; // enable pullup on pins 2,3,4

  TCCR1A = 0b10000000; // set clear on up-count match and set on down on OCR1A (pin 9)
  TCCR1B = 0b00010010; // set WGM mode 8 and prescale of 8

  ICR1 = 20000; // period of 20 miliseconds

  OCR1A = 1500; // Start servo at 90 degrees

  TCCR0A  = 0b00000000; // Timer 0 normal mode
  TCCR0B  = 0b00000101; // 1024 pre scaler
  OCR0A   = 255;        // Compare match at 255 counts
  TIMSK0  = 0b00000010; // Enable Interrupts on Timer0 OCR0A match

  while (1) 
  {
    // check home button is pressed and about 26 miliseconds has passed
    if (!(PIND & (1 << PIND2)) && TickCount > 2)
    {
      OCR1A = 1500;  // set servo 90 degrees
      TickCount = 0; // reset tick count
    }

    // check up button is pressed and about 26 miliseconds has passed
    if (!(PIND & (1 << PIND3)) && TickCount > 2)
    {
      if (OCR1A < 2500)
      {
        OCR1A += 10;   // move servo
        TickCount = 0; // Reset tick count
      }
    }

    // check down button is pressed and about 26 miliseconds has passed
    if (!(PIND & (1 << PIND4)) && TickCount > 2)
    {
      if (OCR1A > 500)
      {
        OCR1A -= 10;   // move servo
        TickCount = 0; // reset tick count
      }
    }
  }
}


// Timer 0 interrupt for counting 13 milisecond ticks
ISR(TIMER0_COMPA_vect)
{
  TickCount += 1;
}