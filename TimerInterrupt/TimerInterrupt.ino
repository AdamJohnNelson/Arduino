#include <Pin.h>

/*
  Just to be clear, I do use the help of the AI embedded in to google search (which I believe is Gemini) along 
  with other resources like stackoverflow. I do not use it to generate code, but I do use it to help translate
  my intentions into code. I do not inherently trust AI to fully generate any code in any case. There have been
  many instances where I have and it led to more headaches than anything. Along with the fact that, assuming AI
  generated code does work on occasion, it teaches me nothing to blindly copy and paste. AI has helped me a lot
  on many occasions, I will admit, but it is just tool for learning to be more than anything else. It is much 
  to ;earn and build ideas by prompting an AI with your intentions and evaluating what it generates than learning
  by trail and error. There are a lot of things in coding to remember and it reminds me and reinforces a lot of these
  things that I would normally not remember right off the top of my head. That all being said, in all my code here and
  in all previous code I have submitted; This is the philosophy I have conducted myself with meaning nearly everything
  is written completely by me. For example, in this code I wanted to come up with a way to step through a lighting sequence
  based upon the timer interrupt. AI gave me a general outline and I only used the basic idea provided to me and rewrote 
  that to be implemented specifically for my specific application.
*/

Pin Red    = Pin(4);
Pin Blue   = Pin(5);
Pin Green  = Pin(6);
Pin Orange = Pin(7);

Pin* LEDS[] = {&Red, &Blue, &Green, &Orange};

volatile bool Tick = false;
int Step = 1;

/* This section was inspired by Gemini AI */
ISR(TIMER1_COMPA_vect) 
{
  Tick = true; // signifies a timer interrupt has occurred
}
/* END */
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
  TCCR1A = 0b00000000; // use normal port operation
  TCCR1B = 0b00001101; // set prescaler to 1024 and use mode 4 (triggers on TOP of OCR1A, clears timer, and updates immeditely)
  OCR1A  = 15624;      // value that is compared against Timer Count (can be changed to modify step speed)
  TIMSK1 = 0b00000010; // enables interrupt on OCR1A compare match
  sei(); // enable global interrupts

  while(1)
  {
    ExecuteStep();
  }
}

void ExecuteStep()
{
  /* This section was inspired by Gemini AI */
  if (Tick == true)
  {
    Tick = false;
    switch (Step)
    {
      case 1:
      Red.SetState(Pin::PIN_HIGH);
      Step++;
      break;
      case 2:
      Red.SetState(Pin::PIN_LOW);
      Blue.SetState(Pin::PIN_HIGH);
      Step++;
      break;
      case 3:
      Blue.SetState(Pin::PIN_LOW);
      Green.SetState(Pin::PIN_HIGH);
      Step++;
      break;
      case 4:
      Green.SetState(Pin::PIN_LOW);
      Orange.SetState(Pin::PIN_HIGH);
      Step++;
      break;
      case 5:
      Orange.SetState(Pin::PIN_LOW);
      Step = 1;
    }
  }
  /* END */
}

/* GENERATED CODE THAT I DERIVED FROM
volatile bool tick = false;
int step = 0;

void setup() {
  Serial.begin(9600);
  DDRB |= (1 << PB5); // Pin 13 output

  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;
  OCR1A = 15624; // 1-second interval (16MHz / 1024 - 1)
  TCCR1B |= (1 << WGM12); // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10); // 1024 prescaler
  TIMSK1 |= (1 << OCIE1A); // Enable compare interrupt
  sei();
}

// Fires every 1 second
ISR(TIMER1_COMPA_vect) {
  tick = true;
}

void loop() {
  if (tick) {
    tick = false; // Reset flag

    // Execute one step per second
    switch (step) {
      case 0:
        Serial.println("Line 1: Turn LED ON");
        PORTB |= (1 << PB5);
        step++;
        break;

      case 1:
        Serial.println("Line 2: Do second action");
        // Your second block of code here
        step++;
        break;

      case 2:
        Serial.println("Line 3: Turn LED OFF");
        PORTB &= ~(1 << PB5);
        step = 0; // Reset to 0 to loop, or set to 3 to stop
        break;
    }
  }

  // Other non-blocking tasks can run continuously here
}
*/
