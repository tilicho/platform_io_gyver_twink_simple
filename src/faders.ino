void fader(CRGB color) {
  static uint32_t lastFrame;
  static int brightness = 0;
  static bool increasing = true;
  if (millis() - lastFrame < 20) return;

  lastFrame = millis();
  brightness += increasing ? 3 : -3;
  brightness = constrain(brightness, 5, 120);
  if (brightness >= 120 || brightness <= 5) increasing = !increasing;
  strip->showColor(color, brightness);
}

void fadeBlink(CRGB color) {
  for (int i = 0; i < 200; i += 20) {
    strip->showColor(color, i);
    delay(20);
  }
  for (int i = 200; i > 0; i -= 20) {
    strip->showColor(color, i);
    delay(20);
  }
  strip->clearLedData();
  strip->showLeds(0);
}
