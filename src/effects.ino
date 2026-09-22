void effects() {
  constexpr byte transitionFrames = 25;
  constexpr byte transitionBlend = 40;
  static Timer frameTimer(30);
  static uint16_t phase = 0;
  static byte previousEffect = 255;
  static byte remainingFadeFrames = 0;

  if (!frameTimer.ready()) return;

  const byte effect = forceTmr.state() ? forceEff : curEff;

  // Transitions follow the selected effect, including during forced playback.
  if (previousEffect != curEff) {
    previousEffect = curEff;
    remainingFadeFrames = transitionFrames;
  }

  const byte scale = effs[effect].scale;
  const byte speed = effs[effect].speed;
  const bool isGradient = effect < ACTIVE_PALETTES;
  const byte palette = isGradient ? effect : effect - ACTIVE_PALETTES;

  for (int i = 0; i < cfg.ledAm; i++) {
    byte colorIndex;

    if (isGradient) {
      // первые ACTIVE_PALETTES эффектов - диагональный градиент
      colorIndex = phase + ((mm.w * xy[i][0] / mm.h) + xy[i][1]) * scale / 100;
    } else {
      // следующие - перлин нойс
      colorIndex = inoise8(xy[i][0] * scale / 10, xy[i][1] * scale / 10, phase);
    }
    const CRGB color = ColorFromPalette(paletteArr[palette], colorIndex, 255, LINEARBLEND);

    leds[i] = remainingFadeFrames ? blend(leds[i], color, transitionBlend) : color;
  }
  if (remainingFadeFrames) remainingFadeFrames--;

  phase += (speed - 128) / 10;
  strip->showLeds(cfg.bright);
}
