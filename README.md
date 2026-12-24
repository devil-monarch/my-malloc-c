# Custom Heap Allocator in C (`my_malloc` / `my_free`)

A lightweight, from-scratch implementation of dynamic memory allocation in C over a contiguous 64 KB simulated heap arena. Built to demonstrate low-level memory layout, pointer arithmetic, and fragmentation control.

## Key Features
- **8-Byte Alignment:** Every allocation payload is aligned to 8-byte boundaries via bitwise masking.
- **Doubly-Linked Block Headers:** Tracks `size`, `is_free`, `next`, and `prev` metadata right before each payload.
- **Block Splitting:** Carves oversized free blocks into `[allocated | remaining_free]` to minimize internal fragmentation.
- **Forward & Backward Coalescing:** Immediately merges adjacent free blocks on `my_free()` to eliminate external fragmentation and restore the full 64 KB arena.
- **Live Heap Inspector:** Includes `dump_heap()` to print physical block offsets, free/used states, and payload sizes.

## Build & Run
