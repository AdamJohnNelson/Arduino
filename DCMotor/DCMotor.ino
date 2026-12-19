#include <Pin.h>

// Instantiate pin objects
Pin ForwardPin  = Pin(2);
Pin BackwardPin = Pin(4);
Pin ModePin     = Pin(5);

// Declare global variables
volatile int MotorMode = 0;
volatile bool ModeChanged = true;
volatile bool Tick = false;


int main(void) 
{
  // setup code //
  Serial.begin(9600);

  // Set pins 2 & 4 to output
  ForwardPin.SetMode(Pin::MODE_OUT); 
  BackwardPin.SetMode(Pin::MODE_OUT);

  // Set pins 2 & 4 to low
  ForwardPin.SetState(Pin::PIN_LOW); 
  BackwardPin.SetState(Pin::PIN_LOW);

  // Set pin 5 to input and enable internal pullup
  ModePin.SetMode(Pin::MODE_IN);
  ModePin.SetState(Pin::PIN_HIGH);

  // Enable interrupts on PORTD
  PCICR |= (1 << PCIE2);

  // Enable interrupts on pin 5
  PCMSK2 |= (1 << PCINT21);

  // Enable timer interrupt with 1024 prescaler and trigger on compare match of 50 ms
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
  // Set pin 4 low and pin 2 high
  BackwardPin.SetState(Pin::PIN_LOW);
  ForwardPin.SetState(Pin::PIN_HIGH);
  // DEBUG: Serial.println("Forward");
}

void Backward()
{
  // Set pin 2 low and pin 4 high
  ForwardPin.SetState(Pin::PIN_LOW);
  BackwardPin.SetState(Pin::PIN_HIGH);
  // DEBUG: Serial.println("Backward");
}

void Stop()
{
  // set pin 4 and 2 low
  ForwardPin.SetState(Pin::PIN_LOW);
  BackwardPin.SetState(Pin::PIN_LOW);
  // DEBUG: Serial.println("Stop");
}

ISR(PCINT2_vect)
{
  /*
   Check that pin 5 is low meaning button was pressed
   and that at least 400 miliseconds has passed since 
   the last button press. The time delay helps eliminate
   mode changes from button bouncing.  
  */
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
}

ISR(TIMER1_COMPA_vect) 
{
  // set tick to true so that functions outside of
  // timer interrupt function know 400 ms has passed
  Tick = true; 
}