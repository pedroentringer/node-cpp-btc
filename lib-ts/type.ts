export interface ParsedTxIn {
  prevTxId: string;
  prevTxOutIndex: number;
  scriptSigHex: string;
  sequence: number;
}

export interface ParsedTxOut {
  valueSats: number;
  scriptPubKeyHex: string;
  scriptType: 'p2wpkh' | 'p2wsh' | 'p2pkh' | 'p2sh' | 'op_return' | 'unknown';
  scriptDataHex: string;
  address: string;
}

export interface ParsedTx {
  version: number;
  isSegwit: boolean;
  vin: ParsedTxIn[];
  vout: ParsedTxOut[];
  lockTime: number;
  txid: string;
  wtxid: string;
}

export interface ParsedBlockHeader {
  version: number;
  previousBlockHash: string;
  merkleRoot: string;
  time: number;
  bits: number;
  nonce: number;
  blockHash: string;
}

export interface ParsedBlock {
  header: ParsedBlockHeader;
  transactions: ParsedTx[];
}

export interface ZmqIndexer {
  start(callback: (block: ParsedBlock) => void): void;
  stop(): void;
}

export interface ZmqIndexerConstructor {
  new (endpoint: string): ZmqIndexer;
}

export interface NativeLib {
  ZmqIndexer: ZmqIndexerConstructor;
}
