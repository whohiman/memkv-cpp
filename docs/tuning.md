# Tuning Tips

- Set `max_keys` with `eviction_policy = lru` for bounded-memory caches.
- Periodically snapshot and truncate the WAL to bound replay time.
