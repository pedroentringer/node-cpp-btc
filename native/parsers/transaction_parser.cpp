#include "transaction_parser.h"

#include "../binary.hpp"
#include "../address.hpp"
#include <stdexcept>

namespace {
void AppendBytes(std::vector<uint8_t>& dst, const std::vector<uint8_t>& src) {
    dst.insert(dst.end(), src.begin(), src.end());
}

void AppendRaw(std::vector<uint8_t>& dst, const std::vector<uint8_t>& src, size_t start, size_t len) {
    if (start + len > src.size()) throw std::runtime_error("AppendRaw out of range");
    dst.insert(dst.end(), src.begin() + start, src.begin() + start + len);
}

ParsedTxOut ParseScriptPubKey(const std::vector<uint8_t>& script, ParsedTxOut out) {
    constexpr bool kTestnet = true; // regtest/testnet prefixes
    const std::string hrp = "bcrt";

    // P2WPKH: 0x00 0x14 <20 bytes>
    if (script.size() == 22 && script[0] == 0x00 && script[1] == 0x14) {
        out.scriptType = "p2wpkh";
        std::vector<uint8_t> data(script.begin() + 2, script.end());
        out.scriptDataHex = ToHex(data);
        try {
            out.address = EncodeSegwitAddress(0, data, hrp);
        } catch (...) {}
        return out;
    }

    // P2WSH: 0x00 0x20 <32 bytes>
    if (script.size() == 34 && script[0] == 0x00 && script[1] == 0x20) {
        out.scriptType = "p2wsh";
        std::vector<uint8_t> data(script.begin() + 2, script.end());
        out.scriptDataHex = ToHex(data);
        try {
            out.address = EncodeSegwitAddress(0, data, hrp);
        } catch (...) {}
        return out;
    }

    // P2PKH: 76 a9 14 <20 bytes> 88 ac
    if (script.size() == 25 && script[0] == 0x76 && script[1] == 0xa9 && script[2] == 0x14 &&
        script[23] == 0x88 && script[24] == 0xac) {
        out.scriptType = "p2pkh";
        std::vector<uint8_t> data(script.begin() + 3, script.begin() + 23);
        out.scriptDataHex = ToHex(data);
        try {
            out.address = EncodeP2PKH(data, kTestnet);
        } catch (...) {}
        return out;
    }

    // P2SH: a9 14 <20 bytes> 87
    if (script.size() == 23 && script[0] == 0xa9 && script[1] == 0x14 && script[22] == 0x87) {
        out.scriptType = "p2sh";
        std::vector<uint8_t> data(script.begin() + 2, script.begin() + 22);
        out.scriptDataHex = ToHex(data);
        try {
            out.address = EncodeP2SH(data, kTestnet);
        } catch (...) {}
        return out;
    }

    // OP_RETURN: 6a <pushdata...>
    if (!script.empty() && script[0] == 0x6a) {
        out.scriptType = "op_return";
        if (script.size() > 1) {
            std::vector<uint8_t> data(script.begin() + 1, script.end());
            out.scriptDataHex = ToHex(data);
        }
        return out;
    }

    out.scriptType = "unknown";
    return out;
}
} // namespace

