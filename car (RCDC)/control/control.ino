#include <Servo.h>
#include "Adafruit_LEDBackpack.h"

// servo config

// servo control pin
const int SERVO_CONTROL = 9;
// analog potentiometer input for servo rotation
const int SERVO_CONTROL_INPUT = A0;
// in case of offset when onnectng to real parts
const int SERVO_OFFSET = 0;
// percent of full range which will be used
const double SERVO_RANGE = 0.5;

Servo servo;

// motor control
//rotation speed control
const int SPEED_CONTROL = 6;
const int SPEED_CONTROL_INPUT = A1;
// rotation direction control
const int ROTATE_CLOCKWISE = 8;
const int ROTATE_COUNTERCLOCKWISE = 7;

const int ROTATION_CHANGE_CONTROL = 2;

// display config 

Adafruit_7segment dis = Adafruit_7segment();
const int INFO_CHANGE_CONTROL = 3;

// dynamic variables
int servo_state;
int speed;
bool showingSpeed = true;
bool clockwise = false;
bool button_pressed = false;
bool mode_change_button_pressed= false;

// filter percent, smaller values - longer responce time
const double FILTER_PERCENT = 0.3;

void setup()
{
  // servo
  servo.attach(SERVO_CONTROL);
  
  pinMode(SERVO_CONTROL_INPUT, INPUT);
  
  // motor
  pinMode(ROTATION_CHANGE_CONTROL, INPUT);
  
  pinMode(SPEED_CONTROL, OUTPUT); 
  digitalWrite(SPEED_CONTROL, HIGH); 
  
  pinMode(ROTATE_COUNTERCLOCKWISE, OUTPUT); 
  pinMode(ROTATE_CLOCKWISE, OUTPUT);
  
  digitalWrite(ROTATE_COUNTERCLOCKWISE, HIGH);
  digitalWrite(ROTATE_CLOCKWISE, LOW); 
  
  // info display
  dis.begin(112);
  pinMode(INFO_CHANGE_CONTROL, INPUT);
  
  Serial.begin(9600); 
}


int analog_to_degrees(int analog_input){
	return map(analog_input, 0, 1023, 0, 180) + SERVO_OFFSET;
}


void set_rotation_direction(){
  if(clockwise){
  	digitalWrite(ROTATE_COUNTERCLOCKWISE, LOW);
  	digitalWrite(ROTATE_CLOCKWISE, HIGH); 
  }
  else{
   	digitalWrite(ROTATE_CLOCKWISE, LOW);
  	digitalWrite(ROTATE_COUNTERCLOCKWISE, HIGH);  
  }
}


int filter_value(int new_value, int old_value){
	return (new_value * FILTER_PERCENT) + (old_value * (1 - FILTER_PERCENT));
}


void loop()
{
  // servo control
  servo_state = filter_value(analogRead(SERVO_CONTROL_INPUT), servo_state);
  //Serial.println(servo_state);
  int servo_angle = analog_to_degrees(servo_state) * SERVO_RANGE + 90 * (1 - SERVO_RANGE);
  //Serial.println(servo_angle);
  servo.write(servo_angle);
  //analogWrite(SERVO_CONTROL, servo_state / 4);
  
  // motor control
  
  // motor rotation direction control
  int button_state = digitalRead(ROTATION_CHANGE_CONTROL);
  //Serial.println(button_state);
  if(button_state == HIGH){
    if(!button_pressed){
    	button_pressed = true;
      	clockwise = !clockwise;
      	set_rotation_direction();
      	Serial.println("changed");
    }
      
  }
  else{
  	button_pressed = false;
  }
  
  // motor speed control
  speed = filter_value(analogRead(SPEED_CONTROL_INPUT), speed);
  analogWrite(SPEED_CONTROL, speed / 4);
  
  // print info on display logic
  
  // handle mode switching 
  int mode_change_button_state = digitalRead(INFO_CHANGE_CONTROL);
  if(mode_change_button_state == HIGH){
    if(!mode_change_button_pressed){
    	mode_change_button_pressed = true;
      	showingSpeed = ! showingSpeed;
      	Serial.println("changed mode");
    }
  }
  else{
  	mode_change_button_pressed = false;
  }
  
  // print info on display 
  if (showingSpeed) {
	dis.println(int(speed / 1024.0 * 100 * (1 - 2 * clockwise)));
  } 
  else {
  	dis.println(int(servo_state / 1024.0 * 100));
  }
  dis.writeDisplay();
  
  delay(100);

}