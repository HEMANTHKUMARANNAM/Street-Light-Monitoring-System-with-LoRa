#include <LoRa.h>
#include <SoftwareSerial.h>

SoftwareSerial dataSerial(4, 5);  // RX = 4, TX = 5

int SyncWord = 0xC3;
volatile bool gLedPin = false;
int dataCount = 0;  // Counter for received data

void setup() {
  Serial.begin(115200);
  dataSerial.begin(9600);



  pinMode(7, OUTPUT);
  digitalWrite(7, LOW);

  pinMode(A5, OUTPUT);
  digitalWrite(A5, HIGH);

  // Timer Setup
  cli(); // Stop interrupts
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A = 15624;  // Set timer compare match register
  TCCR1B |= (1 << WGM12);  // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10);  // 1024 prescaler
  TIMSK1 |= (1 << OCIE1A);  // Enable timer compare interrupt
  sei(); // Enable interrupts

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
  while (dataSerial.available()) {

    String data = dataSerial.readStringUntil('\n');

    Serial.println(data);

    if( data.indexOf('0') != -1 )
    {
      digitalWrite(A5 , HIGH);
    }
    if( data.indexOf('1') != -1 )
    {
      digitalWrite(A5 , LOW);
    }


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
