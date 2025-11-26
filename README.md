# Projeto IoT ESP32 — Comunicação ESP‑NOW (Master/Slave)

Este repositório contém um exemplo completo de comunicação entre dois ESP32 usando ESP‑NOW:
- MASTER lê um botão e um sensor ultrassônico HC‑SR04. Se houver alerta (botão pressionado ou distância abaixo do limite), envia "ALERTA"; caso contrário, envia "PING" periódicos.
- SLAVE recebe as mensagens e aciona LEDs: um LED indica status de conexão (recebendo pacotes) e outro LED indica estado de alerta.

## Visão geral

- Protocolo: ESP‑NOW (WiFi em modo estação — `WIFI_STA`)
- Papel dos dispositivos: `Mestre.ino` (MASTER) e `Servo.ino` (SLAVE)
- Critério de alerta: distância menor ou igual a 20 cm (ajustável em `DIST_THRESHOLD`)

## Hardware e ligações

### MASTER (`Mestre.ino`)
- Botão: GPIO 5 (`BUTTON_PIN`, com `INPUT_PULLUP`)
- LED de conexão: GPIO 18 (`LED_CONEXAO`)
- HC‑SR04:
  - TRIG: GPIO 21 (`TRIG_PIN`)
  - ECHO: GPIO 19 (`ECHO_PIN`)

### SLAVE (`Servo.ino`)
- LED de conexão: GPIO 5 (`LED_CONEXAO`)
- LED de alerta: GPIO 18 (`LED_ALERTA`)

Observações:
- Ajuste os pinos conforme seu hardware, se necessário.
- Garanta GND comum entre os sensores/LEDs e os ESP32.
- O `ECHO` do HC‑SR04 opera em 5V nos modelos padrão; use um divisor de tensão para proteger o GPIO do ESP32 (3.3V) se seu módulo não for compatível com 3.3V.

## Endereços MAC

Cada lado precisa conhecer o MAC do outro:
- Em `Mestre.ino`, atualize `slaveAddress[]` com o MAC do SLAVE.
- Em `Servo.ino`, atualize `masterAddress[]` com o MAC do MASTER.

Como descobrir o MAC de cada ESP32 (Arduino IDE):
1. Abra um novo sketch e rode:
   ```cpp
   #include <WiFi.h>
   void setup(){ Serial.begin(115200); WiFi.mode(WIFI_STA); Serial.println(WiFi.macAddress()); }
   void loop(){}
   ```
2. Confira o MAC no Monitor Serial e copie para o respectivo arquivo.

## Como compilar e carregar

1. Arduino IDE (ou Arduino CLI) com suporte a ESP32 instalado (Core oficial do ESP32).
2. Selecione a placa: "ESP32 Dev Module" (ou a correspondente ao seu hardware).
3. Abra e carregue `Mestre.ino` no ESP32 que será o MASTER.
4. Abra e carregue `Servo.ino` no ESP32 que será o SLAVE.
5. Abra o Monitor Serial (115200) para acompanhar logs.

Bibliotecas:
- As bibliotecas `WiFi.h` e `esp_now.h` fazem parte do core do ESP32; não é necessário instalar nada adicional.

## Estrutura do repositório

- `Mestre.ino` — Lógica do MASTER (leitura do botão e do HC‑SR04, decisão e envio ESP‑NOW)
- `Servo.ino` — Lógica do SLAVE (recebimento ESP‑NOW e acionamento dos LEDs)
- `Fluxograma/` — Imagens dos fluxogramas do funcionamento

## Fluxogramas

Abaixo, os fluxogramas que representam o comportamento do sistema:

![Fluxograma 0](Fluxograma/0.jpeg)

![Fluxograma 1](Fluxograma/1.jpeg)

![Fluxograma 2.0](Fluxograma/2.0.jpeg)

![Fluxograma 2.1](Fluxograma/2.1.jpeg)

![Fluxograma 2.2](Fluxograma/2.2.jpeg)

![Fluxograma 2.3](Fluxograma/2.3.jpeg)

## Parâmetros e ajustes

- Limite de distância: ajuste `DIST_THRESHOLD` em `Mestre.ino` (padrão: 20 cm).
- Intervalos de envio: `ALERTA` usa `delay(150)` e `PING` usa `delay(300)`; ajuste para responder mais rápido ou economizar energia.
- Janela de conexão: LEDs de conexão consideram "conectado" se o último pacote foi visto nos últimos ~800 ms.

## Dicas de teste

- Teste primeiro o SLAVE (observe o LED de conexão piscando enquanto não recebe pacotes).
- Após carregar o MASTER, verifique se o LED de conexão do SLAVE fica aceso (recebendo pacotes).
- Aproxime um objeto do HC‑SR04 (< 20 cm) ou pressione o botão no MASTER para ativar o alerta; o LED de alerta no SLAVE deve piscar rapidamente.

## Licença

Este projeto é disponibilizado para uso educacional. Adapte livremente conforme sua necessidade.
