#include <esp_now.h>
#include <WiFi.h>

#define BUTTON_PIN     5
#define LED_CONEXAO   18

// Sensor HC-SR04 (fluxograma: leitura de sensores)
#define TRIG_PIN      21
#define ECHO_PIN      19
#define DIST_THRESHOLD 20   // distância limite para ALERTA (20cm)

// Endereço MAC do SLAVE (ligação inicial entre dispositivos)
uint8_t slaveAddress[] = {0x94, 0xB5, 0x55, 0xF8, 0xB5, 0x24};

// Marca quando o SLAVE enviaACK, usado para LED de conexão (parte do fluxograma)
unsigned long lastAck = 0;

// Estrutura da mensagem enviada ao SLAVE (ALERTA ou PING)
typedef struct {
  char msg[12];
} Message;

Message outgoing;

// =============================================================
// CALLBACK DO ENVIO (fluxograma: "dispara callback OnDataSent")
// Atualiza lastAck quando o SLAVE confirma recebimento.
// =============================================================
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {

  // Se o pacote foi recebido pelo SLAVE, o ACK é atualizado
  if (status == ESP_NOW_SEND_SUCCESS) {
    lastAck = millis();  // Sincroniza status de conexão
  }
}

// =============================================================
// FUNÇÃO DE MEDIÇÃO DO HC-SR04 (fluxograma: leitura de distância)
// =============================================================
long medirDistanciaCM() {

  // Pulso de trigger para iniciar a medição
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Mede o tempo de retorno da onda ultrassônica
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Se não houve leitura, retorna valor inválido
  if (duration == 0) return 999;

  // Conversão para distância em cm
  long distance = duration * 0.0343 / 2;
  return distance;
}

// =============================================================
// SETUP (fluxograma: configuração inicial MASTER)
// Configura WiFi em modo STA, inicializa ESP-NOW,
// registra callback e adiciona SLAVE como peer.
// =============================================================
void setup() {

  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_CONEXAO, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Parte do fluxograma: "Configura WiFi em modo WIFI_STA"
  WiFi.mode(WIFI_STA);

  // Inicializa protocolo ESP-NOW
  esp_now_init();

  // Registra callback do envio
  esp_now_register_send_cb(OnDataSent);

  // Adiciona SLAVE como destinatário fixo
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, slaveAddress, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("MASTER pronto.");
}

// =============================================================
// LOOP PRINCIPAL DO MASTER
// (fluxograma: leitura de sensores → decisão → envio ESP-NOW)
// =============================================================
void loop() {

  // Leitura do botão (fluxograma: "Ler botão")
  bool pressed = digitalRead(BUTTON_PIN) == LOW;

  // Leitura do sensor ultrassônico (fluxograma: "Ler HC-SR04")
  long distancia = medirDistanciaCM();

  // Verifica se a distância está abaixo do limite
  bool alertaSensor = distancia <= DIST_THRESHOLD;

  // Fluxograma: decisão "Botão pressionado OU distância < 20cm?"
  if (pressed || alertaSensor) {

    // Envia ALERTA ao SLAVE (fluxograma: enviar ALERTA via ESP-NOW)
    strcpy(outgoing.msg, "ALERTA");
    esp_now_send(slaveAddress, (uint8_t*)&outgoing, sizeof(outgoing));

    delay(150);  // tempo menor para ALERTA (ciclos mais rápidos)

  } else {

    // Fluxograma: enviar PING se nada estiver acontecendo
    strcpy(outgoing.msg, "PING");
    esp_now_send(slaveAddress, (uint8_t*)&outgoing, sizeof(outgoing));

    delay(300); // PING envia com intervalo maior
  }

  // =============================================================
  // LED DE CONEXÃO DO MASTER
  // (fluxograma: LED de conexão baseado no ACK vindo do SLAVE)
  // =============================================================
  if (millis() - lastAck < 800) {

    // Conectado (ACK recente)
    digitalWrite(LED_CONEXAO, HIGH);

  } else {

    // Desconectado (sem resposta do SLAVE)
    digitalWrite(LED_CONEXAO, millis() % 500 < 250 ? HIGH : LOW);
  }

  // Debug opcional da distância medida
  Serial.print("Distância: ");
  Serial.print(distancia);
  Serial.println(" cm");
}