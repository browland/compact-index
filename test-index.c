#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"

// Simple key function
static int naiveHash(char *str) {
    int hash = 0;
    int i = 0;
    while(1) {
        int c = str[i];
        if(c == '\0') {
            return hash;
        }
        hash += c;
        i++;
    }
}

int main() {
    // We control the lifetime of the index on the stack, so is automatically deallocated when main() terminates
    // We pass the address of our struct into the index lib and it manages the internals.  This is perhaps not the best way as we need to manage the lifetime, especially with using
    // strdup as we need to free before we return.
    // At compile time, the instructions to extend the stack are generated so `index` is fixed size (sizeof struct Index).  Any
    // growth in size is purely on the heap; the enum object on the stack only maintains addresses to the start of the dynamic array (in `index.entries`)
    // Arguably we shouldn't expose `index.entries` for this reason (use opaque struct/type via typedef) and enforce using `Index` variables as just a handle for calling functions
    // (as we already are)..
    struct Index index;
    initIndex(&index, 3);

    // test reallocate
    char buff[5];
    for (int i=0; i<5; i++) {
        snprintf(buff, 5, "hi %d", i);
        char *copy = strdup(buff);
        insert(&index, naiveHash(copy), copy, strlen(copy)+1);  // we add 1 to size as we should include null terminator since we're storing generic objects
    }

    // test duplicate value
    char *value1 = "hi 1";
    //char *value2 = "hi 4";
    //char *value3 = "hi 3";
    insert(&index, naiveHash(value1), value1, strlen(value1)+1);
    //insert(&index, naiveHash(value2), value2);
    //insert(&index, naiveHash(value3), value3);

    printIndex(&index);

    //int key = naiveHash(value1);
    int key = naiveHash("hi 1");

    struct Entry foundEntry = get(&index, key);
    if (foundEntry.indexedValues == NULL) {
        printf("No match\n");
    }
    else {
        printf("Size of results: %d\n", foundEntry.size);
        for (int i=0; i<foundEntry.size; i++) {
            struct IndexedValue indexedValue = foundEntry.indexedValues[i];
            char *val = (char*)indexedValue.value;
            printf("Result %d: %s\n", i, val);
        }
    }

    destroyIndex(&index);

    return 0;
}
