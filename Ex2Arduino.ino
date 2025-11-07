const int buttonPin = 8;   // Arduino digital pin 8 (PB0)
const int ledPin = 13;     // Arduino digital pin 13

volatile bool ledState = false;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);  // Enable internal pull-up on pin 8
  pinMode(ledPin, OUTPUT);
  // Enable Pin Change Interrupt for pin 8 (PB0 = PCINT0)
  PCICR |= (1 << PCIE0);    // Enable pin change interrupt group 0 (PORTB)
  PCMSK0 |= (1 << PCINT0);  // Enable pin change interrupt for PB0

  // Clear any pending flag (optional but clean)
  PCIFR |= (1 << PCIF0);

  // Enable global interrupts
  sei();
}

// ISR for Pin Change Interrupt 0 (PORTB group)
ISR(PCINT0_vect) {
  // Check if pin changed from HIGH to LOW
  if (!(PINB & (1 << PB0))) {   // If PB0 is LOW now
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}

void loop() {
  
}
