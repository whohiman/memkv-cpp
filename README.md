# memkv-cpp

Zero-dependency embedded in-memory & WAL-persisted key-value database engine written in portable C++14.

## Features

- Rich data structures: Strings, Lists, Hashes, Sets, and Sorted Sets
- TTL expiration via min-heap index and lazy eviction
- Configurable LRU / LFU key eviction policies
- CRC32-checksummed Write-Ahead Log (WAL) with crash replay
- Point-in-time snapshot save and reload
- RESP2 wire protocol serializer and parser
- Pub/Sub channels with glob pattern matching
- `MULTI` / `EXEC` / `DISCARD` transaction batching
- Built-in Bloom filter and HyperLogLog estimators
- Interactive CLI shell, script evaluation, and benchmark harness

## Build & Test

```bash
g++ -std=c++14 -O2 -Wall -Wextra -Iinclude src/*.cpp -o build/memkv_cli
g++ -std=c++14 -O2 -Wall -Wextra -Iinclude -Itests tests/test_main.cpp $(ls src/*.cpp | grep -v main.cpp) -o build/memkv_tests
./build/memkv_tests
```
## License

MIT © 2026 whohiman