ParsedTx ParseTransaction(const std::vector<uint8_t>& data, size_t& offset) {
    ParsedTx tx;

    size_t txStart = offset;
    std::vector<uint8_t> nonWitnessBytes;

    if (offset + 4 > data.size()) throw std::runtime_error("ParseTransaction: not enough bytes for version");
    tx.version = (int32_t)ReadLE32(&data[offset]);
    AppendRaw(nonWitnessBytes, data, offset, 4);
    offset += 4;

    bool isSegwit = false;
    if (offset + 2 <= data.size() && data[offset] == 0x00 && data[offset + 1] != 0x00) {
        isSegwit = true;
        offset += 2;
    }
    tx.isSegwit = isSegwit;

    size_t vinCountStart = offset;
    uint64_t vinCount = ReadVarInt(data, offset);
    AppendRaw(nonWitnessBytes, data, vinCountStart, offset - vinCountStart);
    tx.vin.reserve(vinCount);

    for (uint64_t i = 0; i < vinCount; ++i) {
        ParsedTxIn in;

        auto prevHashLE = ReadBytes(data, offset, 32);
        in.prevTxId = ToHex(prevHashLE, true);
        AppendBytes(nonWitnessBytes, prevHashLE);

        if (offset + 4 > data.size()) throw std::runtime_error("ParseTransaction: not enough bytes for prev index");
        in.prevTxOutIndex = ReadLE32(&data[offset]);
        AppendRaw(nonWitnessBytes, data, offset, 4);
        offset += 4;

        size_t scriptLenStart = offset;
        uint64_t scriptLen = ReadVarInt(data, offset);
        AppendRaw(nonWitnessBytes, data, scriptLenStart, offset - scriptLenStart);
        auto scriptSig = ReadBytes(data, offset, (size_t)scriptLen);
        in.scriptSigHex = ToHex(scriptSig);
        AppendBytes(nonWitnessBytes, scriptSig);

        if (offset + 4 > data.size()) throw std::runtime_error("ParseTransaction: not enough bytes for sequence");
        in.sequence = ReadLE32(&data[offset]);
        AppendRaw(nonWitnessBytes, data, offset, 4);
        offset += 4;

        tx.vin.push_back(std::move(in));
    }

    size_t voutCountStart = offset;
    uint64_t voutCount = ReadVarInt(data, offset);
    AppendRaw(nonWitnessBytes, data, voutCountStart, offset - voutCountStart);
    tx.vout.reserve(voutCount);

    for (uint64_t i = 0; i < voutCount; ++i) {
        ParsedTxOut out;

        if (offset + 8 > data.size()) throw std::runtime_error("ParseTransaction: not enough bytes for value");
        int64_t value = (int64_t)ReadLE64(&data[offset]);
        AppendRaw(nonWitnessBytes, data, offset, 8);
        offset += 8;
        out.valueSats = value;

        size_t spkLenStart = offset;
        uint64_t scriptLen = ReadVarInt(data, offset);
        AppendRaw(nonWitnessBytes, data, spkLenStart, offset - spkLenStart);
        auto script = ReadBytes(data, offset, (size_t)scriptLen);
        out.scriptPubKeyHex = ToHex(script);
        AppendBytes(nonWitnessBytes, script);
        out = ParseScriptPubKey(script, std::move(out));

        tx.vout.push_back(std::move(out));
    }

    if (isSegwit) {
        for (uint64_t i = 0; i < vinCount; ++i) {
            uint64_t stackItems = ReadVarInt(data, offset);
            for (uint64_t j = 0; j < stackItems; ++j) {
                uint64_t itemLen = ReadVarInt(data, offset);
                auto _w = ReadBytes(data, offset, (size_t)itemLen);
                (void)_w;
            }
        }
    }

    if (offset + 4 > data.size()) throw std::runtime_error("ParseTransaction: not enough bytes for locktime");
    tx.lockTime = ReadLE32(&data[offset]);
    AppendRaw(nonWitnessBytes, data, offset, 4);
    offset += 4;

    size_t txEnd = offset;
    std::vector<uint8_t> fullTxBytes(data.begin() + txStart, data.begin() + txEnd);
    tx.isSegwit = isSegwit;

    auto wtxidBytes = DoubleSHA256(fullTxBytes);
    tx.wtxid = ToHex(wtxidBytes, true);

    const std::vector<uint8_t>& txidSource = isSegwit ? nonWitnessBytes : fullTxBytes;
    auto txidBytes = DoubleSHA256(txidSource);
    tx.txid = ToHex(txidBytes, true);

    return tx;
}
