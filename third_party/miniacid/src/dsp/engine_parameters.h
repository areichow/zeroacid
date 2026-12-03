#pragma once

#include "mini_dsp_params.h"
#include "mini_tb303.h"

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
};

const std::vector<EngineParameter>& kitParameters();
int kitParameterHandle(const std::string& key);
const EngineParameter& synthParameterDescriptor(TB303ParamId id);
