int main(void) 
{
  // setup code that only runs once
  DDRB  = 0b00000010; // set pin 9 as output
  TCCR1A = 0b10000000; // set clear on up-count match and set on down on OCR1A (pin 9)
  TCCR1B = 0b00010010; // set WGM mode 8 and prescale of 8

  ICR1 = 20000; // period of 20 miliseconds

  OCR1A = 1500; // Start in stop state


  while (1) 
  {
    // Check if pin 4 is high or low
    if (PIND & 0b00010000) // HIGH PIR sensor triggered
    {
      OCR1A = 1750; // Set pulse width to make servo rotate at about %50 top speed
    } 
    else 
    {
      OCR1A = 1500; // Set pulse width to stop servo
    }
  }
}