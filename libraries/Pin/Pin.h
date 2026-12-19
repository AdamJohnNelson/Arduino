#pragma once;
#include <Arduino.h>

class Pin
{
  private:
    int Pin;   
    int Port;  
    int Bit;  

  public:
    enum StateComm
    {
      PIN_LOW,
      PIN_HIGH
    };

    enum ModeComm
    {
      MODE_IN,
      MODE_OUT
    };

    enum Port
    {
      A,
      B,
      C,
      D
    };

  Pin(int PinNumber);
  int Initialize();
  void SetMode(ModeComm Comm);
  void SetState(StateComm Comm);
  void PrintBinaries();
};