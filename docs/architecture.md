# Architecture

`memkv-cpp` is a single-threaded, zero-dependency C++14 key-value engine.

- `Database`: core in-memory map + TTL min-heap + LRU/LFU eviction.
- `WriteAheadLog`: CRC32-framed append-only log with corruption skipping on replay.
- `Engine`: command tokenizer, dispatcher, `MULTI/EXEC` queue, Pub/Sub, BloomFilter, and HyperLogLog.
