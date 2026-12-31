#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_SPIFlash.h>
#include <HardwarePWM.h>
#include <nrf_gpio.h>
#include <delay.h>
#include <FreeRTOS.h>
#include <semphr.h>

constexpr uint8_t BUTTON = D10, DATA = D1, CS = D2;
constexpr uint32_t BUTTON_GPIO = 47, DATA_GPIO = 3;
constexpr uint32_t IDLE_MS = 2UL * 60UL * 1000UL;

const int32_t PULSES_US[] = {
  400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -1200, 400, -400, 400, -400, 800, -800,
  400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800,
  800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400,
  400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800,
  800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 800, -1200,
  400, -400, 400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400, 800, -800,
  800, -800, 800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800, 800, -400,
  400, -800, 400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400, 800, -400,
  400, -800, 800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400, 800, -400,
  400, -800, 400, -400, 800, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800,
  800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400,
  800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800,
  400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400,
  400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 400, -25000, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800,
  800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400,
  800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800,
  400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400,
  400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 800, -1200, 400, -400, 400, -400,
  800, -800, 400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800, 800, -800,
  800, -800, 800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 400, -400,
  800, -400, 400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800, 800, -400,
  400, -800, 800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800, 400, -400,
  800, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400,
  800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800,
  800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400,
  800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400,
  800, -400, 400, -800, 400, -400, 400, -25000, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400,
  800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800,
  800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400,
  800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400,
  800, -400, 400, -800, 400, -400, 800, -1200, 400, -400, 400, -400, 800, -800, 400, -400,
  800, -800, 800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800, 800, -800,
  400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400, 400, -400,
  400, -800, 400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 800, -800,
  400, -400, 400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 800, -1200, 400, -400,
  400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800,
  800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800,
  400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800,
  800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800,
  400, -400, 400, -25000, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -1200, 400, -400,
  400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800,
  800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800,
  400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800,
  800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800,
  400, -400, 800, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800, 800, -800,
  400, -400, 800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400, 800, -400,
  400, -800, 800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800, 400, -400,
  400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400, 400, -400,
  400, -400, 800, -400, 400, -800, 400, -400, 800, -1200, 400, -400, 400, -400, 800, -800,
  400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800,
  800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400,
  400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800,
  800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 400, -25000,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400, 400, -400,
  400, -400, 400, -400, 400, -400, 400, -400, 400, -1200, 400, -400, 400, -400, 800, -800,
  400, -400, 800, -800, 800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800,
  800, -800, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400,
  400, -400, 400, -800, 400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800,
  800, -800, 400, -400, 400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 800, -1200,
  400, -400, 400, -400, 800, -800, 400, -400, 800, -800, 800, -800, 400, -400, 800, -800,
  800, -800, 800, -800, 800, -800, 800, -800, 400, -400, 800, -400, 400, -800, 800, -400,
  400, -800, 400, -400, 800, -400, 400, -400, 400, -800, 400, -400, 400, -400, 800, -400,
  400, -800, 800, -400, 400, -800, 800, -800, 400, -400, 400, -400, 400, -400, 800, -400,
  400, -800, 400, -400, 800, -1200, 400, -400, 400, -400, 800, -800, 400, -400, 800, -800,
  800, -800, 400, -400, 800, -800, 800, -800, 800, -800, 800, -800, 800, -800, 400, -400,
  800, -400, 400, -800, 800, -400, 400, -800, 400, -400, 800, -400, 400, -400, 400, -800,
  400, -400, 400, -400, 800, -400, 400, -800, 800, -400, 400, -800, 800, -800, 400, -400,
  400, -400, 400, -400, 800, -400, 400, -800, 400, -400, 400, -25000,
};

Adafruit_FlashTransport_QSPI flashTransport;
Adafruit_SPIFlash flash(&flashTransport);
SemaphoreHandle_t pressEvent;
volatile bool transmitting = false;
uint32_t idleSince, ledDeadline;
bool greenBlinkOn;

