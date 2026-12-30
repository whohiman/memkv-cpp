# Internals

Expiration uses a lazy-check plus min-heap hybrid (`TtlIndex`) so stale entries in the heap are discarded on pop without O(n) deletions.
