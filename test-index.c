#include <stdio.h>
#include <stdlib.h>
#include "index.h"

int main() {
    // We control the lifetime of the index on the stack, so is automatically deallocated when main() terminates
    // We pass the address of our struct into the index lib and it manages the internals.
    // At compile time, the instructions to extend the stack are generated so `index` is fixed size (sizeof struct Index).  Any
    // growth in size is purely on the heap; the enum object on the stack only maintains addresses to the start of the dynamic array (in `index.entries`)
    // Arguably we shouldn't expose `index.entries` for this reason (use opaque struct/type via typedef) and enforce using `Index` variables as just a handle for calling functions
    // (as we already are)..
    struct Index index;
    init(&index, 10);

    insert(&index, "hi 2");
    insert(&index, "hi 4");
    insert(&index, "hi 3");
    insert(&index, "hi 1");

    printIndex(&index);

    int myHash = naiveHash("hi 2");

    // TODO don't expose binarySearch, instead provide a better lib function
    struct BSResult result = binarySearch(&index, myHash);

    if (!result.found) {
        printf("No match\n");
    }
    else {
        // TODO don't expose index.entries as the lib wants control of it; instead provide a better lib function for searching which just returns the void* result
        struct Entry entry = index.entries[result.index];
        char *val = (char*)entry.value;
        printf("Found value! %s\n", val);
    }

    destroy(&index);

    return 0;
}
