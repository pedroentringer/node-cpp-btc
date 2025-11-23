#pragma once

#include <napi.h>

#include "types.h"

Napi::Object BlockToJsObject(Napi::Env env, const ParsedBlock& block);
