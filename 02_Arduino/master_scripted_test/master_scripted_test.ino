// Automated simulation test, motor enabled by slave_pi.
// Compatibility test only; final 100 kHz Wire master requirement remains open.
// Use slave_pi. LCD RW is hardwired to GND.
#include <stdio.h>
// Compatibility diagnostic: open-drain software I2C master, hardware Wire slave unchanged.
// Arduino UNO A4 SDA, A5 SCL; external 4.7k pull-ups required.
constexpr uint8_t SDA_PIN=A4,SCL_PIN=A5;
void low(uint8_t p){digitalWrite(p,LOW);pinMode(p,OUTPUT);}
void release(uint8_t p){pinMode(p,INPUT);}
void tick(){delayMicroseconds(15);}
bool raiseClock(){
 release(SCL_PIN);
 unsigned long start=micros();
 while(!digitalRead(SCL_PIN)){if(micros()-start>=20000UL)return false;}
 tick();return true;
}
bool startBus(){
 release(SDA_PIN); if(!raiseClock() || !digitalRead(SDA_PIN))return false;
 low(SDA_PIN);tick();low(SCL_PIN);tick();return true;
}
void stopBus(){
 low(SCL_PIN);low(SDA_PIN);tick();
 if(raiseClock()){release(SDA_PIN);tick();}
 else release(SDA_PIN);
}
bool writeByte(uint8_t b){
 for(uint8_t mask=128;mask;mask>>=1){
  if(b&mask)release(SDA_PIN);else low(SDA_PIN);
  tick();if(!raiseClock())return false;
  low(SCL_PIN);tick();
 }
 release(SDA_PIN);tick();if(!raiseClock())return false;
 bool ack=!digitalRead(SDA_PIN);low(SCL_PIN);tick();return ack;
}
bool readByte(uint8_t &b,bool ack){
 b=0;release(SDA_PIN);
 for(uint8_t i=0;i<8;i++){
  tick();if(!raiseClock())return false;
  b=(b<<1)|digitalRead(SDA_PIN);
  low(SCL_PIN);tick();
 }
 if(ack)low(SDA_PIN);else release(SDA_PIN);
 tick();if(!raiseClock())return false;
 low(SCL_PIN);tick();release(SDA_PIN);return true;
}

constexpr uint8_t RS=12, EN=11, POT=A0, DIR=2;
const uint8_t DATA[4]={10,9,8,7};
unsigned long last=0, epoch=0;
void nibble(uint8_t n) {
  for(uint8_t i=0;i<4;i++) digitalWrite(DATA[i],(n>>i)&1);
  digitalWrite(EN,HIGH); delayMicroseconds(2);
  digitalWrite(EN,LOW); delayMicroseconds(60);
}
void lcdByte(uint8_t b,bool data) {
  digitalWrite(RS,data?HIGH:LOW);
  nibble(b>>4); nibble(b&15);
  if(!data && (b==1 || b==2)) delay(2);
}
void command(uint8_t b){lcdByte(b,false);}
void line(uint8_t row,const char* s){
  command(row?0xC0:0x80);
  for(uint8_t i=0;i<16;i++){
    if(*s) lcdByte(*s++,true); else lcdByte(' ',true);
  }
}
void setup(){
  pinMode(POT,INPUT); pinMode(DIR,INPUT);
  pinMode(RS,OUTPUT); pinMode(EN,OUTPUT);
  for(uint8_t i=0;i<4;i++) pinMode(DATA[i],OUTPUT);
  digitalWrite(RS,LOW); digitalWrite(EN,LOW);
  delay(50); nibble(3); delay(5); nibble(3);
  delayMicroseconds(200); nibble(3); nibble(2);
  command(0x28); command(0x08); command(0x01);
  command(0x06); command(0x0C);
  Serial.begin(9600);
  release(SDA_PIN); release(SCL_PIN);
  Serial.println(F("GPIO scripted tracking and watchdog test"));
  Serial.println(F("ms,mode,sp,tx_result,status,pv,duty")); epoch=millis();
}
uint8_t checksum(const uint8_t* f){return f[0]^f[1]^f[2]^f[3];}
void loop(){
  unsigned long now=millis();
  if(now-last<100) return;
  last=now;
  unsigned long t=now-epoch;
  // Exact steps: 0, +150, +80, -100, 0; then watchdog tests.
  int16_t sp=t<2000?0:t<12000?150:t<20000?80:t<28000?-100:t<33000?0:100;
  bool silence=t>=41000 && t<43000;
  bool badChecksum=t>=48000 && t<50000;
  bool badLength=t>=55000 && t<57000;
  if(t>=62000)sp=0;
  uint16_t raw=static_cast<uint16_t>(sp);
  uint8_t cmd[5]={1,static_cast<uint8_t>(raw>>8),static_cast<uint8_t>(raw),1,0};
  cmd[4]=checksum(cmd);
  uint8_t tx=0;
  if(badChecksum)cmd[4]^=1;
  if(!silence){
    if(!startBus() || !writeByte(0x10)) tx=2;
    else for(uint8_t i=0;i<(badLength?4:5);i++){if(!writeByte(cmd[i])){tx=3;break;}}
    stopBus();
  } else tx=0; // reads continue, command writes intentionally suspended
  uint8_t f[5]={0};
  bool ok=false;
  uint8_t n=0,count=0;
  if(tx==0){
    delay(3);
    if(startBus() && writeByte(0x11)){
      while(n<5 && readByte(f[n],n<4)) ++n;
    }
    stopBus();
    count=n;
    ok=n==5 && checksum(f)==f[4] && (f[0]&0xF8)==0;
  }
  char buf[17];
  int16_t pv=static_cast<int16_t>((uint16_t(f[1])<<8)|f[2]);
  if(ok){
    snprintf(buf,sizeof(buf),"SP:%+d PV:%+d",sp,pv); line(0,buf);
    snprintf(buf,sizeof(buf),"D:%u I2C:%s",unsigned(f[3]),(f[0]&2)?"WD":"OK"); line(1,buf);
  }else{
    snprintf(buf,sizeof(buf),"SP:%+d PV:--",sp); line(0,buf);
    line(1,"I2C ERROR");
  }
  Serial.print(t);Serial.print(',');Serial.print(silence?1:badChecksum?2:badLength?3:0);Serial.print(',');
  Serial.print(sp); Serial.print(','); Serial.print(tx); Serial.print(',');
  if(ok){Serial.print(f[0]);Serial.print(',');Serial.print(pv);Serial.print(',');Serial.println(f[3]);}
  else {
    Serial.print(F("INVALID,n="));Serial.print(n);
    Serial.print(F(",count="));Serial.print(count);
    Serial.print(F(",raw="));
    for(uint8_t i=0;i<count;i++){if(f[i]<16)Serial.print('0');Serial.print(f[i],HEX);Serial.print(' ');}
    Serial.println();
  }
}
