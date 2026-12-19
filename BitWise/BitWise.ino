#include <Pin.h> // I put my pin class into separate files so this file is not so long

// Create a 'Pin' object for each led and which pin it is associated with
Pin Red    = Pin(4);
Pin Blue   = Pin(5);
Pin Green  = Pin(6);
Pin Orange = Pin(7);
// Create a 'Pin' object for each button
/*
Pin Mode   = Pin(8);
Pin SpdUp  = Pin(9);
Pin SpdDw  = Pin(10);
*/
// Create a list of pointers to the LED Pin objects for easy looping.
// Creating a list of pointers allows referencing each oject by name
// instead of only index when not looping.
// This is mostly for ease of use and readability. Red.SetState() instead
// of LEDS[i].SetState().
Pin* LEDS[] = {&Red, &Blue, &Green, &Orange};
// Do the same for buttons
// Pin* Buttons[] = {&Mode, &SpdUp, &SpdDw};

//unsigned long PreviousMicro = 0; // for recording execution times
//bool offDone = false;            // to keep track of resetting LEDS to all off

// volatile int Toggle   = 0;       // Variable to toggle different shows
// volatile int SpeedMod = 1;       // Variable for show speed multiplier


ISR(TIMER1_COMPA_vect) 
{ 
  Serial.println("1 Second");
}
/*
ISR(PCINT0_vect)
{
  if (!(PINB & (1 << PINB0)))
  {
    if (Toggle == 0)
    {
      Toggle = 1;
    }
    else if (Toggle == 1)
    {
      Toggle = 0;
    }
    String str = String(Toggle);
    String str2 = "Mode Button: ";
    Serial.println(str2 + str);
  }
   if (!(PINB & (1 << PINB1)))
  {
    SpeedMod += 1;
    String str = "Speed up: ";
    String str2 = String(SpeedMod);
    Serial.println(str + str2);
  }
   if (!(PINB & (1 << PINB2)))
  {
    SpeedMod -= 1;
    if (SpeedMod < 1)
    {
      SpeedMod = 1;
    }
    String str = "Speed down: ";
    String str2 = String(SpeedMod);
    Serial.println(str + str2);
  }
}
*/
int main(void)
{
  // code that is only run once 
  Serial.begin(9600);
  // Set each LED Pin to OUTPUT mode and start at LOW state
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetMode(Pin::MODE_OUT);
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  // Ensure all pins connected to buttons are set to input and with internal pullup enabled
  /*
  for (int i = 0; i <= 2; i++)
  {
    Buttons[i]->SetMode(Pin::MODE_IN);
    Buttons[i]->SetState(Pin::PIN_HIGH);
  }
  // enable pin change interrupts for port B
  PCICR |= (1 << PCIE0);
  // enable pin change interrupts for specific pins
  PCMSK0 |= (1 << PCINT0);
  PCMSK0 |= (1 << PCINT1);
  PCMSK0 |= (1 << PCINT2);
  */
  TCCR1A = 0b00000000;
  TCCR1B = 0b00001101;
  OCR1A  = 15624;
  TIMSK1 = 0b00000010;
  sei(); // enable global interrupts
  Red.PrintBinaries();

  while(1)
  {
  }
}

void Visor()
{
  // make sure all leds are off 
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  // turn on each led sequentially while turning off the previous led 
  // this creates a sweeping 'visor' effect
  Red.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Red.SetState(Pin::PIN_LOW);
  Blue.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Blue.SetState(Pin::PIN_LOW);
  Green.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Green.SetState(Pin::PIN_LOW);
  Orange.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Orange.SetState(Pin::PIN_LOW);
  Green.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Green.SetState(Pin::PIN_LOW);
  Blue.SetState(Pin::PIN_HIGH);
  delay(100 / SpeedMod);
  Blue.SetState(Pin::PIN_LOW);
}

void Show()
{
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  // Turn each led on sequentially with 1 second delay between each
  Red.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  Blue.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  Green.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  Orange.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  // turn all leds off and wait one second
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  delay(1000 / SpeedMod);
  // turn all leds on and wait one second
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_HIGH);
  }
  delay(1000 / SpeedMod);
  // all off wait 1 s
   for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  delay(1000 / SpeedMod);
  // all on wait 1 s
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_HIGH);
  }
  delay(1000 / SpeedMod);
  // all of wait 1 s
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  delay(1000 / SpeedMod);
  // perform alternating staggered led effect
  Red.SetState(Pin::PIN_HIGH);
  Green.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  Red.SetState(Pin::PIN_LOW);
  Green.SetState(Pin::PIN_LOW);
  Blue.SetState(Pin::PIN_HIGH);
  Orange.SetState(Pin::PIN_HIGH);
  delay(1000 / SpeedMod);
  // all off
  for (int i = 0; i <= 3; i++)
  {
    LEDS[i]->SetState(Pin::PIN_LOW);
  }
  delay(1000 / SpeedMod);
}