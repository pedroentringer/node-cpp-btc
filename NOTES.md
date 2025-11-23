# Bitcoin Core Notes (Regtest, ZMQ, RPC, Blocks and Transactions)

## bitcoin.conf

File path:
`~/Library/Application Support/Bitcoin/bitcoin.conf`

```conf
# Regtest config
regtest=1
fallbackfee=0.0001

# RPC
server=1
rpcuser=pedro
rpcpassword=123

# ZMQ
zmqpubrawblock=tcp://127.0.0.1:28332
zmqpubrawtx=tcp://127.0.0.1:28333
````

---

## Starting and Stopping Bitcoin Core

Start:

```bash
bitcoind -regtest -daemon
```

Stop:

```bash
bitcoin-cli -regtest stop
```

---

## Wallet Management

Create wallet:

```bash
bitcoin-cli -regtest createwallet "regtestwallet"
```

Load wallet:

```bash
bitcoin-cli -regtest loadwallet "regtestwallet"
```

---

## Generate Address

```bash
bitcoin-cli -regtest getnewaddress
```

Example:

```
bcrt1q6k3r6nl53jvexx8as6n8920h4yzkd0h80n55vc
```

---

## Block Mining

### Initial 101 blocks (required to spend coinbase outputs)

```bash
bitcoin-cli -regtest generatetoaddress 101 <address>
```

### Regular block generation

```bash
bitcoin-cli -regtest generatetoaddress 1 <address>
```

---

## Creating Fake Blocks and Fake Transactions

### Setup

Create five addresses:

```bash
ADDR1=$(bitcoin-cli -regtest getnewaddress)
ADDR2=$(bitcoin-cli -regtest getnewaddress)
ADDR3=$(bitcoin-cli -regtest getnewaddress)
ADDR4=$(bitcoin-cli -regtest getnewaddress)
ADDR5=$(bitcoin-cli -regtest getnewaddress)
```

Mine balance into each:

```bash
bitcoin-cli -regtest generatetoaddress 200 $ADDR1
bitcoin-cli -regtest generatetoaddress 200 $ADDR2
bitcoin-cli -regtest generatetoaddress 200 $ADDR3
bitcoin-cli -regtest generatetoaddress 200 $ADDR4
bitcoin-cli -regtest generatetoaddress 200 $ADDR5
```

Send transactions:

```bash
bitcoin-cli -regtest sendtoaddress $ADDR1 0.1
bitcoin-cli -regtest sendtoaddress $ADDR2 0.1
bitcoin-cli -regtest sendtoaddress $ADDR3 0.1
bitcoin-cli -regtest sendtoaddress $ADDR4 0.1
bitcoin-cli -regtest sendtoaddress $ADDR5 0.1
```

Check mempool:

```bash
bitcoin-cli -regtest getrawmempool
```

Mine a block:

```bash
bitcoin-cli -regtest generatetoaddress 1 <address>
```

---

## Additional Fake Transactions for Testing

```bash
bitcoin-cli -regtest sendtoaddress $ADDR1 0.1
bitcoin-cli -regtest sendtoaddress $ADDR2 0.1
bitcoin-cli -regtest sendtoaddress $ADDR3 0.1
bitcoin-cli -regtest sendtoaddress $ADDR4 0.1
bitcoin-cli -regtest sendtoaddress $ADDR5 0.1
```

Mine a block:

```bash
bitcoin-cli -regtest generatetoaddress 1 <address>
```

---

## RPC Example Using Named Arguments

```bash
bitcoin-cli -named sendtoaddress \
  address="$ADDR1" \
  amount=0.5 \
  fee_rate=25 \
  subtractfeefromamount=false \
  replaceable=true \
  avoid_reuse=true \
  comment="2 pizzas" \
  comment_to="jeremy" \
  verbose=true
```

Mine the block:

```bash
bitcoin-cli -regtest generatetoaddress 1 <address>
```

---

## Useful Queries

Last block hash:

```bash
bitcoin-cli -regtest getbestblockhash
```

Block info:

```bash
bitcoin-cli -regtest getblock <blockhash>
```

Examples:

```bash
bitcoin-cli -regtest getblock 13eaaef73b31...
bitcoin-cli -regtest getblock 7045217915d3...
```

---

## Supported Bitcoin Script Types

| Script Type | Format                     | Description                                                         |
| ----------- | -------------------------- | ------------------------------------------------------------------- |
| OP_RETURN   | `6a...`                    | Arbitrary data (e.g., witness commitment beginning with `aa21a9ed`) |
| P2WPKH      | `0014<20-byte-hash>`       | SegWit v0 pay-to-witness-public-key-hash (bc1q / bcrt1q)            |
| P2WSH       | `0020<32-byte-hash>`       | SegWit v0 pay-to-witness-script-hash                                |
| P2PKH       | `76a914<20-byte-hash>88ac` | Legacy pay-to-public-key-hash                                       |
| P2SH        | `a914<20-byte-hash>87`     | Pay-to-script-hash                                                  |

Full list ??

![Full List](./github/mermaid-chart.png)