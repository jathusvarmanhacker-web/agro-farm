#define FLAME 2

#define TRIG1 5
#define ECHO1 6

#define TRIG2 7
#define ECHO2 8

#define BUZZER 9
#define RELAY 10

float getDistance(int trigPin,int echoPin){

  digitalWrite(trigPin,LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin,HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin,LOW);

  long duration = pulseIn(echoPin,HIGH);

  float distance = duration * 0.034 / 2;

  return distance;
}

void setup() {

  Serial.begin(9600);

  pinMode(FLAME,INPUT);

  pinMode(TRIG1,OUTPUT);
  pinMode(ECHO1,INPUT);

  pinMode(TRIG2,OUTPUT);
  pinMode(ECHO2,INPUT);

  pinMode(BUZZER,OUTPUT);
  pinMode(RELAY,OUTPUT);
}

void loop() {

  int flame = digitalRead(FLAME);

  float d1 = getDistance(TRIG1,ECHO1);
  float d2 = getDistance(TRIG2,ECHO2);

  String status = "SAFE";

  if(flame == 0){

    status = "FIRE";

    digitalWrite(BUZZER,HIGH);
  }

  else if(d1 < 20 || d2 < 20){

    status = "MOTION";

    digitalWrite(BUZZER,HIGH);
  }

  else{

    digitalWrite(BUZZER,LOW);
  }

  Serial.print(status);
  Serial.print(",");
  Serial.print(d1);
  Serial.print(",");
  Serial.println(d2);

  if(Serial.available()){

    String command = Serial.readStringUntil('\n');

    command.trim();

    if(command == "MOTOR_ON"){
      digitalWrite(RELAY,HIGH);
    }

    if(command == "MOTOR_OFF"){
      digitalWrite(RELAY,LOW);
    }

    if(command == "BUZZER_ON"){
      digitalWrite(BUZZER,HIGH);
    }

    if(command == "BUZZER_OFF"){
      digitalWrite(BUZZER,LOW);
    }
  }

  delay(1000);
}