void radioSelect() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS, LOW);
  while (digitalRead(D0) == HIGH) {}
}

void radioRelease() {
  digitalWrite(CS, HIGH);
  SPI.endTransaction();
}

void radioStrobe(uint8_t command) {
  radioSelect();
  SPI.transfer(command);
  radioRelease();
}

void radioWrite(uint8_t address, uint8_t value) {
  radioSelect();
  SPI.transfer(address);
  SPI.transfer(value);
  radioRelease();
}

uint8_t radioState() {
  radioSelect();
  SPI.transfer(0xF5);
  uint8_t state = SPI.transfer(0) & 0x1F;
  radioRelease();
  return state;
}

void radioInit() {
  pinMode(DATA, INPUT);
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  SPI.setPins(D0, D8, D9);
  SPI.begin();
  delayMicroseconds(40);
  digitalWrite(CS, LOW);
  delayMicroseconds(10);
  digitalWrite(CS, HIGH);
  delayMicroseconds(40);
  radioSelect();
  SPI.transfer(0x30);
  delayMicroseconds(100);
  while (digitalRead(D0) == HIGH) {}
  radioRelease();

  const uint8_t registers[][2] = {
    {0x02, 0x2E},
    {0x00, 0x2E}, {0x01, 0x2E}, {0x03, 0x07},
    {0x07, 0x04}, {0x08, 0x32}, {0x0A, 0x00},
    {0x0B, 0x06}, {0x0C, 0x00},
    {0x0D, 0x0C}, {0x0E, 0x1D}, {0x0F, 0x89},
    {0x10, 0x17}, {0x11, 0x32}, {0x12, 0x30},
    {0x13, 0x00}, {0x14, 0x00}, {0x18, 0x18},
    {0x19, 0x18}, {0x1B, 0x07}, {0x1C, 0x00},
    {0x1D, 0x91}, {0x20, 0xFB}, {0x21, 0xB6},
    {0x22, 0x11}, {0x23, 0xE9}, {0x24, 0x2A},
    {0x25, 0x00}, {0x26, 0x1F}, {0x2C, 0x81},
    {0x2D, 0x35}, {0x2E, 0x0B}
  };
  for (const auto &reg : registers) radioWrite(reg[0], reg[1]);

  const uint8_t pa[8] = {0x00, 0xC2, 0, 0, 0, 0, 0, 0};
  radioSelect();
  SPI.transfer(0x7E);
  for (uint8_t value : pa) SPI.transfer(value);
  radioRelease();
  radioWrite(0x02, 0x0D);
  digitalWrite(DATA, LOW);
  pinMode(DATA, OUTPUT);
}

void radioStart() {
  SPI.begin();
  radioStrobe(0x36);
  while (radioState() != 0x01) {}
  radioWrite(0x2E, 0x0B);
  const uint8_t pa[8] = {0x00, 0xC2, 0, 0, 0, 0, 0, 0};
  radioSelect();
  SPI.transfer(0x7E);
  for (uint8_t value : pa) SPI.transfer(value);
  radioRelease();
  radioStrobe(0x35);
  while (radioState() != 0x13) {}
}

void radioSleep() {
  nrf_gpio_pin_clear(DATA_GPIO);
  radioStrobe(0x36);
  while (radioState() != 0x01) {}
  radioStrobe(0x39);
}

void timerInit() {
  NRF_TIMER4->TASKS_STOP = 1;
  NRF_TIMER4->MODE = 0;
  NRF_TIMER4->BITMODE = 3;
  NRF_TIMER4->PRESCALER = 4;
  NRF_TIMER4->SHORTS = 0;
  NRF_TIMER4->INTENCLR = 0xFFFFFFFF;
  NRF_TIMER4->TASKS_CLEAR = 1;
  NRF_TIMER4->TASKS_START = 1;
}

