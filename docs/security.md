# Security

- Zero external libraries.
- Escaped serialization prevents delimiter injection in WAL and snapshot files.
- CRC32 protects against silent WAL bit flips.
