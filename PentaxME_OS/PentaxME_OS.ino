#define ARMED 0
#define SHUTTER_OPEN 1
#define DISARMED 2

#define PIN_FLASH_SYNC 2
#define PIN_CHARGE 3
#define PIN_SOLENOID 5

#define CHARGED LOW
//#define FIRED LOW
#define FIRED HIGH

uint8_t state = DISARMED;

unsigned long previous = 0;
//const long interval = 15000UL;
const long interval = 1800;

void setup() {
  pinMode(PIN_FLASH_SYNC, INPUT);
  pinMode(PIN_CHARGE, INPUT);
  pinMode(PIN_SOLENOID, OUTPUT);
  digitalWrite(PIN_SOLENOID, LOW);
}

void loop() {

  switch (state) {
    case DISARMED:
      if (digitalRead(PIN_CHARGE) == CHARGED)
        state = ARMED;
      break;
    case ARMED:
      digitalWrite(PIN_SOLENOID, HIGH);
      if (digitalRead(PIN_CHARGE) == HIGH) {
        //if (digitalRead(PIN_MIRROR)) {
        state = SHUTTER_OPEN;
        previous = micros();
      }
      break;
    case SHUTTER_OPEN:
      unsigned long current = micros();
      if (current - previous >= interval) {
        previous = current;
        digitalWrite(PIN_SOLENOID, LOW);
        state = DISARMED;
      }
      break;
  }
}
