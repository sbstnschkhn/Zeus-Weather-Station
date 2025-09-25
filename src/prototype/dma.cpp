/*Samples ADC0 (GPIO26) in bursts via DMA into a ring buffer, using a repeating timer
to schedule bursts and a DMA IRQ to mark completion.*/

#include "dma.h"

static repeating_timer_t sampleTimer;

uint16_t allSamples[TOTAL_SAMPLES];

static volatile uint8_t  s_burstCount  = 0;
static volatile bool     s_burstBusy   = false;
static volatile bool     s_minuteReady = false;

static int dmaChan;
static dma_channel_config dmaCfg;

// Forward (internal)
static void startBurst(uint8_t index);

// DMA IRQ handler: ends current burst, stops ADC, and flags minute completion on last burst.
static void __isr dma_irq_handler() {
  dma_hw->ints0 = 1u << dmaChan;
  adc_run(false);
  s_burstBusy = false;
  if (s_burstCount == BURSTS_PER_MINUTE) {
    s_minuteReady = true;
  }
}

// Repeating timer callback: schedules the next DMA burst; stops when all bursts are launched.
static bool timerCallback(repeating_timer_t *t) {
  if (s_minuteReady) return false;
  if (s_burstBusy) return true;
  if (s_burstCount >= BURSTS_PER_MINUTE) return false;

  startBurst(s_burstCount);
  s_burstCount++;

  if (s_burstCount == BURSTS_PER_MINUTE) {
    cancel_repeating_timer(t); // last burst launched
  }
  return true;
}

// Initializes ADC, DMA channel/config, and IRQ; does not start sampling.
void dmaSetup() {
  adc_init();
  adc_gpio_init(PIN_ADC0);
  adc_select_input(ADC_CHANNEL);

  adc_fifo_setup(
    true,  // FIFO
    true,  // DMA req
    1,     // DREQ threshold
    false, // no ERR
    false  // 12 bits
  );
  adc_run(false);

  dmaChan = dma_claim_unused_channel(true);
  dmaCfg = dma_channel_get_default_config(dmaChan);
  channel_config_set_transfer_data_size(&dmaCfg, DMA_SIZE_16);
  channel_config_set_read_increment(&dmaCfg, false);
  channel_config_set_write_increment(&dmaCfg, true);
  channel_config_set_dreq(&dmaCfg, DREQ_ADC);

  dma_channel_set_irq0_enabled(dmaChan, true);
  irq_set_exclusive_handler(DMA_IRQ_0, dma_irq_handler);
  irq_set_enabled(DMA_IRQ_0, true);
}

// Starts a DMA burst at index, capturing SAMPLES_PER_BURST ADC samples into allSamples.
static void startBurst(uint8_t index) {
  if (s_burstBusy) return;
  if (index >= BURSTS_PER_MINUTE) return;

  while (adc_fifo_get_level()) (void)adc_fifo_get();

  uint16_t *dest = &allSamples[index * SAMPLES_PER_BURST];

  dma_channel_configure(
    dmaChan,
    &dmaCfg,
    dest,
    &adc_hw->fifo,
    SAMPLES_PER_BURST,
    true
  );

  s_burstBusy = true;
  adc_run(true); // rapid fill
}

// Resets state and starts the repeating timer to launch bursts for one minute cycle.
void startMinuteCycle() {
  s_burstCount   = 0;
  s_burstBusy    = false;
  s_minuteReady  = false;
  add_repeating_timer_ms(-BURST_INTERVAL_MS, timerCallback, nullptr, &sampleTimer);
}

// Returns true when all bursts of the current cycle have completed.
bool minuteReady() {
  return s_minuteReady;
}

// Returns true while a DMA burst is in progress.
bool burstActive() {
  return s_burstBusy;
}

// Stops the repeating timer and halts the ADC.
void stopSampling() {
  cancel_repeating_timer(&sampleTimer);
  adc_run(false);
}
