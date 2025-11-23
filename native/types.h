#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct ParsedTxIn {
    std::string prevTxId;
    uint32_t prevTxOutIndex;
    std::string scriptSigHex;
    uint32_t sequence;
};

struct ParsedTxOut {
    int64_t valueSats;
    std::string scriptPubKeyHex;
    std::string scriptType;     
    std::string scriptDataHex;  
    std::string address;        
};

struct ParsedTx {
    int32_t version;
    bool isSegwit;
    std::vector<ParsedTxIn> vin;
    std::vector<ParsedTxOut> vout;
    uint32_t lockTime;
    std::string txid;  
    std::string wtxid; 
};

struct ParsedBlockHeader {
    int32_t version;
    std::string previousBlockHash;
    std::string merkleRoot;
    uint32_t time;
    uint32_t bits;
    uint32_t nonce;
    std::string blockHash;
};

struct ParsedBlock {
    ParsedBlockHeader header;
    std::vector<ParsedTx> transactions;
};
