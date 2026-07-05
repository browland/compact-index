#define TRUE 1
#define FALSE 0

struct IndexedValue {
    void *value;
    int size;
};

struct Entry {
    int populated;
    int key;
    int size;
    struct IndexedValue *indexedValues;
};

struct SIndex {
    struct Entry *entries;
    int size;
    int capacity;
};

struct Entry get(struct SIndex *index, int key);

void init(struct SIndex *index, int initialCapacity);

void destroy(struct SIndex *index);

void printIndex(struct SIndex *index);

void insert(struct SIndex *index, int key, void *value, int size);
