#include <esp_now.h>
#include <WiFi.h>

#define LED_CONEXAO 5     // LED que indica se o MASTER está enviando pacotes
#define LED_ALERTA 18     // LED utilizado para indicar ALERTA (pisca rápido)

// Endereço MAC do MASTER (bloco "Adicionar MASTER" do fluxograma)
uint8_t masterAddress[] = {0x30, 0xC6, 0xF7, 0x29, 0x11, 0xE4};

// Tempo em que o último pacote foi recebido (mantém conexão ativa)
unsigned long lastPacket = 0;

// Indica se o alerta está ativo, conforme bloco "Mensagem de alerta?" do fluxograma
bool alertActive = false;

// Estrutura recebida via ESP-NOW
typedef struct {
  char msg[12];
} Message;

Message incoming;

// ======================================================================
// CALLBACK DE RECEBIMENTO
// (Representa o bloco "Dispara Callback (OnDataRecv)" do fluxograma)
// ======================================================================
void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len) {

  // Garante que o pacote realmente veio do MASTER correto
  if (memcmp(mac, masterAddress, 6) != 0) return;

  // Copia dados recebidos para estrutura interna
  memcpy(&incoming, data, sizeof(incoming));

  // Atualiza momento do último pacote recebido
  // ("Intervalo entre pacotes maior que 800ms?" no fluxograma)
  lastPacket = millis();

  // Verifica se a mensagem recebida é ALERTA
  if (strcmp(incoming.msg, "ALERTA") == 0) {
    alertActive = true;
  } else {
    alertActive = false;
  }
}

// ======================================================================
// SETUP DO SLAVE ("Configurar WiFi", "Inicializa ESP-NOW", "Registrar callback")
// ======================================================================
void setup() {
  Serial.begin(115200);

  pinMode(LED_CONEXAO, OUTPUT);
  pinMode(LED_ALERTA, OUTPUT);

  // Coloca ESP no modo estação
  WiFi.mode(WIFI_STA);

  // Inicializa ESP-NOW
  esp_now_init();

  // Registra callback de recebimento
  esp_now_register_recv_cb(OnDataRecv);

  // Adiciona MASTER como peer aceito
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, masterAddress, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("SLAVE pronto.");
}

// ======================================================================
// LOOP PRINCIPAL DO SLAVE (reflete o bloco "Loop (Slave)" do fluxograma)
// ======================================================================
void loop() {

  // Determina estado da conexão com base no tempo desde o último pacote
  if (millis() - lastPacket < 800) {

    // Conectado: LED de conexão aceso (fluxograma: "LED de conexão fica aceso")
    digitalWrite(LED_CONEXAO, HIGH);

  } else {

    // Desconectado: LED pisca (fluxograma: "LED de conexão começa a piscar")
    digitalWrite(LED_CONEXAO, millis() % 500 < 250 ? HIGH : LOW);
  }

  // Controle do LED de alerta conforme decisão "Mensagem de alerta?"
  if (alertActive) {

    // Pisca rapidamente enquanto alerta estiver ativo
    digitalWrite(LED_ALERTA, millis() % 300 < 150 ? HIGH : LOW);

  } else {

    // Sem alerta: LED apagado (fluxograma: "Apaga LED de alerta")
    digitalWrite(LED_ALERTA, LOW);
  }
}