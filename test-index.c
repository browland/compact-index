#include <stdio.h>
#include <stdlib.h>
#include "index.h"

int main() {
    struct Index index;
    init(&index, 10);

    insert(&index, "hi 2");
    insert(&index, "hi 4");
    insert(&index, "hi 3");
    insert(&index, "hi 1");

    printIndex(&index);

    int myHash = naiveHash("hi 2");

    struct BSResult result = binarySearch(&index, myHash);

    if (!result.found) {
        printf("No match\n");
    }
    else {
        struct Entry entry = index.entries[result.index];
        char *val = (char*)entry.value;
        printf("Found value! %s\n", val);
    }

    destroy(&index);

    return 0;
}
