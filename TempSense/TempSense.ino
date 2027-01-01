#include <Pin.h>

const int TMPPin = A0;
float mV = 4.88;

int main(void)
{
  init();
  Serial.begin(9600);

  while(1)
  {
    float ReadValue = (((mV * (float)analogRead(A0)) - 500) / 10);
    Serial.println(ReadValue);
    _delay_ms(1000);
  }
}
