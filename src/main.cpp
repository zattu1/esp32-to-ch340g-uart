#include <Arduino.h>
#include <driver/uart.h>

namespace {
constexpr uint32_t kLogBaudRate = 115200;
constexpr uint32_t kUartBaudRate = 115200;
constexpr int kUartRxPin = 18;
constexpr int kUartTxPin = 17;
constexpr uint32_t kHeartbeatIntervalMs = 1000;
constexpr uart_port_t kUartPort = UART_NUM_1;

void sendHeartbeat() {
  static uint32_t lastSentMs = 0;
  const uint32_t now = millis();

  if (now - lastSentMs < kHeartbeatIntervalMs) {
    return;
  }

  lastSentMs = now;
  Serial.printf("USB heartbeat %lu ms\n", now);
  char message[48];
  const int length = snprintf(message, sizeof(message), "UART1 TX test %lu ms\r\n", now);
  uart_write_bytes(kUartPort, message, length);
  uart_wait_tx_done(kUartPort, pdMS_TO_TICKS(100));
}
}  // namespace

void setup() {
  Serial.begin(kLogBaudRate);

  const uint32_t waitStart = millis();
  while (!Serial && millis() - waitStart < 3000) {
    delay(10);
  }

  const uart_config_t uartConfig = {
      .baud_rate = static_cast<int>(kUartBaudRate),
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .rx_flow_ctrl_thresh = 0,
      .source_clk = UART_SCLK_DEFAULT,
      .flags = 0,
  };

  uart_driver_install(kUartPort, 256, 0, 0, nullptr, 0);
  uart_param_config(kUartPort, &uartConfig);
  uart_set_pin(kUartPort, kUartTxPin, kUartRxPin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

  Serial.println();
  Serial.println("UART TX test started with IDF driver.");
  Serial.printf("UART1 RX=%d TX=%d at %lu baud.\n",
                kUartRxPin,
                kUartTxPin,
                kUartBaudRate);
  Serial.println("Set the CH340 module to 3.3V.");
  Serial.println("Wire adapter TXD -> GPIO17, adapter RXD -> GPIO18, and GND -> GND.");
  Serial.println("Open COM21 at 115200 baud and look for a line every second.");
}

void loop() {
  sendHeartbeat();

  delay(10);
}