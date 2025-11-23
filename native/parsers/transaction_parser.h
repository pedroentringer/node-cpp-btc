#pragma once

#include "../types.h"
#include <cstddef>
#include <cstdint>
#include <vector>

ParsedTx ParseTransaction(const std::vector<uint8_t>& data, size_t& offset);
