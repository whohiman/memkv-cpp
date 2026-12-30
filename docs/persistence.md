# Persistence

- **WAL**: Each write command is tab-escaped and prefixed with an IEEE CRC32 hex digest (`<crc32>|<cmd>\t...`). Corrupt lines are detected and skipped during `recover_wal()`.
- **Snapshots**: `SAVE`/`LOAD` serialize strings, lists, hashes, sets, and sorted sets in a human-inspectable line format.
