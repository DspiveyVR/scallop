#include "scallop.h"
#include "colors.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <valgrind/valgrind.h>

// Global variables
header_t *head = NULL, *tail = NULL;

#define TRUE_SIZE(size) size + sizeof(header_t)
#define EFFECTIVE_SIZE(effective_size) effective_size - sizeof(header_t)

header_t* get_header_at(size_t i) {
    header_t* item = head;
    for (size_t j = 1; j <= i; j++) {
        item = item->s.next;
    }

    return item;
}

void print_header_list() {
    header_t* header = head;
    int i = 0;

    fg_green();
    printf("(sys) Current state of blocks\n");
    while (header != NULL) {
        printf("(sys) #%d:@%p size: %d is_free: %s\n", i, (void*)header,
               (int)header->s.size, header->s.is_free ? "true" : "false");
        header = header->s.next;
        i++;
    }
    clear();
}

static header_t* find_free_block(size_t size);

void* scallop(size_t size) {
    fg_bright_red();
    printf("(sys) Called scallop(%d)\n", (int)size);
    clear();
    header_t* new_scallop = NULL;
    if (head != NULL) {
        fg_bright_red();
        printf("(sys) Searching for free block with size >= %d\n",
               (int)(TRUE_SIZE(size)));
        clear();
        header_t* free_block = find_free_block(size);
        if (free_block) {
            free_block->s.is_free = false;
            void* addr = (void*)(free_block + 1);
            VALGRIND_MALLOCLIKE_BLOCK(addr, free_block->s.size, 0, 0);
            return addr;
        }

        header_t* new_block = (header_t*)sbrk(TRUE_SIZE(size));
        if (new_block == ((void*)(-1))) {
            fg_bright_red();
            printf("(sys) Failed to allocate %d bytes of memory\n",
                   (int)(TRUE_SIZE(size)));
            clear();
            return NULL;
        }
        new_block->s.size = TRUE_SIZE(size);
        new_block->s.is_free = false;
        new_block->s.next = NULL;
        tail->s.next = new_block;
        tail = new_block;
        fg_bright_red();
        printf("(sys) Successfully created a new block with size %d @%p\n",
               (int)(TRUE_SIZE(size)), (void*)new_block);
        clear();
        void* addr = (void*)(new_block + 1);
        VALGRIND_MALLOCLIKE_BLOCK(addr, new_block->s.size, 0, 0);
        return addr;
    } else {
        head = (header_t*)sbrk(TRUE_SIZE(size));
        if (!head) {
            fg_bright_red();
            printf("(sys) Failed to allocate first block\n");
            clear();
            return NULL;
        }
        head->s.is_free = false;
        head->s.size = TRUE_SIZE(size);
        head->s.next = NULL;
        tail = head;
        new_scallop = head;

        fg_bright_red();
        printf("(sys) Successfully allocated first block with size %d @%p\n",
               (int)(TRUE_SIZE(size)), (void*)new_scallop);
        clear();

        void* addr = (void*)(new_scallop + 1);
        VALGRIND_MALLOCLIKE_BLOCK(addr, new_scallop->s.size, 0, 0);
        return addr;
    }
}

static header_t* find_free_block(size_t size) {
    int free_block_index = 0; // For diagnostic purposes
    header_t* blk = head;
    while ((!blk->s.is_free || (EFFECTIVE_SIZE(blk->s.size) < size))) {
        if (!blk->s.next) {
            fg_bright_red();
            printf("(sys) No free block found\n");
            clear();
            return NULL;
        }
        blk = blk->s.next;
        // FIXME: account for when head and next block are free
        // Coalesce adjacent free blocks
        if (blk && blk->s.is_free && blk->s.next && blk->s.next->s.is_free &&
            ((EFFECTIVE_SIZE(blk->s.next->s.size) + blk->s.size) >= size)) {
            header_t* next_blk = blk->s.next;
            blk->s.next = next_blk->s.next;
            blk->s.is_free = false;
            unsigned int old_size = blk->s.size;
            blk->s.size = blk->s.size + next_blk->s.size;
            fg_bright_red();
            printf("(sys) Coalescing %p with size %d and %p with size %d into "
                   "a new block with size %d\n",
                   blk, (int)old_size, next_blk, (int)next_blk->s.size,
                   (int)blk->s.size);
            clear();
            return blk;
        }
        free_block_index++;
    }

    fg_bright_red();
    printf("(sys) Block %d@%p is free with size %d\n", free_block_index,
           (void*)blk, (int)blk->s.size);
    clear();
    return blk;
}

void three(void* ptr) {
    VALGRIND_FREELIKE_BLOCK(ptr, 0);

    fg_bright_red();
    printf("(sys) Called three(%p)\n", ptr);
    clear();
    header_t* header = ((header_t*)ptr) - 1;
    if (header == tail) {
        fg_bright_red();
        printf("(sys) Block@%p == tail\n", (void*)header);
        clear();
        header_t* prev_header = head;
        bool is_head = header == head;
        if (!is_head) {
            while (prev_header->s.next != header) {
                prev_header = prev_header->s.next;
            }
            prev_header->s.next = NULL;
            tail = prev_header;
        }

        int blk_size = header->s.size;
        if (sbrk(-header->s.size) != (void*)(-1)) {
            fg_bright_red();
            printf("(sys) Successfully freed %d bytes of memory from %s%p\n",
                   (int)blk_size, is_head ? "header@" : "", (void*)header);
            clear();
            if (is_head) {
                head = NULL;
                tail = NULL;
            } else if (prev_header ==
                       head) { // Free the head's memory in this case or else
                               // this memory never actually gets freed
                int prev_blk_size = prev_header->s.size;
                if (sbrk(-prev_header->s.size) != (void*)(-1)) {
                    fg_bright_red();
                    printf("(sys) Successfully freed %d bytes of memory from "
                           "header@%p\n",
                           (int)prev_blk_size, (void*)prev_header);
                    clear();
                    head = NULL;
                    tail = NULL;
                }
            }
        } else {
            fg_bright_red();
            printf("(sys) Failed to free %d bytes of memory from %p\n",
                   (int)header->s.size, (void*)header);
            clear();
        }
    } else {
        header->s.is_free = true;
        fg_bright_red();
        printf("(sys) Marked block@%p as free\n", (void*)header);
        clear();
    }
}