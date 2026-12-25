void setup() {
  pinMode(2,OUTPUT);
  pinMode(9,OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, INPUT);
  pinMode(10,OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, INPUT);
  pinMode(8, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(7,OUTPUT);
  pinMode(A0,INPUT);
  Serial.begin(9600);
}

byte b1=0x0;
byte b2=0x0;
byte floors[5]={0};
int dir=1;

void press(byte b1, byte b2){
  byte c=b1;
  for(int i=0;i<5;i++){
    floors[i]|=(c>>i)&1;
  }
  c=b2>>7;
  floors[0]|=(b2)&1;
  floors[4]|=c&1;
  int k=1;
  for(int i=1;i<6;i+=2){
    floors[k]|=(b2>>i)&1;
    floors[k]|=(b2>>i+1)&1;
    k++;
  }
}
void calm(float sec){
  unsigned long time=millis();
  while(millis()-time<sec*1000.0){
    b1=buttin();
    b2=buttout();
    press(b1,b2);
  }
}


byte buttout(){
  digitalWrite(4, LOW);
  delayMicroseconds(5);
  digitalWrite(4, HIGH);

  byte value = 0;

  for(int i=0;i<8;i++) {

    value <<= 1;

    if(digitalRead(6))
      value |= 1;

    digitalWrite(5, HIGH);
    delayMicroseconds(5);

    digitalWrite(5, LOW);
    delayMicroseconds(5);
  }

  return value;
}
byte buttin(){
  digitalWrite(11, LOW);
  delayMicroseconds(5);
  digitalWrite(11, HIGH);
  byte value = 0;
  for(int i=0;i<8;i++) {

    value <<= 1;

    if(digitalRead(13))
      value |= 1;

    digitalWrite(12, HIGH);
    delayMicroseconds(5);

    digitalWrite(12, LOW);
    delayMicroseconds(5);
  }
  return value;
}

void stay(int p1, int p2,int floors, float pwm){
  analogWrite(p1,pwm);
  analogWrite(p2,0);
  calm(floors);
}
int fl=1;
void led(int fl){
  if(fl>0){
    int A=fl&1;
    int B=(fl>>1)&1;
    digitalWrite(7,LOW);
    digitalWrite(2,LOW);
    if(A){
      PORTD|=(1<<PD3);
    }
    else{
      PORTD&=~(1<<PD3);
    }
    if(B){
      PORTB|=(1<<PB0);
    }
    else{
      PORTB&=~(1<<PB0);
    }
  }
  else{
    digitalWrite(7,HIGH);
    digitalWrite(2,HIGH);
  }
}
void open(){
  calm(2);
}
float sim(){
  int read=analogRead(A0);
  float V=read*5.0/1023.0;
  Serial.println(V);
  float load=(V-0.5)*200.0;
  return load/15;
}
void shift(int flor){
  int ch = flor-fl;
  float load=sim();
  Serial.println(load);
  float comp=load/19.5;
  Serial.println(comp);
  if(ch>0){
    analogWrite(10,255);
    analogWrite(9,0);
    calm(1+comp);
    Serial.println("staying");
    stay(10,9,ch,32+load);
    Serial.println("over");
    analogWrite(10,45+load);
    analogWrite(9,255);
  }
  else if(ch<0){
    analogWrite(10,0);
    analogWrite(9,255);
    calm(1+comp);
    stay(9,10,-ch,32+load);
    analogWrite(10,255);
    analogWrite(9,45+load);
  }
  calm(1+comp);
  analogWrite(10,0);
  analogWrite(9,0);
  open();
  fl=flor;
  floors[fl-1]=0;
  if(fl==5){
    dir=0;
  }
  else if(fl==1){
    dir=1;
  }
  led(fl-1);
}
void schedule(){
  if(dir){
    for(int i=fl-1;i<5;i++){
      if(floors[i]){
        shift(i+1);
        continue;
      }
      if(i==4){
        dir=0;
      }
    }
  }
  else{
    for(int i=fl-1;i>-1;i--){
      if(floors[i]){
        shift(i+1);
        continue;
      }
      if(i==0){
        dir=1;
      }
    }
  }
}
void loop() { 
  led(fl-1);
  b2=buttout();
  b1=buttin();
  press(b1,b2);
  schedule();
}