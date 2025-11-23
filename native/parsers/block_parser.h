#pragma once

#include "../types.h"
#include <cstddef>
#include <cstdint>
#include <vector>

ParsedBlock ParseBlock(const std::vector<uint8_t>& data);
