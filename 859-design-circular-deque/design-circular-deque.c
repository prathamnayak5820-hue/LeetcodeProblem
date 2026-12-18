typedef struct { 
    int* buf; int count; int size;     int front; int rear; } MyCircularDeque; 
MyCircularDeque* myCircularDequeCreate(int k) {     if (k <= 0)  return NULL; 
    MyCircularDeque* obj = (MyCircularDeque*)malloc(sizeof(MyCircularDeque));     if (!obj)  return NULL; 
    obj->buf = (int*)malloc((size_t)k * sizeof(int));     if (!obj->buf) {  free(obj); return NULL; }     obj->count = k;  obj->size = 0;     obj->front = 0;   obj->rear = 0;     return obj; 
} 
bool myCircularDequeIsEmpty(MyCircularDeque* obj) {     if (!obj) return true; 
    return obj->size == 0; 
} 
bool myCircularDequeIsFull(MyCircularDeque* obj) {     if (!obj)  return false; 
    return obj->size == obj->count; 
} 
bool myCircularDequeInsertFront(MyCircularDeque* obj, int value) { 
    if (!obj || myCircularDequeIsFull(obj)) return false;     obj->front = (obj->front - 1 + obj->count) % obj->count;     obj->buf[obj->front] = value; obj->size++;     return true; 
} 
bool myCircularDequeInsertLast(MyCircularDeque* obj, int value) { 
    if (!obj || myCircularDequeIsFull(obj)) return false;     obj->buf[obj->rear] = value;     obj->rear = (obj->rear + 1) % obj->count;     obj->size++; return true; 
} 
bool myCircularDequeDeleteFront(MyCircularDeque* obj) {     if (!obj || myCircularDequeIsEmpty(obj)) return false;     obj->front = (obj->front + 1) % obj->count; 
    obj->size--; return true; 
} 
bool myCircularDequeDeleteLast(MyCircularDeque* obj) {     if (!obj || myCircularDequeIsEmpty(obj))  return false;     obj->rear = (obj->rear - 1 + obj->count) % obj->count;     obj->size--; return true; 
} 
int myCircularDequeGetFront(MyCircularDeque* obj) {     if (!obj || myCircularDequeIsEmpty(obj))  return -1;     return obj->buf[obj->front]; 
} 
int myCircularDequeGetRear(MyCircularDeque* obj) {     if (!obj || myCircularDequeIsEmpty(obj)) return -1;     int lastIdx = (obj->rear - 1 + obj->count) % obj->count;     return obj->buf[lastIdx]; 
} 
void myCircularDequeFree(MyCircularDeque* obj) {     if (!obj) return; 
    free(obj->buf); free(obj); 
} 
 

 
