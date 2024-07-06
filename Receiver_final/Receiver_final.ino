#include <Servo.h>

#include <SPI.h>
#include <RF24.h>

RF24 radio(10, 8);

const byte add_1 = 5;
const byte add_2 = 10;
int pos = 0;
//////////////////////////////////////////////////////////////
typedef struct values
{
  int val_x;
  int val_y;
  int switch_val;
}values;
/////////////////////////////////////////////////////////////
values message;

/////////////////////////////////////////////////////////////
Servo servo1;//RIGHT LEFT
Servo servo2;//UP DOWN
Servo servo3;//RIGHT LEFT
Servo servo4;//UP DOWN
Servo servo5;//RIGHT LEFT
Servo servo6;//UP DOWN

/////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
void setup() {
  servo1.attach(A0);
  servo2.attach(A1);
  servo3.attach(A2);
  servo4.attach(A3);
  servo5.attach(A4);
  servo6.attach(A5);
/////////////////////////////////////////////////////////////  
  Serial.begin(9600);
/////////////////////////////////////////////////////////////
message.val_x = 512;
message.val_y = 512;
message.switch_val = 0;
/////////////////////////////////////////////////////////////
  int result = radio.begin();

  if (result) {
    Serial.println("NRF module Working");
  } 
  else {
     Serial.println("NRF module ERROR ");
  }
  reset();
  radio.openReadingPipe(1, add_1);

  radio.setDataRate(RF24_2MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();
}
///////////////////////////////////////////////////////////////
void loop() {

  if (radio.available()) {
    radio.read(&message, sizeof(values));
    Serial.print("X : ");
    Serial.print(message.val_x);
    Serial.print("Y : ");
    Serial.print(message.val_y);
    Serial.print("Switch : ");
    Serial.println(message.switch_val);
    
  }

/////////////////////////////////////////////////////////////
  if(message.val_x == 1023)
  {move_right();
  Serial.println("Moving Right");}
  //////////////////////////////////////////////////////////
  if(message.val_x < 100)
  {move_left();
  Serial.println("Moving Left");}
  /////////////////////////////////////////////////////////
  if(message.val_y < 100)
  {move_front();
  Serial.println("Moving Front");}
  ////////////////////////////////////////////////////////
  if(message.val_y == 1023)
  {move_back();
  Serial.println("Moving Back");}  
  
}
///////////////////////////////////////////////////////////// 
void move_left()
{
  for (pos = 120; pos <= 180; pos += 1) { 
    servo1.write(pos);   
    
    delay(3);                       
  }
  for (pos = 95; pos <=150; pos += 1) { 
    servo3.write(pos);   
    
    delay(3);                       
  }

  for (pos = 134; pos <= 162; pos += 1) { 
    servo5.write(pos);   
    
    delay(3);                       
  }
  
  for (pos = 180; pos >= 120; pos -= 1) { 
    servo1.write(pos);   
    
    delay(3);                       
  }

  for (pos = 180; pos >= 75; pos -= 1) { 
    servo3.write(pos);   
    
    delay(3);                       
  }

  for (pos = 162; pos >= 134; pos -= 1) { 
    servo5.write(pos);   
    
    delay(3);                       
  }
  reset();
  
}
///////////////////////////////////////////////////////////// 
void move_right()//MOVE THE BACK SERVO FIRST
{
  for (pos = 120; pos >= 60; pos -= 1) { 
    servo1.write(pos);   
    
    delay(3);                       
  }
  for (pos = 95; pos >=60; pos -= 1) { 
    servo3.write(pos);   
    
    delay(3);                       
  }
  
  for (pos = 134; pos >= 88; pos -= 1) { 
    servo5.write(pos);   
    
    delay(3);                       
  }
  
  for (pos = 60; pos <= 120; pos += 1) { 
    servo1.write(pos);   
    
    delay(3);                       
  }

  for (pos = 60; pos <= 95; pos += 1) { 
    servo3.write(pos);   
    
    delay(3);                       
  }

  for (pos = 88; pos <= 134; pos += 1) { 
    servo5.write(pos);   
    
    delay(3);                       
  }
  reset();

}
/////////////////////////////////////////////////////////////
void move_front()
{
  for (pos = 143; pos >= 80; pos -= 1) { 
    servo4.write(pos); 
    
    delay(3);                       
  }
  
  for (pos = 70; pos >= 20; pos -= 1) { 
    servo2.write(pos);  
    
    delay(3);                       
  }

  for (pos = 80; pos <= 143; pos += 1) { 
    servo4.write(pos);  
   
    delay(3);                       
  }

  for (pos = 20; pos <= 70; pos += 1) { 
    servo2.write(pos);  
    
    delay(3);
  }
  reset();
  
}
/////////////////////////////////////////////////////////////
void move_back()
{
  for (pos = 70; pos >= 50; pos -= 1) { 
    servo2.write(pos);  
    
    delay(3);                       
  }
  for (pos = 143; pos >= 70; pos -= 1) { 
    servo4.write(pos); 
    
    delay(3);                       
  }

  for (pos = 20; pos <= 70; pos += 1) { 
    servo2.write(pos);  
    
    delay(3);                       
  }
  for (pos = 80; pos <= 143; pos += 1) { 
    servo4.write(pos);  
    
    delay(3);                      
  }
  reset();
   
}
/////////////////////////////////////////////////////////////

void reset()
{
  servo1.write(120);
  servo2.write(61);
  servo3.write(94);
  servo4.write(143);
  servo5.write(134);
  
}
