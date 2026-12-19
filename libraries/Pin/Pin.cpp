#include "Pin.h"

Pin::Pin(int PinNumber)
{
  Pin::Pin = PinNumber;
  Pin::Initialize();
}

int Pin::Initialize()
{
  // Make sure the pin is one of the 13 digital pins 
    if (Pin > 13 || Pin < 0)
    {
      Serial.println("Error Initializing: No such pin.");
      return 0;
    }
    else if (Pin >= 0 && Pin <= 7) // If the pin is between 0 and 7 set the proper port (D) and Bit index
    {
      Port = D;
      Bit = Pin;
    }
    else if (Pin >= 8 && Pin <= 13) // If the pin is between 8 and 13 set the proper port (B) and Bit index
    {
      Port = B;
      Bit = Pin - 8;
    }
}

void Pin::SetMode(ModeComm Comm)
{
  switch (Port)
    {
      case B:
        switch (Comm)
        {
          case MODE_IN:
            DDRB &= ~(1 << Bit);
            break;
          case MODE_OUT:
            DDRB |= (1 << Bit);
            break;
        }
      break;

      case D:
        switch (Comm)
        {
          case MODE_IN:
            DDRD &= ~(1 << Bit);
            break;
          case MODE_OUT:
            DDRD |= (1 << Bit);
            break;
        }
      break;
    }
}

void Pin::SetState(StateComm Comm)
{
  switch (Port)
    {
      case B:
        switch (Comm)
        {
          case PIN_LOW:
            PORTB &= ~(1 << Bit);
            break;
          case PIN_HIGH:
            PORTB |= (1 << Bit);
            break; 
        }
      break;

      case D:
        switch (Comm)
        {
          case PIN_LOW:
            PORTD &= ~(1 << Bit);
            break;
          case PIN_HIGH:
            PORTD |= (1 << Bit);
            break; 
        }
      break;
    }
}

void Pin::PrintBinaries()
{
   Serial.println("Pin:  " + String(Pin));
    Serial.println("Bit:  " + String(Bit));
    Serial.println("Port: " + String(Port));
    Serial.print("DDRB:  0b");
    for (int i = 7; i >= 0; i--)
    { 
      Serial.print(bitRead(DDRB, i));
    }
    Serial.print("\n");

    Serial.print("PORTB: 0b");
    for (int i = 7; i >= 0; i--)
    { 
      Serial.print(bitRead(PORTB, i));
    }
    Serial.print("\n");
    Serial.print("DDRD:  0b");
    for (int i = 7; i >= 0; i--)
    { 
      Serial.print(bitRead(DDRD, i));
    }
    Serial.print("\n");

    Serial.print("PORTD: 0b");
    for (int i = 7; i >= 0; i--)
    { 
      Serial.print(bitRead(PORTD, i));
    }
    Serial.print("\n\n");
}