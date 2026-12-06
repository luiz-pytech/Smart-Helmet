#define senF    A0
#define senpEsq 2
#define senpDir 4
#define buz		5
#define senGas  A1

#include <RH_ASK.h>
#include <SPI.h> 
#include <SoftwareSerial.h>

// Serial communication with ESP32
SoftwareSerial esp(6, 7);   
unsigned long ultimaQueda = 0, ultimoAlcool = 0, ultimoSono = 0;

RH_ASK driver; // Padrão: 2000 bps, RX pino 11, TX pino 12

unsigned long start = millis(); 

int count = 0;
short sleepTime = 0;

void setup(void) {
  esp.begin(9600); 
  Serial.begin(9600);
  if (!driver.init()){
    Serial.println("Falha ao iniciar o transmissor");
  }
  
  pinMode(senF,    INPUT);
  pinMode(senpDir, INPUT);
  pinMode(senpEsq, INPUT);
  pinMode(senGas,  INPUT);
  
  pinMode(buz, 	   OUTPUT);
}

void loop(void) {
  
  Serial.println(analogRead(senGas));
  
  // Check if the driver fell on the road
  if (analogRead(senF) > 200) {
      if (ultimaQueda == 0 || millis() - ultimaQueda > 5000) {
          esp.println("Q");
          ultimaQueda = millis();
      }
    stopMotor();
  }
  
  // check if the driver is drunk
  if (analogRead(senGas) > 700) {
    esp.println("A");
    stopMotor();
  }
  
  // Check if driver closed eyes for more than 3 seconds
  if (digitalRead(senpEsq) == 0 && digitalRead(senpDir) == 0) {
    tone(buz, 200);

  	unsigned long actual = millis();
    // get the time delta
    count = actual - start;
    
    // verify if time delta is bigger than 1 second
    if (count >= 1000) {
      start = actual;
      
      // add 1 second to sleep time var
      clockTick();
      Serial.println(sleepTime);

      // if driver sleeps more than 3 seconds, wake him up
      if (sleepTime >= 3) {
      	// wake up driver
        tone(buz, 1000);
        if (ultimoSono == 0 || millis() - ultimoSono > 5000) {
            esp.println("S");
            ultimoSono = millis();
        }
        stopMotor();
        
      }
    }
  } else {
  sleepTime = 0;
  start = millis();
  noTone(buz);
  }
}


void clockTick(void) {
  	++sleepTime;
}

void stopMotor(void) {
  const char *mensagem = "PARAR";
  driver.send((uint8_t *)mensagem, strlen(mensagem));
  driver.waitPacketSent();
  delay(10);

  Serial.println("Sinal de parada enviado");
}