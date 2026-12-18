typedef struct HashNode { 
    int key;   int value;     struct HashNode* next; 
}   HashNode; 
typedef struct {     HashNode** buckets; 
    int bucketCount; }   MyHashMap; 
static int hashKey(int key, int bucketCount) {     unsigned int ukey = (unsigned int)key;     return (int)(ukey % (unsigned int)bucketCount); 
} 
MyHashMap* myHashMapCreate() { 
    MyHashMap* obj = (MyHashMap*)malloc(sizeof(MyHashMap));     if (!obj)  return NULL;     obj->bucketCount = 1009; 
    obj->buckets = (HashNode**)calloc((size_t)obj->bucketCount, sizeof(HashNode*));     if (!obj->buckets) {free(obj); return NULL; }     return obj; 
} 
void myHashMapPut(MyHashMap* obj, int key, int value) {     if (!obj) return; 
    int idx = hashKey(key, obj->bucketCount);     HashNode* curr = obj->buckets[idx]; 
    while (curr != NULL) { 
        if (curr->key == key) {curr->value = value; return; }         curr = curr->next; 
    }   HashNode* node = (HashNode*)malloc(sizeof(HashNode));     if (!node) return; 
    node->key = key;  node->value = value; node->next = obj->buckets[idx];  obj->buckets[idx] = node; 
} 
int myHashMapGet(MyHashMap* obj, int key) {     if (!obj) return -1; 
    int idx = hashKey(key, obj->bucketCount);     HashNode* curr = obj->buckets[idx];     while (curr != NULL) { 
        if (curr->key == key) return curr->value;         curr = curr->next; 
    }   return -1; 
} 
void myHashMapRemove(MyHashMap* obj, int key) {     if (!obj) return; 
    int idx = hashKey(key, obj->bucketCount); 
    HashNode* curr = obj->buckets[idx];     HashNode* prev = NULL;     while (curr != NULL) {         if (curr->key == key) { 
            if (prev == NULL) obj->buckets[idx] = curr->next;             else prev->next = curr->next; 
            free(curr);  return; 
        }   prev = curr; curr = curr->next; 
    } 
} 
void myHashMapFree(MyHashMap* obj) { 
    if (!obj) return; 
    for (int i = 0; i < obj->bucketCount; i++) {         HashNode* curr = obj->buckets[i];         while (curr != NULL) { 
            HashNode* next = curr->next; 
            free(curr); curr = next; 
        } 
    }   free(obj->buckets); free(obj); 
} 
