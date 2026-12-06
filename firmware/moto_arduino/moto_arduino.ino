#define motor 7

#include <RH_ASK.h>
#include <SPI.h>

RH_ASK driver; // Padrão: 2000 bps, RX pino 11, TX pino 12

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(motor, OUTPUT);
  if (!driver.init()){
    Serial.println("Falha ao iniciar o receptor");
  }
  pinMode(8, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  uint8_t buf[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t buflen = sizeof(buf);

  if (driver.recv((uint8_t *)&buf, &buflen)) { // Verifica se chegou pacote válido
    buf[buflen] = '\0'; // Finaliza a string corretamente
    Serial.print("Recebido: ");
    Serial.println((char*)buf);
    if (strcmp((char*)buf, "PARAR") == 0) {
       digitalWrite(motor, 1);
       delay(3000);
    }
  } else {
    Serial.println("Sinal nao recebido");
    digitalWrite(motor, 0);
  }
}
