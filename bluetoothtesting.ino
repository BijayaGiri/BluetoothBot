char Incoming_value = '0';
const int motor1pin1 = 5;
const int motor1pin2 = 6;
const int motor2pin1 = 9;
const int motor2pin2 = 10;

int forwardspeed = 100;
int reversespeed = 100;
int turnSpeed = 80;
int currentspeed = 0;
int buzzer = 11;

void setup() {
  Serial.begin(9600);
  Serial.println("Ready");
  pinMode(13, OUTPUT);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void movestraight() {
  Serial.print("Moving straight with speed");
    Serial.println(forwardspeed);

  
  digitalWrite(motor1pin1, LOW);  // Use analogWrite for speed
  analogWrite(motor1pin2, forwardspeed);
  digitalWrite(motor2pin1, LOW);  // Use analogWrite for speed
  analogWrite(motor2pin2, forwardspeed);
}

void runbuzzer(int duration) {
digitalWrite(buzzer,HIGH);
  delay(duration);
  noTone(buzzer);
}

void moveright() {
  Serial.println("Turning LEFT");
  analogWrite(motor1pin1, LOW);  // Left motor slow
  digitalWrite(motor1pin2, LOW);
  analogWrite(motor2pin1, turnSpeed);  // Right motor faster
  digitalWrite(motor2pin2, LOW);
}

void threesixty() {
  Serial.println("360 degree spin");
  analogWrite(motor1pin1, turnSpeed);  // Left motor forward
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, LOW);
  analogWrite(motor2pin2, turnSpeed);  // Right motor backward
}

void stop() {
  Serial.println("Stopping");
  digitalWrite(motor1pin1, LOW);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, LOW);
  digitalWrite(motor2pin2, LOW);
}

void moveleft() {
  Serial.println("Turning RIGHT");
  analogWrite(motor1pin1, turnSpeed);  // Left motor faster
  digitalWrite(motor1pin2, LOW);
  analogWrite(motor2pin1, LOW);  // Right motor slow
  digitalWrite(motor2pin2, LOW);
}

void back() {

   Serial.println("Moving reverse");
  analogWrite(motor1pin1, reversespeed);  // Use analogWrite for speed
  digitalWrite(motor1pin2, LOW);
  analogWrite(motor2pin1, reversespeed);  // Use analogWrite for speed
  digitalWrite(motor2pin2, LOW);
}

void loop() {
  if (Serial.available() > 0) {
    Incoming_value = Serial.read();
    Serial.print("Incoming Value is: ");
    Serial.println(Incoming_value);
    
    if (Incoming_value == 'f') {
      movestraight();
    } else if (Incoming_value == 'b') {
      back();
    } else if (Incoming_value == 'r') {
      moveright();
    } else if (Incoming_value == 'l') {
      moveleft();
    } else if (Incoming_value == 'z') {
      back();
    } else if (Incoming_value == 's') {
      stop();
    } else if (Incoming_value == 'w') {
      threesixty();
    } else if (Incoming_value == 'x') {  // Fixed: == not =
      runbuzzer(500);
    }
  }
}