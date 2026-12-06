# Capacete Inteligente para Motociclistas

Protótipo de capacete que detecta álcool, sonolência e impacto: avisa a moto por rádio para parar o motor e avisa o celular por Wi-Fi em caso de queda.

Trabalho da Unidade 3 de **DCA3706 · Sistemas Embarcados** UFRN

**Equipe:** Alex do Vale Bezerra · Luiz Felipe de Souza Silva · Rafaela Ribeiro Marques dos Santos



## Arquitetura

![Diagrama de blocos](docs/diagrama_capacete_g6.png)

| Placa | Função |
| --- | --- |
| Arduino Uno do capacete | Lê os sensores e decide. Manda `PARAR` à moto pelo rádio. |
| Arduino Uno da moto | Recebe `PARAR` pelo rádio e aciona o módulo relé por 3 s, desligando o motor DC. |
| ESP32-C3 (no capacete) | Cria a rede Wi-Fi `Smart-Helmet` e entrega os eventos ao aplicativo por HTTP. E liga serialmente com o arduino do capacete|
| App (MIT App Inventor) | Consulta o ESP32 a cada 1 s. Em caso de queda, toca um alarme, conta 15 s e envia SMS com a localização se o piloto não cancelar. (enviar a localização não foi implementado) |

![Montagem em bancada](docs/bancada_real.jpg)

## Ligações

### Arduino do capacete (`firmware/capacete_arduino`)

| Pino | Componente |
| --- | --- |
| A0 | Sensor de pressão (impacto) |
| A1 | MQ-3 (álcool) |
| D2 | Sensor IR esquerdo |
| D4 | Sensor IR direito |
| D5 | Buzzer |
| D12 | Transmissor RF 433 MHz (DATA) |

### Arduino da moto (`firmware/moto_arduino`)

| Pino | Componente |
| --- | --- |
| D7 | Módulo relé (motor DC) |
| D11 | Receptor RF 433 MHz (DATA) |

O motor DC é alimentado por uma bateria de 9 V através do relé.

### ESP32-C3 (`firmware/esp32_capacete`)

| Pino | Função |
| --- | --- |
| GPIO4 | RX da serial (ligação com o Arduino do capacete em integração) |

Na ligação com o Arduino, o TX de 5 V do Arduino deve passar por um divisor de tensão (1 kΩ + 2 kΩ) antes do GPIO4, porque o ESP32-C3 trabalha em 3,3 V, e os GNDs devem ser comuns.

## Lógica

| Condição | Limiar | Ação |
| --- | --- | --- |
| Álcool | MQ-3 > 700 (ADC) | Rádio: `PARAR`, motor bloqueado |
| Sono | Os dois IR indicam olho fechado por mais de 3 s | Buzzer + rádio: `PARAR` |
| Impacto | Pressão > 200 (ADC) | Rádio: `PARAR` |

A cada `PARAR` recebido, o Arduino da moto mantém o motor desligado por 3 s.

O aviso de impacto ao app, pela serial até o ESP32, está em integração.

## Comunicação

| Enlace | Meio | Formato |
| --- | --- | --- |
| Capacete → moto | Rádio 433 MHz, ASK, 2000 bps (RadioHead `RH_ASK`) | Texto `PARAR` |
| Capacete → ESP32 | UART 9600 bps 8N1 (em integração) | Uma letra por linha: `Q` = impacto |
| App ↔ ESP32 | Wi-Fi, ESP32 como ponto de acesso (`192.168.4.1`) | `GET /evento` → `N` ou `Q`; `GET /cancelar` limpa a queda |

## Como rodar

1. **Arduino IDE** com:
   - a biblioteca **RadioHead** (Mike McCauley), pelo Gerenciador de Bibliotecas;
   - o pacote de placas **esp32 by Espressif Systems**, versão 3.3.12.
2. **Arduinos:** grave `capacete_arduino` e `moto_arduino`, com a placa *Arduino Uno*.
3. **ESP32-C3:** grave `esp32_capacete` com a placa *ESP32C3 Dev Module* e *USB CDC On Boot* em *Enabled*. O Monitor Serial (115200) deve mostrar `IP do ESP32: 192.168.4.1`.
4. **App:** importe `app/CapaceteG6_v2.aia` no MIT App Inventor, gere o APK e instale-o, aceitando as permissões de SMS e de localização.
5. **Celular:** conecte-se à rede `Smart-Helmet` e desligue os dados móveis. No app, digite o IP `192.168.4.1` e o telefone do contato, e toque em *Iniciar monitoramento*.

**Teste do ESP32 e do app sem o Arduino:** no Monitor Serial do ESP32, com *Nova linha* selecionado, digite `Q`. O app deve iniciar a contagem.

## Limitações

- O MQ-3 reage a outros vapores (perfume, álcool em gel) e não mede álcool no sangue.
- Os sensores IR dependem do alinhamento com os olhos e da luz ambiente.
- O sensor de pressão não distingue uma queda de uma pancada.
- Desligar o motor com a moto em movimento é uma demonstração de bancada, não uma intervenção segura numa moto real.
- O rádio de 433 MHz transmite num só sentido e não confirma o recebimento.
- O envio da localização por SMS ainda não foi implementado.

## Estrutura

```
firmware/
  capacete_arduino/   Arduino Uno do capacete
  moto_arduino/       Arduino Uno da moto
  esp32_capacete/     ESP32-C3
app/                  Projeto do MIT App Inventor (.aia)
docs/                 Diagrama e foto da montagem
```
