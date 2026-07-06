#include <stdio.h>
#include <stdlib.h>
#include "index.h"
#include <string.h>
#include <assert.h>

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
    //
    // In order to calculate low and high offsets of our entries, we should never consider any empty elements at the end.
    // We know there's at least one element as we've already checked for empty above.
    while (index->entries[highIndex].populated == FALSE) {
        // slide highIndex backwards until we hit a populated entry
        highIndex--;
    }

    // Do binary search, considering a smaller range each loop
    while(1) {
        // base case 1 (we end up with 1 index in our partition)
        if(lowIndex == highIndex) {
            // no need to calculate midpoint; we've landed on the last possible value
            struct Entry bestEntry = index->entries[lowIndex];
            if (bestEntry.key == key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = lowIndex;
                return result;
            }
            else {
                int insertionIndex = bestEntry.key > key ? lowIndex : lowIndex + 1;
                struct BSResult result;
                result.found = FALSE;
                result.index = insertionIndex;
                return result;
            }
        }
        // base case 2 (we end up with 2 indices in our partition).
        // TODO Rather than treating this as a base case, maybe we could consider the midpoint as one of the two elements, and then on the next loop we'd have only 1 element and can move logic into that case
        else if (lowIndex == highIndex-1) {

            int lowKey = index->entries[lowIndex].key;
            int highKey = index->entries[highIndex].key;

            // Does the key match the lowIndex entry?
            if (key == index->entries[lowIndex].key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = lowIndex;
                return result;
            }
            // Does the key match the highIndex entry?
            else if (key == index->entries[highIndex].key) {
                struct BSResult result;
                result.found = TRUE;
                result.index = highIndex;
                return result;
            }
            // The key isn't found - the caller may be inserting a new key, so we need to decide on the best index where the key would live, relative to the keys at the two remaining indices.
            // Is the key we're looking for higher than the highIndex?  If so, then it should live at highIndex+1 (and entries at or above this index would get moved up at a later stage).
            else if (key > index->entries[highIndex].key) {
                struct BSResult result;
                result.found = FALSE;
                result.index = highIndex + 1;
                return result;
            }
            // Is the key we're looking for lower than the lowIndex?  If so, then it should live at lowIndex (the key already there would get moved up at a later stage).
            else if (key < index->entries[lowIndex].key) {
                struct BSResult result;
                result.found = FALSE;
                result.index = lowIndex;
                return result;
            }
            // Is the key between the keys at low and high index?
            else if (key > lowKey && key < highKey) {
                struct BSResult result;
                result.found = FALSE;
                result.index = highIndex;
                return result;
            }
        }


        // We still have more than 1 or 2 elements in this partition, so start setting up the next partition by picking the midpoint index
        int midIndex = lowIndex + (highIndex-lowIndex) / 2;  
        struct Entry midValue = index->entries[midIndex];

        // Save time by checking whether the entry at the midpoint is the key we're looking for
        // TODO this probably results in redundant code; means some of the checks we do at the top of the next loop are redundant?
        // But we'd need to ensure we include the midpoint index in the next partition if/when we fix this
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

void initIndex(struct Index *index, int initialCapacity) {
    struct Entry *entries = malloc(initialCapacity * sizeof(struct Entry));
    index->size = 0;
    index->entries = entries;
    index->capacity = initialCapacity;
}

void destroyIndex(struct Index *index) {
    for (int i=0; i<index->size; i++) {
        free(index->entries[i].indexedValues);
    }
    free(index->entries);
}

void printIndex(struct Index *index) {
    printf("Index contents...\n");
    struct Entry *entries = index->entries;
    int lastKey = -1;

    for (int i=0; i<index->size; i++) {
        struct Entry entry = index->entries[i];
        if (entry.populated == FALSE) {
            continue;
        }
        printf("Key: %d, Indexed values size: %d\n", entries[i].key, entry.size);

        struct IndexedValue *values = entry.indexedValues;
        for (int j=0; j<entry.size; j++) {
            printf("\tValue: %s, Size: %d\n", (char*)(values[j].value), values[j].size);
        }

        assert (lastKey == -1 || lastKey < entries[i].key);
        lastKey = entries[i].key;
    }
}

static void reallocateEntries(struct Index *index) {
    // Create new dynamic array with double the size of existing
    int newCapacity = index->capacity * 2;
    struct Entry *newEntries = realloc(index->entries, newCapacity * sizeof(struct Entry));
    if (newEntries == NULL) {
        printf("ERROR: could not reallocate index->entries\n");
        exit(1);
    }

    // Update index (index->size is already correct as we're not adding an entry right now)
    index->entries = newEntries;
    index->capacity = newCapacity;
}

void clearEntry(struct Entry *entry) {
    entry->populated = FALSE;
    entry->key = 0;
    entry->size = 0;
    entry->capacity = 0;
    entry->indexedValues = NULL;
}

void slideEntriesIfCollision(struct Index *index, struct Entry *entries, int insertionIndex, int key) {
    // If the selected index is already populated with another value then we need to slide the values up to allow insertion of new value here
    if(entries[insertionIndex].populated == TRUE && key != entries[insertionIndex].key) {
        // Shunt entries at the insertion index or higher, up by one
        // We need to do this in reverse order to avoid clobbering the entry above this one (if we did it in increasing index order)
        for (int i=(index->capacity)-1; i>=insertionIndex; i--) {
            if (entries[i].populated == TRUE) {
                // fill new slot
                entries[i+1] = entries[i];

                // mark old slot as empty
                clearEntry(&entries[i]);
            }
        }
    }
}

struct IndexedValue *initIndexedValues(struct Entry *entries, int insertionIndex, int key) {
    int initialCapacity = 10;
    entries[insertionIndex].capacity = initialCapacity;
    struct IndexedValue *indexedValues = (struct IndexedValue*)malloc(initialCapacity * sizeof(struct IndexedValue));
    if(indexedValues == NULL) {
        printf("ERROR: Failed to allocate indexedValues for entry %d !\n", key);
        exit(1);
    }
    return indexedValues;
}

struct IndexedValue *reallocateIndexedValuesIfNeeded(struct Entry *entries, struct IndexedValue *indexedValues, int insertionIndex, int valueIndex, int key) {
    // If we intend to insert new value at the last available index in the array, then reallocate, update the entry with the new pointer to indexedValues, and return it
    if (valueIndex == entries[insertionIndex].capacity-1) {
        int newCapacity = entries[insertionIndex].capacity*2;
        indexedValues = realloc(indexedValues, newCapacity*sizeof(struct IndexedValue));
        if (indexedValues == NULL) {
            printf("ERROR: could not realloc indexed values for entry with key %d\n", key);
            exit(1);
        }
        entries[insertionIndex].indexedValues = indexedValues;
        entries[insertionIndex].capacity = newCapacity;
    }
    return indexedValues;
}

void insert(struct Index *index, int key, void *value, int size) {
    // Get index of where values with this key should live
    struct BSResult result = binarySearch(index, key);
    int insertionIndex = result.index;

    // Make room for this new entry if needed
    if (index->size == index->capacity) {
        reallocateEntries(index);
    }

    // array of all entries
    struct Entry *entries = index->entries;

    // The index where we're going to insert may already have a value, and we're taking over that index.  In this case, slide higher entries up to make room.
    slideEntriesIfCollision(index, entries, insertionIndex, key);

    if (entries[insertionIndex].populated == FALSE) {
        index->size++;
    }

    entries[insertionIndex].populated = TRUE;
    entries[insertionIndex].key = key;

    // If this is the first value inserted with this key then we need to dynamically allocate storage for the values
    if (entries[insertionIndex].size == 0) {
        struct IndexedValue *indexedValues = initIndexedValues(entries, insertionIndex, key);
        indexedValues[0].value = value;
        indexedValues[0].size = size;

        entries[insertionIndex].size = 1;
        entries[insertionIndex].indexedValues = indexedValues;
    }
    // Otherwise we're appending this value onto existing indexedValues at this entry
    else {
        struct IndexedValue *indexedValues = entries[insertionIndex].indexedValues;
        int valueIndex = entries[insertionIndex].size;  // We need to add 1 to current size (as we're inserting) but also subtract 1 for 0-indexing
        
        // Check if we need to reallocate indexedValues
        indexedValues = reallocateIndexedValuesIfNeeded(entries, indexedValues, insertionIndex, valueIndex, key);

        indexedValues[valueIndex].value = value;
        indexedValues[valueIndex].size = size;

        entries[insertionIndex].size++;
    }
}

struct Entry get(struct Index *index, int key) {
    struct BSResult res = binarySearch(index, key);
    if (res.found == TRUE) {
        return index->entries[res.index];
    }
    else {
        struct Entry emptyEntry;
        emptyEntry.populated = FALSE;
        emptyEntry.key = 0;
        emptyEntry.size = 0;
        emptyEntry.indexedValues = NULL;
        return emptyEntry;
    }
}

