#include "block_parser.h"

#include "../binary.hpp"
#include "transaction_parser.h"
#include <stdexcept>

ParsedBlock ParseBlock(const std::vector<uint8_t>& data) {
    ParsedBlock block;
    size_t offset = 0;

    if (data.size() < 80) {
        throw std::runtime_error("ParseBlock: block too small for header " + std::to_string(data.size()));
    }

    block.header.version = (int32_t)ReadLE32(&data[offset]);
    offset += 4;

    auto prevHashLE = ReadBytes(data, offset, 32);
    block.header.previousBlockHash = ToHex(prevHashLE, true);

    auto merkleLE = ReadBytes(data, offset, 32);
    block.header.merkleRoot = ToHex(merkleLE, true);

    block.header.time = ReadLE32(&data[offset]);
    offset += 4;

    block.header.bits = ReadLE32(&data[offset]);
    offset += 4;

    block.header.nonce = ReadLE32(&data[offset]);
    offset += 4;

    std::vector<uint8_t> headerBytes(data.begin(), data.begin() + 80);
    block.header.blockHash = ToHex(DoubleSHA256(headerBytes), true);

    uint64_t txCount = ReadVarInt(data, offset);
    block.transactions.reserve(txCount);

    for (uint64_t i = 0; i < txCount; ++i) {
        ParsedTx tx = ParseTransaction(data, offset);
        block.transactions.push_back(std::move(tx));
    }

    return block;
}
