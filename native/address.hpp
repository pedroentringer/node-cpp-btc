#pragma once

#include <string>
#include <vector>

std::string EncodeP2PKH(const std::vector<uint8_t>& hash20, bool testnet);
std::string EncodeP2SH(const std::vector<uint8_t>& hash20, bool testnet);
std::string EncodeSegwitAddress(int witver, const std::vector<uint8_t>& program, const std::string& hrp);
