# Eviction Policies

- `NoEviction`: retains all keys.
- `Lru`: O(1) doubly-linked list tracking least recently used keys.
- `Lfu`: evicts the key with the lowest access frequency count.
