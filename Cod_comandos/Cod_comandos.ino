#include "AdafruitIO_WiFi.h"


// 🔐 Credenciais Adafruit IO
#define IO_USERNAME  "PHB"
#define IO_KEY       "aio_ZVMd28JW7MNo5tzUB5cOOgOP1tL8"


// 📶 Credenciais Wi-Fi
#define WIFI_SSID    "painho38"
#define WIFI_PASS    "AIBPAII01"


// 🌐 Conexão Adafruit IO
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);
AdafruitIO_Feed *vazaoFeed = io.feed("vazao");
AdafruitIO_Feed *escritaFeed = io.feed("escrita");


// ⚙️ Configurações do sensor
constexpr int sensorPin = 27;
constexpr float fatorConversao = 7.5; // ajuste conforme seu sensor


volatile int pulsos = 0;
unsigned long tempoAnterior = 0;


char escrita[50] = "Texto inicial"; // Array com 50 caracteres




// 📟 Interrupção para contar pulsos
void IRAM_ATTR contarPulso() {
  pulsos++;
}


void setup() {
  Serial.begin(115200);
  pinMode(sensorPin, INPUT_PULLUP);
  attachInterrupt(sensorPin, contarPulso, RISING);




  io.connect();
  Serial.print("Conectando ao Adafruit IO");
  while(io.status() < AIO_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  strcpy(escrita, "Bem vindos ao VortexLab");


  Serial.println("\n✅ Conectado ao Adafruit IO!");
  Serial.println(escrita);
  escritaFeed->save(escrita);




}


void loop() {
  io.run();


  unsigned long tempoAtual = millis();
  if (tempoAtual - tempoAnterior >= 5000) { // a cada 10 segundos
    detachInterrupt(sensorPin);


    float vazao = pulsos / fatorConversao;
    Serial.printf("Vazão: %.2f L/min\n", vazao);


    vazaoFeed->save(vazao);




    pulsos = 0;
    tempoAnterior = tempoAtual;


    attachInterrupt(sensorPin, contarPulso, RISING);
  }
}