uint32_t timerUs() {
  NRF_TIMER4->TASKS_CAPTURE[0] = 1;
  return NRF_TIMER4->CC[0];
}

void sendPlayback() {
  uint32_t deadline = timerUs();
  for (int32_t pulse : PULSES_US) {
    nrf_gpio_pin_write(DATA_GPIO, pulse > 0);
    deadline += uint32_t(pulse > 0 ? pulse : -pulse);
    uint32_t now;
    while (int32_t((now = timerUs()) - deadline) < 0) {
      if (int32_t(now - ledDeadline) >= 0 && int32_t(deadline - now) > 50) {
        ledDeadline += 100000;
        greenBlinkOn = !greenBlinkOn;
        HwPWM3.writePin(LED_GREEN, greenBlinkOn ? 127 : 255);
      }
    }
  }
  nrf_gpio_pin_clear(DATA_GPIO);
}

void buttonISR() {
  if (!transmitting) {
    BaseType_t wake = pdFALSE;
    xSemaphoreGiveFromISR(pressEvent, &wake);
    portYIELD_FROM_ISR(wake);
  }
}

void deepSleep() {
  detachInterrupt(digitalPinToInterrupt(BUTTON));
  nrf_gpio_cfg_sense_input(BUTTON_GPIO, NRF_GPIO_PIN_PULLUP,
                          NRF_GPIO_PIN_SENSE_LOW);
  if (!nrf_gpio_pin_read(BUTTON_GPIO)) {
    nrf_gpio_cfg_input(BUTTON_GPIO, NRF_GPIO_PIN_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON), buttonISR, FALLING);
    xSemaphoreGive(pressEvent);
    return;
  }
  SPI.end();
  NRF_POWER->GPREGRET = 0x6D;
  __DSB();
  NRF_POWER->SYSTEMOFF = 1;
  __DSB();
  for (;;) __WFE();
}

void setup() {
  bool wokeFromOff = readResetReason() & POWER_RESETREAS_OFF_Msk;
  const uint8_t leds[] = {LED_RED, LED_GREEN, LED_BLUE};
  for (uint8_t led : leds) {
    pinMode(led, OUTPUT);
    digitalWrite(led, HIGH);
  }
  HwPWM3.setResolution(8);
  HwPWM3.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_64);
  HwPWM3.addPin(LED_GREEN);
  HwPWM3.stop();
  digitalWrite(LED_GREEN, HIGH);
  NRF_POWER->DCDCEN = 1;
  pinMode(BUTTON, INPUT_PULLUP);
  pressEvent = xSemaphoreCreateBinary();
  flash.begin();
  flashTransport.runCommand(0xB9);
  flash.end();
  radioInit();
  radioSleep();
  attachInterrupt(digitalPinToInterrupt(BUTTON), buttonISR, FALLING);
  idleSince = millis();
  if (wokeFromOff || digitalRead(BUTTON) == LOW) xSemaphoreGive(pressEvent);
}

void loop() {
  uint32_t elapsed = millis() - idleSince;
  if (elapsed >= IDLE_MS) {
    deepSleep();
    return;
  }
  if (xSemaphoreTake(pressEvent, pdMS_TO_TICKS(IDLE_MS - elapsed)) != pdTRUE)
    return;
  transmitting = true;
  delay(10);
  radioStart();
  timerInit();
  greenBlinkOn = true;
  HwPWM3.writePin(LED_GREEN, 127);
  ledDeadline = timerUs() + 100000;
  do {
    sendPlayback();
  } while (digitalRead(BUTTON) == LOW);
  HwPWM3.stop();
  digitalWrite(LED_GREEN, HIGH);
  NRF_TIMER4->TASKS_STOP = 1;
  radioSleep();
  while (xSemaphoreTake(pressEvent, 0) == pdTRUE) {}
  idleSince = millis();
  transmitting = false;
}
