void switchEff() {
  // поиск favorite эффектов
  do {
    if (cfg.rndCh) {
      curEff = random(0, EFFECT_COUNT);
    } else if (++curEff >= EFFECT_COUNT) {
      curEff = 0;
    }
  } while (!effs[curEff].fav);
  DEBUG("switch to: ");
  DEBUGLN(curEff);
}
