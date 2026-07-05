#include <stdio.h>
#include <stdlib.h>
#include "index.h"

struct BSResult {
    int found;
    int index;
};

static struct BSResult binarySearch(struct Index *index, int key) {
    if(index->size == 0) {
        struct BSResult result;
        result.found = FALSE;
        result.index = 0;
        return result;
    }

    int lowIndex = 0;
    int highIndex = index->size-1;
    
    while(1) {
        // base case 1 (we end up with 1 index in our partition)
        if(lowIndex == highIndex) {
            // no need to calculate midpoint; we've landed on the last possible value
            struct Entry finalValue = index->entries[lowIndex];
            if (finalValue.key == key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = lowIndex;
                return result;
            }
            else {
                int insertionIndex = finalValue.key > key ? lowIndex : lowIndex + 1;
                struct BSResult result;
                result.found = FALSE;
                result.index = insertionIndex;
                return result;
            }
        }
        // base case 2 (we end up with 2 indices in our partition)
        else if (lowIndex == highIndex-1) {

            // Look for match on either of the two entries
            if (key == index->entries[lowIndex].key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = lowIndex;
                return result;
            }
            else if (key == index->entries[highIndex].key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = highIndex;
                return result;
            }

            // If the key we're looking for is higher than the highIndex, then it doesn't exist in the index and we need to insert it at highIndex+1 (which would incur moving the later elements if they exist)
            else if (key > index->entries[highIndex].key) {
                struct BSResult result;
                result.found = FALSE;
                result.index = highIndex + 1;
                return result;
            }

            // Otherwise, the key isn't found and we need to decide which index is closest as it will become the new owner
            float lowDiff = abs(key - index->entries[lowIndex].key);
            float highDiff = abs(index->entries[highIndex].key - key);

            if(lowDiff < highDiff) {  // low index is closer, so use that
                struct BSResult result;
                result.found = FALSE;
                result.index = lowIndex;
                return result;
            }
            else {  // high index is closer, so use that
                struct BSResult result;
                result.found = FALSE;
                result.index = highIndex;
                return result;
            }
        }

        // We have more than 1 or 2 elements in this partition so we pick a midpoint and repeat with the appropriate partition wrt that midpoint
        int midIndex = lowIndex + (highIndex-lowIndex) / 2;  
        struct Entry midValue = index->entries[midIndex];

        // We've picked our midpoint so check 3 things for a match: the midpoint itself, the low partition and the high partition
        if (midValue.key == key) {
            struct BSResult result;
            result.found = TRUE;
            result.index = midIndex;
            return result;
        }
        // Match is in the low partition, excluding the midpoint
        else if(midValue.key > key) {
            highIndex = midIndex - 1;
            continue;
        }
        // Match is in the high partition, excluding the midpoint
        else if(midValue.key < key) {
            lowIndex = midIndex + 1;
            continue;
        }
    }
}

void init(struct Index *index, int initialCapacity) {
    struct Entry *entries = malloc(initialCapacity * sizeof(struct Entry));
    index->size = 0;
    index->entries = entries;
    index->capacity = initialCapacity;
}

void destroy(struct Index *index) {
    free(index->entries);
}

void printIndex(struct Index *index) {
    printf("Index contents...\n");
    struct Entry *entries = index->entries;
    for(int i=0; i<index->size; i++) {
        printf("Key: %d, Value: %s, Size: %d\n", entries[i].key, (char*)(entries[i].value), entries[i].size);
    }
}


static struct Entry *reallocate(struct Index *index) {
    // Create new dynamic array with double the size of existing
    int newCapacity = index->capacity * 2;
    struct Entry *newEntries = malloc(newCapacity * sizeof(struct Entry));

    // Copy over elements
    struct Entry *oldEntries = index->entries;
    for (int i=0; i<index->size; i++) {
        newEntries[i] = oldEntries[i];
    }
    
    // Update index
    index->entries = newEntries;
    index->capacity = newCapacity;

    return NULL;
}

void insert(struct Index *index, int key, void *value, int size) {
    struct BSResult result = binarySearch(index, key);
    if (result.found == TRUE) {
        // TODO for now we aren't handling duplicate keys
        printf("ERROR: Returning early because we have a duplicate key (not yet handled)\n");
        return;
    }

    if (index->size == index->capacity) {
        reallocate(index);
    }

    int insertionIndex = result.index;

    struct Entry *entries = index->entries;

    if(entries[insertionIndex].populated == TRUE) {
        // Shunt entries at the insertion index or higher, up by one
        // We need to do this in reverse order to avoid clobbering the entry above this one (if we did it in increasing index order)
        for (int i=(index->capacity)-1; i>=insertionIndex; i--) {
            if (entries[i].populated == TRUE) {
                // fill new slot
                entries[i+1].populated = TRUE;
                entries[i+1].key = entries[i].key; 
                entries[i+1].value = entries[i].value;
                entries[i+1].size = entries[i].size;
                // mark old slot as empty
                entries[i].populated = FALSE;
            }
        }
    }

    entries[insertionIndex].populated = TRUE;
    entries[insertionIndex].value = value;
    entries[insertionIndex].key = key;
    entries[insertionIndex].size = size;

    index->size++;
}

struct GetResult get(struct Index *index, int key) {
    struct BSResult res = binarySearch(index, key);
    struct GetResult getResult;
    if (res.found == TRUE) {
        getResult.entries = &index->entries[res.index];
        getResult.size = 1;
    }
    else {
        getResult.entries = NULL;
        getResult.size = 0;
    }
    return getResult;
}


