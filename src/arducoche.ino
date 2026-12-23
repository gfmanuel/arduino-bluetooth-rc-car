#include <SoftwareSerial.h>

SoftwareSerial mySerial(10, 11); // RX, TX

const int IN1 = 2;  
const int IN2 = 3;  
const int IN3 = 5;  
const int IN4 = 6; 
const int la1 = 8;
const int la2 = 7;
const int lr =12;
const int bocina =9;
const int Trigger = 4;
const int Echo = 13;
long t;
long d;
bool sensorActivo = false;
unsigned long sensorActivoTiempo=0;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(la1,OUTPUT);
  pinMode(la2,OUTPUT);
  pinMode(lr,OUTPUT);
  pinMode(bocina,OUTPUT);
  pinMode(Trigger, OUTPUT);
  pinMode(Echo, INPUT);
  // los motores apagados
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  digitalWrite(la1 , LOW);
  digitalWrite(la2 , LOW);
  digitalWrite(lr , LOW);
  analogWrite(bocina , LOW);
  digitalWrite(Trigger, LOW);
}

void loop() { 
  if (mySerial.available()) {
    char toSend = (char)mySerial.read();
    Serial.println(toSend);

    if (toSend == 'B') {
      // Avanzar
      digitalWrite(IN1, LOW); 
      digitalWrite(IN2, HIGH);   
      digitalWrite(IN3, LOW); 
      digitalWrite(IN4, HIGH);   
    } else if (toSend == 'R') {
      // girar derecha
      digitalWrite(IN1, HIGH); 
      digitalWrite(IN2, LOW); 
      digitalWrite(IN3, LOW); 
      digitalWrite(IN4, HIGH); 
    } else if (toSend == 'F') {
      // Retroceder
      digitalWrite(IN1, HIGH); 
      digitalWrite(IN2, LOW);     
      digitalWrite(IN3, HIGH); 
      digitalWrite(IN4, LOW); 
    } else if (toSend == 'L') {
      // girar izquierda
      digitalWrite(IN1, LOW); 
      digitalWrite(IN2, HIGH); 
      digitalWrite(IN3, HIGH); 
      digitalWrite(IN4, LOW);    
    } else if (toSend == 'S') {
      // Detener
      digitalWrite(IN1, LOW); 
      digitalWrite(IN2, LOW); 
      digitalWrite(IN3, LOW); 
      digitalWrite(IN4, LOW);  
    }else if (toSend == 'M') {
      //encendido
      digitalWrite(la1, HIGH);   
      digitalWrite(la2, HIGH);   
    } else if (toSend == 'm') {
      //apagado
      digitalWrite(la1, LOW);  
      digitalWrite(la2, LOW);
    }else if (toSend == 'N') {
      //encendido
      digitalWrite(lr, HIGH);   
    } else if (toSend == 'n') {
      //apagado
      digitalWrite(lr, LOW);  
    } else if (toSend == 'X') {
      //encendido
      analogWrite(bocina, 10);
      delay(100);
      digitalWrite(bocina, 0);   
    } else if(toSend == 'Y'){
      sensorActivo = true;
      sensorActivoTiempo = millis();
    }
     
      
  }

  if(sensorActivo){
    if(millis() - sensorActivoTiempo >= 30000){
      sensorActivo = false;
      analogWrite(bocina, 0);
    }else{
      medirDistancia();
    }
  }
}

void medirDistancia(){
  digitalWrite(Trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(Trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trigger, LOW);

  t = pulseIn(Echo, HIGH);
  d = t/59;

  Serial.print("Distancia: ");
  Serial.print(d);
  Serial.print(" cm");

  if(d > 0 && d < 5) {
    analogWrite(bocina, 50);
    delay(100);
    analogWrite(bocina, 0);
  }else{
    analogWrite(bocina, 0);
  }
}
