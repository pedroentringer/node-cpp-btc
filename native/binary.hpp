#pragma once

#include <cstdint>
#include <string>
#include <vector>

uint32_t ReadLE32(const uint8_t* p);
uint64_t ReadLE64(const uint8_t* p);
uint64_t ReadVarInt(const std::vector<uint8_t>& data, size_t& offset);
std::vector<uint8_t> ReadBytes(const std::vector<uint8_t>& data, size_t& offset, size_t len);
std::string ToHex(const std::vector<uint8_t>& data, bool reverse = false);
std::vector<uint8_t> DoubleSHA256(const std::vector<uint8_t>& data);
