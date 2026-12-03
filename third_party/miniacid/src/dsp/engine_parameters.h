#pragma once

#include "mini_dsp_params.h"
#include "mini_tb303.h"

#include <array>
#include <string>
#include <vector>

enum class ParameterScope { Track, Master, Effect, Voice };

struct EngineParameter {
  std::string key;
  const char* nativeKey;
  int engine;
  ParameterScope scope;
  const char* group;
  Parameter control;
  bool automatable = true;
  int nativeHandle = 0;
  float rawDefault = 0;
};

struct ParameterRange { int first = 0, last = 0; };

const char* drumParameterEngineKey(int engine);
const std::vector<EngineParameter>& kitParameters();
ParameterRange kitParameterRange(int engine);
int kitParameterHandle(const std::string& key);
const EngineParameter& synthParameterDescriptor(TB303ParamId id);
