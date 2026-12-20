int main(void) {
  // setup code that only runs once
  DDRD = 0b10000000; // set pin 7 as output
  while (1) {
    // code that loops forever
    if (PIND & 0b00010000) { // check if pin 4 is high
      PORTD |= 0b10000000; // turn LED on
    } else {
      PORTD &= 0b01111111; // turn LED off
    }
  }
}
