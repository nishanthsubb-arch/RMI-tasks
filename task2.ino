float dist(int p1, int p2){
  digitalWrite(p1,LOW);
  delayMicroseconds(2);
  digitalWrite(p1,HIGH);
  delayMicroseconds(10);
  digitalWrite(p1,LOW);
  return 0.0001715*pulseIn(p2, HIGH);
}

void setup() {
  pinMode(9,OUTPUT);
  pinMode(3,OUTPUT);
  pinMode(8,OUTPUT);
  pinMode(9,INPUT);
  Serial.begin(9600);
}
float prerror=0;
float I=0;
float output;
void PID(float error){
  I+=error;
  float D=error-prerror;
  output= 30*error + 0.5*I + 10*D;
  int pwm = constrain(abs(-output), 0, 255);

  if(output<0){
    analogWrite(9,pwm);
  }
  else{
    analogWrite(9,0);
  }
  Serial.println(error);
  prerror=error;
}
//0.04 9.29
void loop() {
  float level=dist(8,10);
  float error=level-7;
  PID(error);
  
}
