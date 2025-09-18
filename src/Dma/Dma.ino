#include <Arduino.h>
#include "hardware/dma.h"
#include "IR.h"

#define irPin 16
#define ledPin 14

#define BUF_SIZE 64 
#define DMA_CH 0

bool ledState = LOW; // Initialer Zustand der LED, üblich für digitale Pins
uint32_t src_buf[BUF_SIZE];
uint32_t dst_buf[BUF_SIZE];
volatile bool dma_done = false;

void irq_dma() {
// Interrupt-Flag löschen
dma_hw->ints0 = 1u << DMA_CH;
dma_done = true;
}

void init_dma(){
  int ch = 0;
  dma_channel_claim(ch);
  dma_channel_config cfg = dma_channel_get_default_config(ch);
  channel_config_set_transfer_data_size(&cfg, DMA_SIZE_32);
  channel_config_set_read_increment (&cfg, false);
  channel_config_set_write_increment(&cfg, true);
  dma_channel_configure(
  ch, // Kanal
  &cfg, // Config
  dst_buf, // Zieladresse
  (const volatile void *)&sio_hw->gpio_in, // Quelladresse
  1, // Anzahl Elemente
  false // noch nicht starten
  );

  dma_channel_set_irq0_enabled(ch, true);
  irq_set_exclusive_handler(DMA_IRQ_0, irq_dma);
  irq_set_enabled(DMA_IRQ_0, true);

  dma_channel_start(ch);
  Serial.println("DMA-Transfer gestartet");
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  IR_Init(irPin);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState); // Setze den initialen Zustand
  init_dma();


}



void loop() {
  if(flagCode){
    int irValue = IR_Decode(flagCode);
    Serial.println(irValue, HEX);
    IR_Release();
    flagCode = 0;
  }

  if (dma_done) {
  Serial.println("DMA-Transfer abgeschlossen:");
  for (int i = 0; i < BUF_SIZE; i++) {
  Serial.print(dst_buf[i]);
  Serial.print(' ');
  }
  Serial.println();
  dma_done = false;

  }
}

//uint32_t pin16_state = (*gpio_in >> 16) & 1
