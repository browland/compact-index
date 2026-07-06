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
    int capacity;
    struct IndexedValue *indexedValues;
};

struct Index {
    struct Entry *entries;
    int size;
    int capacity;
};

struct Entry get(struct Index *index, int key);

void initIndex(struct Index *index, int initialCapacity);

void destroyIndex(struct Index *index);

void printIndex(struct Index *index);

void insert(struct Index *index, int key, void *value, int size);
