# Command Reference

- Strings: `SET [EX s|PX ms]`, `SETNX`, `GET`, `DEL`, `EXISTS`, `INCR`, `DECR`, `INCRBY`, `APPEND`, `RENAME`, `TYPE`
- Expiry: `EXPIRE`, `TTL`, `PERSIST`, `KEYS`, `DBSIZE`, `FLUSHDB`
- Lists: `LPUSH`, `RPUSH`, `LPOP`, `RPOP`, `LRANGE`, `LLEN`
- Hashes: `HSET`, `HGET`, `HDEL`, `HLEN`
- Sets: `SADD`, `SREM`, `SISMEMBER`, `SMEMBERS`, `SCARD`
- Sorted Sets: `ZADD`, `ZRANGE`, `ZCARD`
- Transactions: `MULTI`, `EXEC`, `DISCARD`
- Messaging & Sketches: `PUBLISH`, `BF.ADD`, `BF.EXISTS`, `PFADD`, `PFCOUNT`
- Persistence & Meta: `SAVE`, `LOAD`, `PING`, `INFO`, `VERSION`
