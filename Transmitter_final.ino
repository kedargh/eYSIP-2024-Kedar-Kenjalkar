#include <SPI.h>
#include <RF24.h>

RF24 radio(10, 9);

const byte add_1 = 5;
const byte add_2 = 10;

typedef struct values
{
  int val_x;
  int val_y;
  int switch_val;
}values;

values message;

void setup() {
  Serial.begin(9600);
  pinMode(A0,INPUT);//VRX
  pinMode(A1,INPUT);//VRY
  pinMode(A2,INPUT);//SWITCH
  int result = radio.begin();

  if (result) {
    Serial.println("NRF module Working");
  } 
  else {
     Serial.println("NRF module ERROR ");
  }

  radio.openWritingPipe(add_1);
  
  radio.setDataRate(RF24_2MBPS); 

  radio.setPALevel(RF24_PA_MIN);
  
}

void loop() {
  message.val_x = analogRead(A0);
  message.val_y = analogRead(A1);
  message.switch_val = analogRead(A2);
  
  radio.stopListening();
  radio.write(&message, sizeof(values));

  Serial.println("Sent values - ");
  Serial.print("X = ");
  Serial.println(message.val_x);
  Serial.print("Y = ");
  Serial.println(message.val_y);
  Serial.print("Switch = ");
  Serial.println(message.switch_val);

  delay(10);
 }
