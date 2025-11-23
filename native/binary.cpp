#include "binary.hpp"

#include <cstring>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <openssl/sha.h>

uint32_t ReadLE32(const uint8_t* p) {
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

uint64_t ReadLE64(const uint8_t* p) {
    return (uint64_t)p[0]
         | ((uint64_t)p[1] << 8)
         | ((uint64_t)p[2] << 16)
         | ((uint64_t)p[3] << 24)
         | ((uint64_t)p[4] << 32)
         | ((uint64_t)p[5] << 40)
         | ((uint64_t)p[6] << 48)
         | ((uint64_t)p[7] << 56);
}

std::string ToHex(const std::vector<uint8_t>& data, bool reverse) {
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');

    if (reverse) {
        for (auto it = data.rbegin(); it != data.rend(); ++it) {
            oss << std::setw(2) << (int)*it;
        }
    } else {
        for (auto b : data) {
            oss << std::setw(2) << (int)b;
        }
    }
    return oss.str();
}

uint64_t ReadVarInt(const std::vector<uint8_t>& data, size_t& offset) {
    if (offset >= data.size()) {
        throw std::runtime_error("ReadVarInt: offset out of range");
    }

    uint8_t prefix = data[offset++];

    if (prefix < 0xfd) {
        return prefix;
    } else if (prefix == 0xfd) {
        if (offset + 2 > data.size()) throw std::runtime_error("ReadVarInt: not enough bytes (0xfd)");
        uint16_t v = (uint16_t)data[offset] | ((uint16_t)data[offset + 1] << 8);
        offset += 2;
        return v;
    } else if (prefix == 0xfe) {
        if (offset + 4 > data.size()) throw std::runtime_error("ReadVarInt: not enough bytes (0xfe)");
        uint32_t v = ReadLE32(&data[offset]);
        offset += 4;
        return v;
    } else {
        if (offset + 8 > data.size()) throw std::runtime_error("ReadVarInt: not enough bytes (0xff)");
        uint64_t v = ReadLE64(&data[offset]);
        offset += 8;
        return v;
    }
}

std::vector<uint8_t> ReadBytes(const std::vector<uint8_t>& data, size_t& offset, size_t len) {
    if (offset + len > data.size()) {
        throw std::runtime_error("ReadBytes: offset out of range");
    }
    std::vector<uint8_t> out(len);
    std::memcpy(out.data(), data.data() + offset, len);
    offset += len;
    return out;
}

std::vector<uint8_t> DoubleSHA256(const std::vector<uint8_t>& data) {
    unsigned char hash1[SHA256_DIGEST_LENGTH];
    unsigned char hash2[SHA256_DIGEST_LENGTH];
    SHA256(data.data(), data.size(), hash1);
    SHA256(hash1, SHA256_DIGEST_LENGTH, hash2);
    return std::vector<uint8_t>(hash2, hash2 + SHA256_DIGEST_LENGTH);
}
