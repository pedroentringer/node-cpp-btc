import nativeLib from './index.js';

const endpoint = process.env.BTC_ZMQ_ENDPOINT ?? 'tcp://127.0.0.1:28332';

const indexer = new nativeLib.ZmqIndexer(endpoint);

indexer.start((block) => {
  console.log('New block:', block.header.blockHash, '(prev', block.header.previousBlockHash + ')');
  console.log('Tx count:', block.transactions.length);
  console.log(JSON.stringify(block, null, 2));
});
