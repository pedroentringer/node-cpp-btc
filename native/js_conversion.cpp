#include "js_conversion.h"

Napi::Object BlockToJsObject(Napi::Env env, const ParsedBlock& block) {
    Napi::Object jsBlock = Napi::Object::New(env);

    Napi::Object jsHeader = Napi::Object::New(env);
    jsHeader.Set("version", Napi::Number::New(env, block.header.version));
    jsHeader.Set("previousBlockHash", Napi::String::New(env, block.header.previousBlockHash));
    jsHeader.Set("merkleRoot", Napi::String::New(env, block.header.merkleRoot));
    jsHeader.Set("time", Napi::Number::New(env, block.header.time));
    jsHeader.Set("bits", Napi::Number::New(env, block.header.bits));
    jsHeader.Set("nonce", Napi::Number::New(env, block.header.nonce));
    jsHeader.Set("blockHash", Napi::String::New(env, block.header.blockHash));
    jsBlock.Set("header", jsHeader);

    Napi::Array jsTxs = Napi::Array::New(env, block.transactions.size());
    for (size_t i = 0; i < block.transactions.size(); ++i) {
        const ParsedTx& tx = block.transactions[i];
        Napi::Object jsTx = Napi::Object::New(env);

        jsTx.Set("version", Napi::Number::New(env, tx.version));
        jsTx.Set("isSegwit", Napi::Boolean::New(env, tx.isSegwit));
        jsTx.Set("lockTime", Napi::Number::New(env, tx.lockTime));
        jsTx.Set("txid", Napi::String::New(env, tx.txid));
        jsTx.Set("wtxid", Napi::String::New(env, tx.wtxid));

        Napi::Array jsVin = Napi::Array::New(env, tx.vin.size());
        for (size_t j = 0; j < tx.vin.size(); ++j) {
            const ParsedTxIn& in = tx.vin[j];
            Napi::Object jsIn = Napi::Object::New(env);
            jsIn.Set("prevTxId", Napi::String::New(env, in.prevTxId));
            jsIn.Set("prevTxOutIndex", Napi::Number::New(env, in.prevTxOutIndex));
            jsIn.Set("scriptSigHex", Napi::String::New(env, in.scriptSigHex));
            jsIn.Set("sequence", Napi::Number::New(env, in.sequence));
            jsVin.Set(j, jsIn);
        }
        jsTx.Set("vin", jsVin);

        Napi::Array jsVout = Napi::Array::New(env, tx.vout.size());
        for (size_t j = 0; j < tx.vout.size(); ++j) {
            const ParsedTxOut& out = tx.vout[j];
            Napi::Object jsOut = Napi::Object::New(env);
            jsOut.Set("valueSats", Napi::Number::New(env, (double)out.valueSats));
            jsOut.Set("scriptPubKeyHex", Napi::String::New(env, out.scriptPubKeyHex));
            jsOut.Set("scriptType", Napi::String::New(env, out.scriptType));
            jsOut.Set("scriptDataHex", Napi::String::New(env, out.scriptDataHex));
            jsOut.Set("address", Napi::String::New(env, out.address));
            jsVout.Set(j, jsOut);
        }
        jsTx.Set("vout", jsVout);

        jsTxs.Set(i, jsTx);
    }

    jsBlock.Set("transactions", jsTxs);
    return jsBlock;
}
