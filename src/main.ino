// Resumo prático
// Esse programa é útil para:

//   Contar eventos externos com precisão (como pulsos de um sensor);

//   Verificar se um botão foi pressionado várias vezes por segundo;

//   Praticar uso de interrupções + FreeRTOS no ESP32

#include <Arduino.h>

#define INPUT_PIN 19              // Pino de entrada
volatile uint32_t cpt = 0;       // Contador global
volatile uint32_t lastInterruptTime = 0; // Tempo do último pulso (em ms)
const uint32_t debounceDelay = 200;      // Delay mínimo para considerar pulso válido (em ms)

// Manipulador de interrupção com debounce
void IRAM_ATTR gpio_interrupt_handler() {
  uint32_t currentTime = millis();  // Pega tempo atual
  if (currentTime - lastInterruptTime > debounceDelay) {
    cpt++;                          // Incrementa contador
    lastInterruptTime = currentTime;
  }
}

// Tarefa FreeRTOS para exibir o contador a cada segundo
void vContadorTask(void *pvParameters) {
  for (;;) {
    Serial.printf("Counter = %lu\n", cpt);
    cpt = 0;
    vTaskDelay(pdMS_TO_TICKS(1000));  // Delay de 1 segundo
  }
}

void setup() {
  Serial.begin(115200);

  // Configura o pino como entrada com pull-up
  pinMode(INPUT_PIN, INPUT_PULLUP);

  // Anexa a interrupção no pino (borda de subida)
  attachInterrupt(digitalPinToInterrupt(INPUT_PIN), gpio_interrupt_handler, FALLING);

  // Cria a tarefa que exibe o contador
  xTaskCreatePinnedToCore(
    vContadorTask,        // Função da tarefa
    "ContadorTask",       // Nome da tarefa
    2048,                 // Tamanho da pilha
    NULL,                 // Parâmetro
    1,                    // Prioridade
    NULL,                 // Handle
    1                     // Núcleo onde rodar (0 ou 1)
  );
}

void loop() {
  // Nada necessário no loop
}