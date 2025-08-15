#include <LoRa.h>
#include <SoftwareSerial.h>

int SyncWord = 0x22;
SoftwareSerial espSerial(4, 5);  // RX = 4, TX = 5

volatile bool gLedPin = false;

void setup() {
  Serial.begin(115200);
  espSerial.begin(9600);

  pinMode(7, OUTPUT);
  digitalWrite(7, LOW);

  // Timer Setup
  cli(); // Stop interrupts
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A = 15624;
  TCCR1B |= (1 << WGM12);
  TCCR1B |= (1 << CS12) | (1 << CS10);
  TIMSK1 |= (1 << OCIE1A);
  sei(); // Enable interrupts

  while (!Serial);
  Serial.println("LoRa Sender");

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  LoRa.setSpreadingFactor(12);
  LoRa.setSignalBandwidth(62.5E3);
  LoRa.setCodingRate4(8);
  LoRa.setSyncWord(SyncWord);
}

void loop() {
  if (espSerial.available()) {
    String data = espSerial.readStringUntil('\n');
    Serial.println("Data from ESP: " + data);
    
    LoRa.beginPacket();  
    LoRa.print(data);
    LoRa.endPacket();
  }

  if (gLedPin) {
    Serial.println("Timer Event");
    digitalWrite(7, !digitalRead(7)); // Toggle LED on Pin 7
    gLedPin = false;
  }
}

ISR(TIMER1_COMPA_vect) {
  static volatile int ledFlag = 0;
  if (++ledFlag >= 15) {
    gLedPin = true;
    ledFlag = 0;
  }
}
