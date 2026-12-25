// GyverTwink — AlexGyver, 2021. https://github.com/AlexGyver/GyverTwink
#include <Arduino.h>
#include <EncButton.h>
#include <FastLED.h>
#include <iterator>
#include "palettes.h"

namespace {
constexpr uint8_t buttonPin = D0;
constexpr uint8_t ledPin = D1;
constexpr EOrder colorOrder = RGB;
constexpr int ledCount = 50;
constexpr uint32_t switchIntervalMs = 12000;
constexpr uint32_t frameIntervalMs = 30;

CRGB leds[ledCount];
EncButton<EB_TICK, buttonPin> button;
bool powered = true;
uint8_t brightness = 200;
uint8_t effect = 0;
uint32_t lastSwitch = 0;

void selectEffect() {
  effect = random(2 * std::size(paletteIndices));
  Serial.print("Effect: ");
  Serial.println(effect);
}

void adjustBrightness(bool increasing) {
  constexpr int step = 30;
  const int next = brightness + (increasing ? step : -step);
  brightness = constrain(next, 0, 255);
  Serial.print("Brightness: ");
  Serial.println(brightness);
  if (brightness == 255) {
    FastLED.show(0);
    delay(100);
    FastLED.show(brightness);
  }
}

void handleButton() {
  static bool increasing = true;
  button.tick();
  if (button.hasClicks(1)) {
    powered = !powered;
    Serial.println(powered ? "On" : "Off");
    if (!powered) FastLED.show(0);
  }
  if (button.hasClicks(2)) selectEffect();
  if (button.step() && powered) adjustBrightness(increasing);
  if (button.releaseStep()) increasing = !increasing;
}

void renderFrame() {
  static uint16_t phase = 0;
  static uint8_t previousEffect = 255;
  static uint8_t fadeFrames = 0;
  if (previousEffect != effect) {
    previousEffect = effect;
    fadeFrames = 25;
  }

  constexpr auto count = std::size(paletteIndices);
  const auto& palette = palettes[paletteIndices[effect % count]];
  const bool gradient = effect < count;
  for (int i = 0; i < ledCount; ++i) {
    const uint8_t x = i * 4;
    const uint8_t index = gradient ? phase + x : inoise8(x * 10, 0, phase);
    const CRGB color = ColorFromPalette(palette, index, 255, LINEARBLEND);
    leds[i] = fadeFrames ? blend(leds[i], color, 40) : color;
  }
  if (fadeFrames) --fadeFrames;
  phase += 3;
  FastLED.show(brightness);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  button.setButtonLevel(HIGH);
  FastLED.addLeds<WS2812, ledPin, colorOrder>(leds, ledCount).setCorrection(TypicalLEDStrip);
  fill_solid(leds, ledCount, CRGB::Green);
  if (ledCount > 2) leds[2] = CRGB::Blue;
  FastLED.show(49);
  lastSwitch = millis();
  selectEffect();
}

void loop() {
  static uint32_t lastFrame = 0;
  handleButton();
  const uint32_t now = millis();
  if (now - lastSwitch >= switchIntervalMs) {
    lastSwitch = now;
    selectEffect();
  }
  if (powered && now - lastFrame >= frameIntervalMs) {
    lastFrame = now;
    renderFrame();
  }
  delay(20);
}
