#define TRUE 1
#define FALSE 0

struct Entry {
    int populated;
    int key;
    void *value;
    int size;
};

struct Index {
    struct Entry *entries;
    int size;
    int capacity;
};

struct GetResult {
    struct Entry *entries;
    int size;
};

struct GetResult get(struct Index *index, int key);

void init(struct Index *index, int initialCapacity);

void destroy(struct Index *index);

void printIndex(struct Index *index);

void insert(struct Index *index, int key, void *value, int size);
