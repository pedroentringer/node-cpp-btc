import { createRequire } from 'module';
import { NativeLib } from './type.js';

const require = createRequire(import.meta.url);

const nativeLib = require('../build/Release/indexer.node') as NativeLib;

export default nativeLib;
