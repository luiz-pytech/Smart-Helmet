
#include <WiFi.h>
#include <WebServer.h>

const char* SSID  = "Smart-Helmet";
const char* SENHA = "AlexLuizRafaela";           

const int PINO_RX = 4;    
const int PINO_TX = 5;

WebServer server(80);
char evento = 'N';        // N = nada, A = álcool, S = sono, Q = queda
String buffer = "";

void handleEvento() {
  server.send(200, "text/plain", String(evento));
  if (evento == 'A' || evento == 'S') {
    evento = 'N';
  }
}

void handleCancelar() {
  evento = 'N';
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);                       // monitor serial (USB)
  Serial1.begin(9600, SERIAL_8N1, PINO_RX, PINO_TX);  // Serial1 existe em todos os modelos de ESP32

  WiFi.softAP(SSID, SENHA);             
  Serial.print("Rede criada: ");
  Serial.println(SSID);
  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.softAPIP());            // 192.168.4.1

  server.on("/evento", handleEvento);
  server.on("/cancelar", handleCancelar);
  server.begin();
}

void loop() {
  server.handleClient();
  while (Serial1.available() || Serial.available()) {
    char c = Serial1.available() ? Serial1.read() : Serial.read();
    if (c == '\n') {
      buffer.trim();
      buffer.toUpperCase();
      if (buffer.length() > 0) {
        char letra = buffer.charAt(0);
        Serial.println("Recebido do Arduino: " + buffer);
        if (letra == 'Q') {
          evento = 'Q';                       // queda tem prioridade
        } else if ((letra == 'A' || letra == 'S') && evento != 'Q') {
          evento = letra;                     // não apaga uma queda pendente
        }
      }
      buffer = "";
    } else {
      buffer += c;
    }
  }
}