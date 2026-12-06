// Phase 05: P/PI velocity control, 50 ms sampling, conditional integration.
// Master: master_i2c_gpio_integration.ino
#include <Wire.h>
#include <util/atomic.h>
constexpr uint8_t ENA=9, IN1=7, IN2=8, ENC_A=2, ENC_B=3;
constexpr int16_t CPR=400; // 100 PPR x4; verify against motor model
volatile int32_t edges=0;
volatile uint8_t prev=0, pending[5], reply[5]={2,0,0,0,2};
volatile bool ready=false;
const int8_t transitions[16]={0,1,-1,0,-1,0,0,1,1,0,0,-1,0,-1,1,0};
int16_t sp=0,pv=0;
uint8_t duty=0,flags=0;
bool fault=true;
unsigned long lastValid=0,lastSample=0;
int8_t direction=0;
// Initial tuning trial, based on measured high-duty slope ~1.36 RPM/PWM.
constexpr float KP=0.75f, KI=4.0f; // set KI=0 for P-only trial
float integral=0;
bool saturated=false;
int16_t previousSP=0;
void encoder(){
 uint8_t state=(PIND>>2)&3;
 edges+=transitions[(prev<<2)|state]; prev=state;
}
void receiveFrame(int n){
 if(n!=5){while(Wire.available())Wire.read();return;}
 uint8_t f[5],i=0;
 while(Wire.available()&&i<5)f[i++]=Wire.read();
 if(i!=5)return;
 for(i=0;i<5;i++)pending[i]=f[i]; ready=true;
}
void requestFrame(){uint8_t f[5];for(uint8_t i=0;i<5;i++)f[i]=reply[i];Wire.write(f,5);}
void drive(int16_t u){
 int8_t d=(u>0)-(u<0);
 if(d!=direction){
  analogWrite(ENA,0);
  digitalWrite(IN1,LOW);digitalWrite(IN2,LOW);
  direction=d;
  digitalWrite(IN1,d>0);digitalWrite(IN2,d<0);
 }
 duty=abs(u);analogWrite(ENA,duty);
}
void publish(){
 uint8_t status=(duty?1:0)|(fault?2:0)|(saturated?4:0);
 uint16_t raw=(uint16_t)pv;
 uint8_t f[5]={status,(uint8_t)(raw>>8),(uint8_t)raw,duty,0};
 f[4]=f[0]^f[1]^f[2]^f[3];
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){for(uint8_t i=0;i<5;i++)reply[i]=f[i];}
}
void setup(){
 pinMode(ENA,OUTPUT);pinMode(IN1,OUTPUT);pinMode(IN2,OUTPUT);drive(0);
 pinMode(ENC_A,INPUT_PULLUP);pinMode(ENC_B,INPUT_PULLUP);
 prev=(PIND>>2)&3;
 attachInterrupt(digitalPinToInterrupt(ENC_A),encoder,CHANGE);
 attachInterrupt(digitalPinToInterrupt(ENC_B),encoder,CHANGE);
 Serial.begin(9600);Wire.begin(0x08);Wire.onReceive(receiveFrame);Wire.onRequest(requestFrame);
 lastSample=millis();Serial.println(F("ms,SP,PV,duty,edges,fault"));
}
void loop(){
 uint8_t f[5];bool have;
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){have=ready;if(have){for(uint8_t i=0;i<5;i++)f[i]=pending[i];ready=false;}}
 unsigned long now=millis();
 if(have && f[0]==1 && !(f[3]&0xFC) && (f[0]^f[1]^f[2]^f[3])==f[4]){
  sp=constrain((int16_t)((uint16_t(f[1])<<8)|f[2]),-250,250);
  flags=f[3];lastValid=now;fault=false;
  if((flags&2) || (sp>0 && previousSP<0) || (sp<0 && previousSP>0)) integral=0;
  previousSP=sp;
 }
 if(!fault && now-lastValid>=500){fault=true;Serial.println(F("WATCHDOG"));}
 bool active=!fault&&(flags&1)&&sp!=0;
 if(!active){integral=0;saturated=false;drive(0);}
 if(now-lastSample>=50){
  unsigned long dt=now-lastSample;lastSample=now;
  int32_t delta;ATOMIC_BLOCK(ATOMIC_RESTORESTATE){delta=edges;edges=0;}
  pv=(int16_t)(delta*60000L/(CPR*(long)dt));
  if(active){
   float e=(float)sp-pv;
   float candidate=constrain(integral+KI*e*(dt/1000.0f),-255.0f,255.0f);
   float trial=KP*e+candidate;
   if((trial<=255 && trial>=-255) || (trial>255 && e<0) || (trial<-255 && e>0)) integral=candidate;
   float raw=KP*e+integral;
   saturated=raw>=255 || raw<=-255;
   float bounded=constrain(raw,-255.0f,255.0f);
   drive((int16_t)(bounded+(bounded>=0?0.5f:-0.5f)));
  }
  Serial.print(now);Serial.print(',');Serial.print(sp);Serial.print(',');Serial.print(pv);Serial.print(',');Serial.print(duty);Serial.print(',');Serial.print(delta);Serial.print(',');Serial.println(fault);
 }
 publish();
}
