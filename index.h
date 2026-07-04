#define TRUE 1
#define FALSE 0

struct Entry {
    int populated;
    int key;
    void *value;
    // TODO need size; at the moment we're using char* so we can rely on null terminator on the way out
};

struct Index {
    struct Entry *entries;
    int size;
    int capacity;
};

struct BSResult {
    int found; 
    int index;
};

int naiveHash(char *str);

struct BSResult binarySearch(struct Index *index, int key);

void init(struct Index *index, int initialCapacity);

void destroy(struct Index *index);

void printIndex(struct Index *index);

void insert(struct Index *index, void *value);
