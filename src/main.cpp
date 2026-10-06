#include <Arduino.h>

#define LED_PIN 2

const unsigned long BLINK_INTERVAL = 500;

unsigned long previousMillis = 0;
bool ledState = LOW;
uint32_t counter = 0;

void setup() {
    pinMode(LED_PIN, OUTPUT);

    Serial.begin(115200);
    delay(1000);

    Serial.println("\n==============================================");
    Serial.println("   ESP32 Lab: Teste de Logs e Blink de LED   ");
    Serial.println("==============================================\n");

    log_v("Log de Verbose: Informação detalhada/baixa relevância.");
    log_d("Log de Debug: Informação para depuração do sistema.");
    log_i("Log de Info: Sistema inicializado com sucesso no pino GPIO %d.", LED_PIN);
    log_w("Log de Warning: Este é um exemplo de aviso!");
    log_e("Log de Error: Este é um exemplo de erro simulação!");
}

void loop() {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= BLINK_INTERVAL) {
        previousMillis = currentMillis;

        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);

        counter++;

        Serial.print("[Arduino Serial] Ciclo do LED: ");
        Serial.print(counter);
        Serial.print(" | Estado atual: ");
        Serial.println(ledState ? "LIGADO" : "DESLIGADO");

        if (counter % 5 == 0) {
            log_i("Contador atingiu %u trocas de estado.", counter);
        }
    }
}