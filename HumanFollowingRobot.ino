#include <NewPing.h>

// Ultrasonic Sensor Pins
#define ULTRASONIC_SENSOR_TRIG 11
#define ULTRASONIC_SENSOR_ECHO 12

// Speed Settings
#define MAX_FORWARD_MOTOR_SPEED 75
#define MAX_MOTOR_TURN_SPEED_ADJUSTMENT 50

// Distance Limits (cm)
#define MIN_DISTANCE 10
#define MAX_DISTANCE 30

// IR Sensor Pins
#define IR_SENSOR_RIGHT 2
#define IR_SENSOR_LEFT 3

// Right Motor
int enableRightMotor = 5;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left Motor
int enableLeftMotor = 6;
int leftMotorPin1 = 9;
int leftMotorPin2 = 10;

// Ultrasonic Sensor Object
NewPing mySensor(
  ULTRASONIC_SENSOR_TRIG,
  ULTRASONIC_SENSOR_ECHO,
  400
);

void setup()
{
  // Right Motor
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  // Left Motor
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  // IR Sensors
  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  Serial.begin(9600);

  rotateMotor(0, 0);
}

void loop()
{
  int distance = mySensor.ping_cm();

  int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
  int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);

  /*
     IR Sensor Logic

     LOW  = Hand Detected
     HIGH = No Hand Detected
  */

  // Turn Right
  if (rightIRSensorValue == LOW &&
      leftIRSensorValue == HIGH)
  {
    rotateMotor(
      MAX_FORWARD_MOTOR_SPEED -
      MAX_MOTOR_TURN_SPEED_ADJUSTMENT,

      MAX_FORWARD_MOTOR_SPEED +
      MAX_MOTOR_TURN_SPEED_ADJUSTMENT
    );
  }

  // Turn Left
  else if (rightIRSensorValue == HIGH &&
           leftIRSensorValue == LOW)
  {
    rotateMotor(
      MAX_FORWARD_MOTOR_SPEED +
      MAX_MOTOR_TURN_SPEED_ADJUSTMENT,

      MAX_FORWARD_MOTOR_SPEED -
      MAX_MOTOR_TURN_SPEED_ADJUSTMENT
    );
  }

  // Move Forward
  else if (distance >= MIN_DISTANCE &&
           distance <= MAX_DISTANCE)
  {
    rotateMotor(
      MAX_FORWARD_MOTOR_SPEED,
      MAX_FORWARD_MOTOR_SPEED
    );
  }

  // Stop
  else
  {
    rotateMotor(0, 0);
  }

  delay(50);
}

void rotateMotor(int rightMotorSpeed,
                 int leftMotorSpeed)
{
  // Right Motor Direction
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  }
  else if (rightMotorSpeed > 0)
  {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  }
  else
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);
  }

  // Left Motor Direction
  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  }
  else if (leftMotorSpeed > 0)
  {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  }
  else
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);
  }

  analogWrite(enableRightMotor,
              abs(rightMotorSpeed));

  analogWrite(enableLeftMotor,
              abs(leftMotorSpeed));
}
