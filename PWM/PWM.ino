volatile int MotorMode = 0;
volatile bool ModeChanged = true;
volatile bool Tick = false;

int main(void) 
{
  Serial.begin(9600);
  // set pins 2, 3, and 4 as outputs and leave 5 and 6 as input for buttons
  DDRD   = 0b00011100; // IN: 5, 6, 7 OUT: 2,3,4
  PORTD  = 0b11100000; // start with output pins low and enable pullup on 5 & 6

  // Setup interrupts on pins 5 & 6 & 7
  PCICR  |= (1 << 2); // Enable interrupts on PORTD
  PCMSK2 |= (1 << 5); // Enable interrupts on pin 5
  PCMSK2 |= (1 << 6); // Enable interrupts on pin 6
  PCMSK2 |= (1 << 7); // Enable interrupts on pin 6

  // Setup PWM on pin 3
  TCCR2A = 0b00100001; // set up PWM
  TCCR2B = 0b00000110; // set up PWM and prescaler
  OCR2B  = 150;         // set initial duty cycle

  // Setup interrupt on timer 1
  TCCR1A = 0b00000000; // use normal port operation
  TCCR1B = 0b00001101; // set prescaler to 1024 and use mode 4 (triggers on TOP of OCR1A, clears timer, and updates immeditely)
  OCR1A  = 6250;       // value that is compared against Timer Count
  TIMSK1 = 0b00000010; // enables interrupt on OCR1A compare match

  // Enable global interrupts
  sei();


  while (1) 
  {
    // if the mode has changed then reset ModeChanged to false
    // and run the corresponding funtion based upon current mode
    // checking if the mode has changed stops the loop from 
    // constantly running one of the direction functions infinitely
    if (ModeChanged)
    {
      ModeChanged = false;
      if (MotorMode == 0) { Stop(); }
      else if (MotorMode == 1) { Forward(); }
      else if (MotorMode == 2) { Backward(); }
    }
  }
}

void Forward()
{
  // Set pin 4 low and pin 2 high and keep pullup on 5 and 6 and 7
  PORTD = 0b11100100;
}

void Backward()
{
  // Set pin 2 low and pin 4 high and keep pullup on 5 and 6 and 7
  PORTD = 0b11110000;
}

void Stop()
{
  // set pin 4 and 2 low and keep pullup on 5 and 6 and 7
  PORTD = 0b11100000;
}

ISR(PCINT2_vect)
{
  /*
   Check that pin 5, 6, or 7 is low meaning button was pressed
   and that at least 400 miliseconds has passed since 
   the last button press. The time delay helps eliminate
   mode changes from button bouncing.  
  */
  Serial.println("Interrupt Triggered");
  if (!(PIND & (1 << PIND5)) && Tick == true)
  {
    // reset timer to 0 and switch tick to false
    TCNT1 = 0;
    Tick = false;

    // flag mode has changed so that the event
    // is known outside the interrupt function
    ModeChanged = true;

    // reset mode to 0 if it reaches 2 otherwise increment 1
    if (MotorMode == 2) { MotorMode = 0; } else { MotorMode++; }
  }

  if (!(PIND & (1 << PIND6)) && Tick == true)
  {
    // reset timer to 0 and switch tick to false
    if (OCR2B == 255) // clamps OCRB2 too max 255
    {
      OCR2B = 255;
    }
    else
    {
      OCR2B += 15; // increase duty cycle
      Serial.println(OCR2B);
    }

    // reset tick and timer 1 count
    TCNT1 = 0;
    Tick = false;
  }

  if (!(PIND & (1 << PIND7)) && Tick == true)
  {
    if (OCR2B == 150) // Clamp OCRB2 min to 150
    {
      OCR2B = 150;
    }
    else
    {
      OCR2B -= 15; // Decrease duty cycle
      Serial.println(OCR2B);
    }
    // reset tick and timer 1 count
    TCNT1 = 0;
    Tick = false;
  }
}

ISR(TIMER1_COMPA_vect) 
{
  // set tick to true so that functions outside of
  // timer interrupt function know 400 ms has passed
  Tick = true; 
}
