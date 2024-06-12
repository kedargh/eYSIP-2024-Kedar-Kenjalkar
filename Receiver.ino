#include <nRF24L01.h>
#include <printf.h>
#include <RF24.h>
#include <RF24_config.h>
#include <Servo.h>
#include <SPI.h>
typedef struct message
{
  float x_value;
  float y_value;
  int switch_value;
}message;
message m2;
///////////////////////////////////////////////////////
RF24 radio(8,7);
///////////////////////////////////////////////////////
uint8_t address[][6] = { "1Node", "2Node" };
///////////////////////////////////////////////////////
Servo servo1,servo2,servo3,servo4,servo5,servo6,servo7;
//Lets consider for forward movement we are using servos - 1,3,5,7
//Lets consider for sideward movement we are using servos - 2,4,6
///////////////////////////////////////////////////////
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  while (!Serial) {
    // some boards need to wait to ensure access to serial over USB
  }

  // initialize the transceiver on the SPI bus
  if (!radio.begin()) {
    Serial.println(F("radio hardware is not responding!!"));
    while (1) {}  // hold in infinite loop
  }

   
  radio.openReadingPipe(1, address[1]);
  radio.setDataRate(RF24_2MBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
  Serial.println("Radio configured properly entering the loop function");
}

void loop() {
  // put your main code here, to run repeatedly:
  uint8_t pipe;
  if (radio.available())
  {
    radio.read(&m2, sizeof(m2));
    Serial.println("Received all the values of the joystick ");
    Serial.print("X value of joystick = ");
    Serial.println(m2.x_value);
    Serial.print("Y value of joystick = ");
    Serial.println(m2.y_value);
    Serial.print("Switch value of joystick = ");
    Serial.println(m2.switch_value);
  }

  
  

}
