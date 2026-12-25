
void setup() {
  pinMode(A1,INPUT);
  pinMode(A0,INPUT);
  pinMode(7,OUTPUT);
  DDRB |= (1 << PD7) | (1 << PD6); 
  pinMode(10,OUTPUT);
  pinMode(A5,INPUT);
  Serial.begin(9600);
}
double I=0;
double prerror=0;
double output;
int state=0;
void Terminal(float pos, float angle, float error, float output) {
  for(int i=0;i<11;i++){
    Serial.println();
  }
  Serial.print("position: ");
  Serial.println(pos);
  Serial.print("sun angle: ");
  Serial.println(angle);
  Serial.print("error: ");
  Serial.println(error);
  Serial.print("output: ");
  Serial.println(output);
}
void led(float error){
  if(error<5 && error>-5){
    state=3;
  }
  else if(error<10 && error>-10){
    state=2;
  }
  else if(error<15 && error>-15){
    state=1;
  }
  else{
    state=0;
  }
  int A=state&1;
  int B=(state>>1)&1;
  
  if(A){
    PORTD|=(1<<PD7);
  }
  else{
    PORTD&=~(1<<PD7);
  }
  if(B){
    PORTD|=(1<<PD6);
  }
  else{
    PORTD&=~(1<<PD6);
  }
}
void PID(float error){
  I+=error;
  double D=error-prerror;
  output= 4*error + 0.01*I + 1.5*D;
  int pwm = constrain(abs(output), 0, 255);

  if(output>0){
    analogWrite(9,pwm);
    analogWrite(10,0);
  }
  else{
    analogWrite(10,pwm);
    analogWrite(9,0);
  }
  prerror=error;
}
double angler(){
  int a=analogRead(A1);
  int b=analogRead(A0);
  double v1=(50.0-map(a,10,975,1,48))/10.0;
  double i1=map(a,10,975,0,476)*0.00000001;
  double r1=10000*(v1/(5-v1));
  double v2=(50.0-map(b,10,975,1,48))/10.0;
  double i2=map(b,10,975,0,476)*0.00000001;
  double r2=10000*(v2/(5-v2));
  double angle;
  angle=(76*(r1-r2)*10000)/((2*r1*r2)+(r1+r2)*10000);
  return angle;
}
int c4=0;
int c1=0;
int c2=0;
int c3=0;
double error;
double pos;
double angle;
void loop() {
  int now=millis();
  if(now-c1>=50){
    double angle=angler();
    float f=analogRead(A5);
    double pos=-(map(f,0,1023,-700,700))/10.0;
    error=pos - angle;
    c1=now;
  }
  if(now-c2>=10){
    PID(error);
    c2=now;
  }
  if(now-c3>=250){
    led(error);
    c3=now;
  }
  if(now-c4>=1000){
    Terminal(pos,angle,error,output);
    c4=now;
  }
}
