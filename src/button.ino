void adjustBrightness(bool increasing) {
  constexpr int brightnessStep = 30;
  int brightness = cfg.bright;
  brightness += increasing ? brightnessStep : -brightnessStep;
  brightness = constrain(brightness, 0, 255);
  cfg.bright = brightness;

  if (brightness == 255) {
    strip->showLeds(0);
    delay(100);
    strip->showLeds(brightness);
  }
  EEcfg.update();
}

void button() {
  static bool increasingBrightness = true;

  btn.tick();
  if (btn.hasClicks(1)) {
    DEBUGLN("1x click - power");
    cfg.power = !cfg.power;
    if (!cfg.power) strip->showLeds(0);
    EEcfg.update();
  }

  if (btn.hasClicks(2)) {
    DEBUGLN("2x click - next");
    switchEff();
  }

  if (btn.step() && cfg.power) {
    DEBUGLN("change bright");
    adjustBrightness(increasingBrightness);
  }

  if (btn.releaseStep()) {
    DEBUGLN("change dir");
    increasingBrightness = !increasingBrightness;
  }
}
