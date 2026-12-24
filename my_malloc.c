/* ============================================================================

CUSTOM HEAP ALLOCATOR IN C (my_malloc / my_free)

Author: Avinaba Maity (github.com/devil-monarch)

============================================================================

Features:

8-byte aligned allocations over a contiguous 64 KB simulated heap arena

Doubly-linked block metadata headers (size, is_free, next, prev)

Automatic Block Splitting (prevents internal fragmentation)

Forward & Backward Block Coalescing on free() (prevents external fragmentation)

Live Heap Inspector dump_heap() for debugging and recruiter demos

Compile & Run:

gcc -Wall -Wextra -O2 my_malloc.c -o my_malloc && ./my_malloc

============================================================================ */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HEAP_CAPACITY   (64 * 1024) /* 64 KB static heap arena */
#define ALIGNMENT       8
#define ALIGN(size)     (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))
#define MIN_SPLIT_BYTES 16

/* Metadata header placed immediately before every allocated/free block /
typedef struct BlockHeader {
size_t size;                / Usable payload size in bytes /
int is_free;                / 1 = free, 0 = allocated */
struct BlockHeader next;   / Next block in physical heap order */
struct BlockHeader prev;   / Previous block in physical heap order */
} BlockHeader;

#define HEADER_SIZE ALIGN(sizeof(BlockHeader))

/* Backing memory pool (8-byte aligned) and head of the block list */
static uint8_t heap_arena[HEAP_CAPACITY] attribute((aligned(ALIGNMENT)));
static BlockHeader *heap_head = NULL;

/* Initialize the arena with one giant free block spanning the full heap */
static void heap_init(void) {
if (heap_head != NULL) return;
heap_head = (BlockHeader *)heap_arena;
heap_head->size = HEAP_CAPACITY - HEADER_SIZE;
heap_head->is_free = 1;
heap_head->next = NULL;
heap_head->prev = NULL;
}

/* Split an oversized free block into [allocated_size | remaining_free_block] */
static void split_block(BlockHeader block, size_t req_size) {
if (block->size < req_size + HEADER_SIZE + MIN_SPLIT_BYTES) {
return; / Not enough leftover space to justify a new header */
}
uint8_t *split_addr = (uint8_t *)block + HEADER_SIZE + req_size;
BlockHeader *rem = (BlockHeader *)split_addr;

rem->size = block->size - req_size - HEADER_SIZE;
rem->is_free = 1;
rem->next = block->next;
rem->prev = block;

if (block->next != NULL) {
    block->next->prev = rem;
}
block->size = req_size;
block->next = rem;


}

/* First-fit custom malloc with 8-byte alignment and block splitting */
void *my_malloc(size_t size) {
if (size == 0) return NULL;
heap_init();

size_t aligned_size = ALIGN(size);
BlockHeader *curr = heap_head;

while (curr != NULL) {
    if (curr->is_free && curr->size >= aligned_size) {
        split_block(curr, aligned_size);
        curr->is_free = 0;
        return (void *)((uint8_t *)curr + HEADER_SIZE);
    }
    curr = curr->next;
}
return NULL; /* Out of memory */


}

/* Zero-initialized allocation helper */
void *my_calloc(size_t count, size_t elem_size) {
size_t total = count * elem_size;
void *ptr = my_malloc(total);
if (ptr != NULL) {
memset(ptr, 0, total);
}
return ptr;
}

/* Custom free() with immediate forward and backward coalescing */
void my_free(void *ptr) {
if (ptr == NULL) return;

BlockHeader *block = (BlockHeader *)((uint8_t *)ptr - HEADER_SIZE);
if (block->is_free) return; /* Guard against double-free */
block->is_free = 1;

/* Forward Coalesce: merge with next block if it is also free */
if (block->next != NULL && block->next->is_free) {
    BlockHeader *nxt = block->next;
    block->size += HEADER_SIZE + nxt->size;
    block->next = nxt->next;
    if (nxt->next != NULL) {
        nxt->next->prev = block;
    }
}

/* Backward Coalesce: merge into previous block if it is also free */
if (block->prev != NULL && block->prev->is_free) {
    BlockHeader *prv = block->prev;
    prv->size += HEADER_SIZE + block->size;
    prv->next = block->next;
    if (block->next != NULL) {
        block->next->prev = prv;
    }
}


}

/* Print a clean visual map of every block currently in the heap */
void dump_heap(const char *label) {
printf("\n=== HEAP MAP: %s ===\n", label);
BlockHeader *curr = heap_head;
int idx = 0;
while (curr != NULL) {
ptrdiff_t offset = (uint8_t *)curr - heap_arena;
printf("  [Block %02d] offset=+0x%04tx | %-4s | payload=%5zu B\n",
idx++, offset, curr->is_free ? "FREE" : "USED", curr->size);
curr = curr->next;
}
}

/* Interactive Demonstration & Verification Harness */
int main(void) {
printf("DEVIL-MONARCH CUSTOM C HEAP ALLOCATOR (Header = %zu B)\n", (size_t)HEADER_SIZE);

int *nums = (int *)my_malloc(8 * sizeof(int));
char *msg = (char *)my_malloc(64);
double *vec = (double *)my_calloc(4, sizeof(double));

strcpy(msg, "my_malloc() working with splitting & coalescing!");
for (int i = 0; i < 8; i++) nums[i] = i * 10;
printf("Stored string: %s\n", msg);
dump_heap("After 3 Allocations (Split from 64KB Arena)");

/* Free middle block, then first block -> triggers backward/forward coalescing */
my_free(msg);
dump_heap("After my_free(msg)");

my_free(nums);
dump_heap("After my_free(nums) -> Coalesced with msg!");

my_free(vec);
dump_heap("After my_free(vec) -> Full 64KB Arena Restored!");

return 0;


}
