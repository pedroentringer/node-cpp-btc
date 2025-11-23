#include "address.hpp"

#include "binary.hpp"
#include <array>
#include <stdexcept>

namespace {

const char* BASE58_ALPHABET = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";

std::string Base58Check(const std::vector<uint8_t>& payload) {
    auto checksumSrc = DoubleSHA256(payload);
    std::vector<uint8_t> data(payload);
    data.insert(data.end(), checksumSrc.begin(), checksumSrc.begin() + 4);

    size_t zeros = 0;
    while (zeros < data.size() && data[zeros] == 0) zeros++;

    std::vector<uint8_t> b58((data.size() - zeros) * 138 / 100 + 1);
    size_t length = 0;
    for (size_t i = zeros; i < data.size(); ++i) {
        int carry = data[i];
        size_t j = 0;
        for (auto it = b58.rbegin(); (carry != 0 || j < length) && it != b58.rend(); ++it, ++j) {
            carry += 256 * (*it);
            *it = carry % 58;
            carry /= 58;
        }
        length = j;
    }

    auto it = b58.begin() + (b58.size() - length);
    std::string result(zeros, '1');
    while (it != b58.end()) {
        result += BASE58_ALPHABET[*it];
        ++it;
    }
    return result;
}

uint32_t Bech32Polymod(const std::vector<uint8_t>& values) {
    const uint32_t GEN[5] = {0x3b6a57b2, 0x26508e6d, 0x1ea119fa, 0x3d4233dd, 0x2a1462b3};
    uint32_t chk = 1;
    for (auto v : values) {
        uint8_t top = chk >> 25;
        chk = ((chk & 0x1ffffff) << 5) ^ v;
        for (int i = 0; i < 5; ++i) {
            chk ^= ((top >> i) & 1) ? GEN[i] : 0;
        }
    }
    return chk;
}

std::string Bech32Encode(const std::string& hrp, const std::vector<uint8_t>& dataInput) {
    auto ExpandHrp = [](const std::string& hrp) {
        std::vector<uint8_t> ret;
        ret.reserve(hrp.size() * 2 + 1);
        for (auto c : hrp) ret.push_back(c >> 5);
        ret.push_back(0);
        for (auto c : hrp) ret.push_back(c & 31);
        return ret;
    };

    std::vector<uint8_t> data = dataInput;
    std::vector<uint8_t> values = ExpandHrp(hrp);
    values.insert(values.end(), data.begin(), data.end());
    values.insert(values.end(), {0, 0, 0, 0, 0, 0});

    uint32_t polymod = Bech32Polymod(values) ^ 1;
    for (int i = 0; i < 6; ++i) {
        data.push_back((polymod >> (5 * (5 - i))) & 31);
    }

    static const char* CHARSET = "qpzry9x8gf2tvdw0s3jn54khce6mua7l";
    std::string ret = hrp + "1";
    for (auto v : data) {
        if (v >= 32) throw std::runtime_error("Bech32 value out of range");
        ret += CHARSET[v];
    }
    return ret;
}

std::vector<uint8_t> ConvertBits(const std::vector<uint8_t>& in, int fromBits, int toBits, bool pad) {
    int acc = 0;
    int bits = 0;
    int maxv = (1 << toBits) - 1;
    std::vector<uint8_t> out;
    for (auto value : in) {
        if (value < 0 || (value >> fromBits)) throw std::runtime_error("ConvertBits invalid value");
        acc = (acc << fromBits) | value;
        bits += fromBits;
        while (bits >= toBits) {
            bits -= toBits;
            out.push_back((acc >> bits) & maxv);
        }
    }
    if (pad) {
        if (bits) out.push_back((acc << (toBits - bits)) & maxv);
    } else if (bits >= fromBits || ((acc << (toBits - bits)) & maxv)) {
        throw std::runtime_error("ConvertBits invalid padding");
    }
    return out;
}

} // namespace

std::string EncodeP2PKH(const std::vector<uint8_t>& hash20, bool testnet) {
    if (hash20.size() != 20) throw std::runtime_error("EncodeP2PKH expects 20-byte hash");
    std::vector<uint8_t> payload;
    payload.reserve(21);
    payload.push_back(testnet ? 0x6f : 0x00);
    payload.insert(payload.end(), hash20.begin(), hash20.end());
    return Base58Check(payload);
}

std::string EncodeP2SH(const std::vector<uint8_t>& hash20, bool testnet) {
    if (hash20.size() != 20) throw std::runtime_error("EncodeP2SH expects 20-byte hash");
    std::vector<uint8_t> payload;
    payload.reserve(21);
    payload.push_back(testnet ? 0xc4 : 0x05);
    payload.insert(payload.end(), hash20.begin(), hash20.end());
    return Base58Check(payload);
}

std::string EncodeSegwitAddress(int witver, const std::vector<uint8_t>& program, const std::string& hrp) {
    if (witver < 0 || witver > 16) throw std::runtime_error("Invalid witness version");
    if (program.size() < 2 || program.size() > 40) throw std::runtime_error("Invalid witness program length");

    std::vector<uint8_t> data;
    data.push_back(static_cast<uint8_t>(witver));
    auto conv = ConvertBits(program, 8, 5, true);
    data.insert(data.end(), conv.begin(), conv.end());

    return Bech32Encode(hrp, data);
}
