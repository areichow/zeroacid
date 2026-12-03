// SPDX-License-Identifier: MIT
#include "sd606_engine.h"
#include "sd606_params.h"

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstring>

static double lateKickEnergy(const char* decay) {
  std::srand(42);
  sd606_engine_t* engine = sd606_create(44100.f);
  assert(engine);
  assert(sd606_set_param(engine, "bd_decay", decay) == 1);
  sd606_trigger(engine, SD606_BD, 127);
  double energy = 0;
  for (int i = 0; i < 44100; ++i) {
    float sample = 0;
    sd606_render(engine, &sample, 1);
    assert(std::isfinite(sample));
    if (i >= 8820) energy += sample * sample;
  }
  sd606_destroy(engine);
  return energy;
}

int main() {
  sd606_engine_t* engine = sd606_create(44100.f);
  assert(engine);
  char value[16];
  assert(std::strcmp(g_sd606_pots[1].key, "bd_decay") == 0);
  assert(sd606_get_param(engine, "bd_decay", value, sizeof value) > 0);
  assert(std::atoi(value) == g_sd606_pots[1].def);
  assert(sd606_set_param(engine, "bd_decay", "127") == 1);
  assert(sd606_get_param(engine, "bd_decay", value, sizeof value) > 0);
  assert(std::atoi(value) == 127);
  assert(sd606_set_param(engine, "bd_decay", "default") == 1);
  assert(sd606_get_param(engine, "bd_decay", value, sizeof value) > 0);
  assert(std::atoi(value) == g_sd606_pots[1].def);
  sd606_destroy(engine);

  const double shortEnergy = lateKickEnergy("0");
  const double longEnergy = lateKickEnergy("127");
  assert(longEnergy > shortEnergy + 1.0);
}
