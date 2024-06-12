#include <nRF24L01.h>
#include <printf.h>
#include <RF24.h>
#include <RF24_config.h>

/*SCRIPT FOR THE TRANSMITTER SIDE*/
#include <SPI.h>
uint8_t address[][6] = { "1Node", "2Node" };
//bool role;
typedef struct message
{
  float x_value;
  float y_value;
  int switch_value;
}message;
//Yet to declare these pins 
RF24 radio(7, 8);
message m1;
void setup() {
  pinMode(A0, INPUT);/*VRX*/ 
  pinMode(A1, INPUT);/*VRY*/
  pinMode(2, INPUT);/*Switch*/
  Serial.begin(9600);

  while (!Serial) {
    // some boards need to wait to ensure access to serial over USB
  }
  
  if (!radio.begin()) {
    Serial.println(F("radio hardware is not responding!!"));
    while (1) {}  // hold in infinite loop
  }
   radio.openWritingPipe(address[0]);

   radio.setDataRate(RF24_2MBPS);
   
   radio.setPALevel(RF24_PA_LOW);
   
   radio.stopListening();

}

void loop() {
  // put your main code here, to run repeatedly:
  float x_val = analogRead(A0);
  float x_val_mapped = map(x_val , 0, 1023, -100, 100);
  m1.x_value = x_val_mapped;
  
  float y_val = analogRead(A1);
  float y_val_mapped = map(y_val , 0, 1023, -100, 100);
  m1.y_value = y_val_mapped;
  
  int switch_1 = digitalRead(2);
  m1.switch_value = switch_1;
  /////////////////////////////////////////////////////////////////////
  //payload1 = x_val_mapped;
  //payload2 = y_val_mapped;
  //payload3 = switch_1;
  /////////////////////////////////////////////////////////////////////
  Serial.print("The x joystick value = ");
  Serial.println(x_val_mapped);
  Serial.print("The y joystick value = ");
  Serial.println(y_val_mapped);

  if(switch_1 == 0)
    Serial.println("The switch is off");
  else
    Serial.println("The switch is on");
  /////////////////////////////////////////////////////////////////////
  //radio.stopListening();
  /////////////////////////////////////////////////////////////////////
  //Payload transmission for X values 
  
  
  radio.setPayloadSize(sizeof(m1));

  


  bool report1 = radio.write(&m1, sizeof(m1));
  if(report1){Serial.println("Sent all the values");}
    else{Serial.println("Error occured!!!!!");}
    
  //Payload transmission for Y values 
  //radio.setPayloadSize(sizeof(payload2));

  //radio.openWritingPipe(address[0]);


  //report1 = radio.write(&payload2, sizeof(float));
  //if(report1){Serial.println("Sent the Y values");}
   // else{Serial.println("Error occured!!!!!");}

  //Payload transmission for Switch value 
  //radio.setPayloadSize(sizeof(payload3));

  //radio.openWritingPipe(address[0]);


  //report1 = radio.write(&payload1, sizeof(int));
  //if(report1){Serial.println("Sent the Switch value");}
  //  else{Serial.println("Error occured!!!!!");}

}
