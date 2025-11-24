# node-cpp-btc

Native C++/N-API addon that subscribes to Bitcoin Core ZMQ (`rawblock`) and delivers parsed blocks/transactions to TypeScript/JavaScript. Built as a study project.

**Educational project; don't use it in production.**

[My Notes](NOTES.md)

## Requirements

- Node.js (>= 18) and `node-gyp`
- C++17 toolchain (Xcode CLI on macOS; build-essential on Linux)
- ZeroMQ + headers (`libzmq`, `cppzmq`)
- OpenSSL (SHA-256 hashing)
- Bitcoin Core with ZMQ enabled.

On macOS/Homebrew:
```bash
brew install zmq cppzmq openssl@3
```

## Install and build

```bash
npm i               # install JS deps
node-gyp clean      # clean native build
node-gyp configure  # configure native addon
node-gyp build  # build native addon
npm run build       # compile TS to lib-js
```

If the linker cannot find OpenSSL/zmq, adjust paths in `binding.gyp` (`include_dirs` / `libraries`).

## Quick start

Set the ZMQ endpoint (or edit `lib-ts/example.ts`):
```bash
export BTC_ZMQ_ENDPOINT=tcp://127.0.0.1:28332
npm run start
```

Example usage (TS):
```ts
import native from './index.js';

const idx = new native.ZmqIndexer('tcp://127.0.0.1:28332');
idx.start((block) => {
  console.log(JSON.stringify(block, null, 2));
});
```

blocks content:

```json
{
  "header": {
    "version": 536870912,
    "previousBlockHash": "5f829826cd2f820fb10718c3fd8777ab137aafea668843adbfcb24ad5324f08e",
    "merkleRoot": "095b7b857b40234f1b76e54353695c5eeaf6c4e980125ed7784a2e7ff7db3a82",
    "time": 1763937426,
    "bits": 545259519,
    "nonce": 1,
    "blockHash": "7ceb6a4eb95a41a6e028666f60230bfe6ddb4c9f99c8130adf2d860d80714677"
  },
  "transactions": [
    {
      "version": 2,
      "isSegwit": true,
      "lockTime": 2165,
      "txid": "fc859aca75ee61adc1208e4553ecea847128295520c4831f487dce33e93aeb19",
      "wtxid": "ed8eb28cb8603a6377b13427cfba5d127501b34bdf18ff573881bdfd1f0a44bb",
      "vin": [
        {
          "prevTxId": "0000000000000000000000000000000000000000000000000000000000000000",
          "prevTxOutIndex": 4294967295,
          "scriptSigHex": "02760800",
          "sequence": 4294967294
        }
      ],
      "vout": [
        {
          "valueSats": 309965,
          "scriptPubKeyHex": "001403463e15d746f9aa26d2881d68bb1742053184bc",
          "scriptType": "p2wpkh",
          "scriptDataHex": "03463e15d746f9aa26d2881d68bb1742053184bc",
          "address": "bcrt1qqdrru9whgmu65fkj3qwk3wchggznrp9u7pqgem"
        },
        {
          "valueSats": 0,
          "scriptPubKeyHex": "6a24aa21a9edf89a92136faabb8bded11f8c348643dd7d346712a90b319af7708a135b202721",
          "scriptType": "op_return",
          "scriptDataHex": "24aa21a9edf89a92136faabb8bded11f8c348643dd7d346712a90b319af7708a135b202721",
          "address": ""
        }
      ]
    },
    {
      "version": 2,
      "isSegwit": true,
      "lockTime": 2165,
      "txid": "7d1fb788cafd79c58530b122ec08f16cc501b2b1e26f73ea0d552b2f65e9d217",
      "wtxid": "866661a86037036dd70765845cee562d18f991a1e65e8fdd269f6ed283509506",
      "vin": [
        {
          "prevTxId": "7a268645200468eabb7ac327b0e0526132850687d826d31c124304d8bd7d3054",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        },
        {
          "prevTxId": "844114497033d4d6d736378cad2a1a2d41016554cab4d679acc199ca639763c3",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        },
        {
          "prevTxId": "acf96a8de77241d8969510990f8c398aab00ac034e69c2a31b9cdfcdb7610b58",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        },
        {
          "prevTxId": "2ea464fbecc2b4a79e8ce5cb6c0ec31f49369852d25edb2c4437ad9b6b7e518a",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        },
        {
          "prevTxId": "57ce548dca29f1459570f79a6b79a7d988b31d3d32dca518b4abace4def151e9",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        },
        {
          "prevTxId": "016863c9a6645114db5d290d54e5654018cfeb9d47e693f992c98bb0f62d85d0",
          "prevTxOutIndex": 0,
          "scriptSigHex": "",
          "sequence": 4294967293
        }
      ],
      "vout": [
        {
          "valueSats": 50000000,
          "scriptPubKeyHex": "0014e00f8c2cadaa4f726ce2c9fc59f7fd2fb1042536",
          "scriptType": "p2wpkh",
          "scriptDataHex": "e00f8c2cadaa4f726ce2c9fc59f7fd2fb1042536",
          "address": "bcrt1quq8cct9d4f8hym8ze879nala97csgffk8x3pay"
        },
        {
          "valueSats": 1264741,
          "scriptPubKeyHex": "0014a04aef3bccfbc2debc369d2c00200e70048e2afc",
          "scriptType": "p2wpkh",
          "scriptDataHex": "a04aef3bccfbc2debc369d2c00200e70048e2afc",
          "address": "bcrt1q5p9w7w7vl0pda0pkn5kqqgqwwqzgu2hul34h27"
        }
      ]
    }
  ]
}
```

## Project structure

- `native/` — C++ addon
  - `parsers/` — block/transaction parsing, hashing, script decoding
  - `block_subscriber.*` — ZMQ loop, frame handling
  - `binding.cpp` — N-API bindings (`ZmqIndexer`)
  - `js_conversion.*` — map C++ structs to JS objects
  - `binary.*`, `address.*`, `types.h` — helpers and data types
- `lib-ts/` — TypeScript wrapper, types, example
- `lib-js/` — compiled output (`npm run build`)
- `scripts/btc-transfer.sh` — regtest helper (creates wallets, mines, sends)

## Notes and limitations

- Only consumes ZMQ `rawblock`; you need a node that publishes it.
- Source addresses are not inferred: inputs carry `prevTxId`/index only; you must look up the referenced UTXO to know the sender.
- `OP_RETURN` and other scripts are exposed via `scriptPubKeyHex` plus basic `scriptType`/`scriptDataHex` decoding.

## Troubleshooting

- Linker errors for `crypto`/`zmq`: point `binding.gyp` to your system paths.