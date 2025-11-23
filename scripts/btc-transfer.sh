#!/bin/bash
set -e

echo "=== Bitcoin Core Regtest - Automatic Transfer Between Two Wallets ==="

# 1. Create wallets
echo "[1/7] Creating wallets..."
bitcoin-cli -regtest createwallet "walletA" >/dev/null 2>&1 || true
bitcoin-cli -regtest createwallet "walletB" >/dev/null 2>&1 || true
echo "Wallets created (or they already existed)."

# 2. Get a new address from walletA
ADDR_A=$(bitcoin-cli -regtest -rpcwallet=walletA getnewaddress)
echo "[2/7] Address from walletA: $ADDR_A"

# 3. Mine blocks to fund walletA
echo "[3/7] Mining blocks to walletA..."
bitcoin-cli -regtest generatetoaddress 300 "$ADDR_A" >/dev/null

# Show initial balance
BAL_A=$(bitcoin-cli -regtest -rpcwallet=walletA getbalance)
echo "walletA balance after mining: $BAL_A BTC"

# 4. Get a receiving address from walletB
ADDR_B=$(bitcoin-cli -regtest -rpcwallet=walletB getnewaddress)
echo "[4/7] Address from walletB: $ADDR_B"

# 5. Send 0.5 BTC from walletA to walletB
echo "[5/7] Sending 0.5 BTC from walletA to walletB..."
TXID=$(bitcoin-cli -regtest -rpcwallet=walletA sendtoaddress "$ADDR_B" 0.5)
echo "Transaction sent. TXID: $TXID"

# 6. Mine 1 block to confirm the transaction
echo "[6/7] Mining 1 block to confirm..."
bitcoin-cli -regtest generatetoaddress 1 "$ADDR_A" >/dev/null

# 7. Show final balances
BAL_A_FINAL=$(bitcoin-cli -regtest -rpcwallet=walletA getbalance)
BAL_B_FINAL=$(bitcoin-cli -regtest -rpcwallet=walletB getbalance)

echo "[7/7] Final balance walletA: $BAL_A_FINAL BTC"
echo "       Final balance walletB: $BAL_B_FINAL BTC"

echo "=== Successfully completed! 🚀 ==="