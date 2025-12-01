//
//  pq.h
//  test
//
//  Created by BoBo W on 2025/7/23.
//

//V1
/*
#ifndef pq_H
#define pq_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <limits.h>

#define CAPACITY 50
#define BATCH_SIZE 256
#define NUM_ELEMENTS 100000

// 比较函数类型定义
typedef int (*CompareFunc)(const void*, const void*);

// 优先队列结构体（最小堆实现）
typedef struct {
    void** data;          // 通用指针数组
    int size;             // 当前元素数量
    int maxIndex;         // 当前最大值索引
    CompareFunc compare;  // 自定义比较函数
} PriorityQueue;

// 初始化优先队列
PriorityQueue* createPriorityQueue(CompareFunc comp) {
    PriorityQueue* q = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    q->data = (void**)malloc(CAPACITY * sizeof(void*));
    q->size = 0;
    q->maxIndex = -1;  // 初始无最大值
    q->compare = comp;
    return q;
}

// 释放优先队列
void freePriorityQueue(PriorityQueue* q) {
    free(q->data);
    free(q);
}

// 交换元素
static inline void swap(void** a, void** b) {
    void* temp = *a;
    *a = *b;
    *b = temp;
}

// 上浮调整（插入时使用）
static void siftUp(PriorityQueue* q, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        
        // 使用自定义比较函数
        if (q->compare(q->data[parent], q->data[index]) <= 0)
            break;
        
        swap(&q->data[parent], &q->data[index]);
        
        // 更新最大值索引
        if (q->maxIndex == parent) {
            q->maxIndex = index;
        } else if (q->maxIndex == index) {
            q->maxIndex = parent;
        }
        
        index = parent;
    }
}

// 下沉调整（删除时使用）
static void siftDown(PriorityQueue* q, int index) {
    int minIndex = index;
    
    while (1) {
        int left = 2 * index + 1;
        int right = left + 1;
        
        // 使用自定义比较函数
        if (left < q->size &&
            q->compare(q->data[left], q->data[minIndex]) < 0) {
            minIndex = left;
        }
        
        if (right < q->size &&
            q->compare(q->data[right], q->data[minIndex]) < 0) {
            minIndex = right;
        }
        
        if (minIndex == index) break;
        
        swap(&q->data[index], &q->data[minIndex]);
        
        // 更新最大值索引
        if (q->maxIndex == index) {
            q->maxIndex = minIndex;
        } else if (q->maxIndex == minIndex) {
            q->maxIndex = index;
        }
        
        index = minIndex;
    }
}

static void findMax(PriorityQueue* q);

// 入队操作 - 保存最小的CAPACITY个元素
bool enqueue(PriorityQueue* q, void* value) {
    if (q->size >= CAPACITY) {
        // 队列已满，只有当新元素小于当前最大值时才替换
        if (q->compare(value, q->data[q->maxIndex]) >= 0) {
            return false;
        }
        
        // 替换最大值位置的元素
        void* oldMax = q->data[q->maxIndex];
        q->data[q->maxIndex] = value;
        
        // 调整堆结构
        // 由于替换的是最大值，新值可能比父节点小，需要上浮
        siftUp(q, q->maxIndex);
        
        // 也可能比子节点大，需要下沉
        siftDown(q, q->maxIndex);
        
        // 重新查找最大值（因为堆结构已改变）
        findMax(q);
        
        return true;
    }
    
    // 队列未满，插入新元素
    q->data[q->size] = value;
    
    // 更新最大值索引
    if (q->maxIndex == -1 ||
        q->compare(value, q->data[q->maxIndex]) > 0) {
        q->maxIndex = q->size;
    }
    
    // 上浮调整维持堆性质
    siftUp(q, q->size);
    q->size++;
    
    return true;
}

// 查找最大值（内部使用）
static void findMax(PriorityQueue* q) {
    if (q->size == 0) {
        q->maxIndex = -1;
        return;
    }
    
    q->maxIndex = 0;
    for (int i = 1; i < q->size; i++) {
        if (q->compare(q->data[i], q->data[q->maxIndex]) > 0) {
            q->maxIndex = i;
        }
    }
}

// 获取最大值
void* getMax(PriorityQueue* q) {
    if (q->size == 0) {
        return NULL;
    }
    
    // 确保最大值索引有效
    if (q->maxIndex < 0 || q->maxIndex >= q->size) {
        findMax(q);
    }
    
    return q->data[q->maxIndex];
}

// 批量入队优化
void batchEnqueue(PriorityQueue* q, void** values, int count) {
    // 阶段1: 快速填充队列
    if (q->size < CAPACITY) {
        int toFill = CAPACITY - q->size;
        if (toFill > count) toFill = count;
        
        for (int i = 0; i < toFill; i++) {
            enqueue(q, values[i]);
        }
        
        values += toFill;
        count -= toFill;
    }
    
    // 阶段2: 批量处理剩余元素
    if (count <= 0) return;
    
    // 获取当前最小值
    void* minValue = q->data[0];
    
    for (int i = 0; i < count; i++) {
        // 只处理大于最小值的元素
        if (q->compare(values[i], minValue) > 0) {
            // 替换堆顶
            void* oldMin = q->data[0];
            q->data[0] = values[i];
            
            // 更新最大值
            if (q->maxIndex == 0 ||
                q->compare(values[i], q->data[q->maxIndex]) > 0) {
                q->maxIndex = 0;
            }
            
            // 下沉调整
            siftDown(q, 0);
            
            // 更新最小值引用
            minValue = q->data[0];
            
            // 如果被替换的是最大值，需要重新查找
            if (oldMin == q->data[q->maxIndex]) {
                findMax(q);
            }
        }
    }
}

// 出队操作（移除并返回最小值）
void* dequeue(PriorityQueue* q) {
    if (q->size == 0) {
        return NULL;
    }
    
    void* min = q->data[0];
    q->size--;
    
    if (q->size > 0) {
        // 将最后一个元素移到堆顶
        q->data[0] = q->data[q->size];
        
        // 如果被移除的是最大值，需要重新查找
        if (q->maxIndex == q->size) {
            q->maxIndex = 0;
            findMax(q);
        }
        // 如果移动的是最大值，更新索引
        else if (q->maxIndex == q->size) {
            q->maxIndex = 0;
        }
        
        // 下沉调整
        siftDown(q, 0);
    } else {
        q->maxIndex = -1;
    }
    
    return min;
}

// 查看队首元素（不移除）
void* peek(PriorityQueue* q) {
    if (q->size == 0) {
        return NULL;
    }
    return q->data[0];
}

// 检查队列是否为空
bool isEmpty(PriorityQueue* q) {
    return q->size == 0;
}

// 重置队列（清空元素）
void resetQueue(PriorityQueue* q) {
    q->size = 0;
    q->maxIndex = -1;
}

// 打印队列内容
void printQueue(PriorityQueue* q, void (*printFunc)(void*)) {
    printf("PriorityQueue[%d/%d]:\n", q->size, CAPACITY);
    if(isEmpty(q)){
        printf("Empty");
    }else{
        printf("Min: ");
        printFunc(peek(q));
        printf("Max: ");
        printFunc(getMax(q));
        
        printf("Elements: ");
        for (int i = 0; i < q->size; i++) {
            printFunc(q->data[i]);
            printf(" ");
        }
    }
    printf("\n");
}

//// 示例比较函数：整数比较
//int intCompare(const void* a, const void* b) {
//    int x = *(const int*)a;
//    int y = *(const int*)b;
//    return (x > y) - (x < y);
//}

// 示例打印函数：整数打印
void intPrint(void* data) {
    printf("%d", *(int*)data);
}

//// 主函数：性能测试
//int main() {
//    // 创建优先队列
//    PriorityQueue* q = createPriorityQueue(intCompare);
//    
//    // 生成测试数据
//    int* data = (int*)malloc(NUM_ELEMENTS * sizeof(int));
//    int* dataPtrs = (int**)malloc(NUM_ELEMENTS * sizeof(int*));
//    srand(time(NULL));
//    
//    for (int i = 0; i < NUM_ELEMENTS; i++) {
//        data[i] = rand() % 1000000;
//        dataPtrs[i] = &data[i];
//    }
//    
//    // 输出缓冲区
//    void* output[CAPACITY];
//    
//    // 性能测试
//    clock_t start = clock();
//    
//    // 模拟10次完整循环
//    for (int cycle = 0; cycle < 10; cycle++) {
//        // 更新数据（模拟值变化）
//        for (int i = 0; i < NUM_ELEMENTS; i++) {
//            data[i] = (data[i] * 13 + 17) % 1000000;
//        }
//        
//        // 批量入队
//        batchEnqueue(q, (void**)dataPtrs, NUM_ELEMENTS);
//        
//        // 获取并打印最大值
//        int* maxVal = (int*)getMax(q);
//        printf("Cycle %d - Max value: %d\n", cycle, *maxVal);
//        
//        // 连续出队直到队列为空
//        int count = 0;
//        while (!isEmpty(q)) {
//            output[count++] = dequeue(q);
//        }
//        
//        // 验证出队顺序
//        for (int i = 1; i < count; i++) {
//            if (*(int*)output[i] < *(int*)output[i-1]) {
//                printf("Error: Invalid order at %d\n", i);
//                break;
//            }
//        }
//        
//        // 重置队列准备下一轮
//        resetQueue(q);
//    }
//    
//    clock_t end = clock();
//    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
//    
//    printf("\n===== Performance Results =====\n");
//    printf("Total elements processed: %d million\n", 10 * NUM_ELEMENTS / 1000000);
//    printf("Total time: %.4f seconds\n", elapsed);
//    printf("Time per cycle: %.4f ms\n", elapsed * 1000 / 10);
//    printf("Elements per second: %.2f million\n",
//          (10.0 * NUM_ELEMENTS) / (elapsed * 1000000));
//    
//    // 清理资源
//    free(data);
//    free(dataPtrs);
//    freePriorityQueue(q);
//    return 0;
//}

#endif

*/

//V2
#ifndef pq_H
#define pq_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <limits.h>

#define CAPACITY 50
#define BATCH_SIZE 256
#define NUM_ELEMENTS 100000

// 比较函数类型定义
typedef int (*CompareFunc)(const void*, const void*);

// 优先队列结构体（最小堆实现）
typedef struct {
    void** data;          // 通用指针数组
    int size;             // 当前元素数量
    int maxIndex;         // 当前最大值索引
    CompareFunc compare;  // 自定义比较函数
    
    // 新增：手动插入的标记数组
    bool* manuallyInserted; // 标记哪些元素是手动插入的
    void** manualQueue;     // 手动插入元素的队列（FIFO）
    int manualFront;        // 手动队列前端
    int manualRear;         // 手动队列后端
    int manualSize;         // 手动队列大小
} PriorityQueue;

// 初始化优先队列
PriorityQueue* createPriorityQueue(CompareFunc comp) {
    PriorityQueue* q = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    q->data = (void**)malloc(CAPACITY * sizeof(void*));
    q->manuallyInserted = (bool*)malloc(CAPACITY * sizeof(bool));
    q->manualQueue = (void**)malloc(CAPACITY * sizeof(void*));
    q->size = 0;
    q->maxIndex = -1;  // 初始无最大值
    q->compare = comp;
    q->manualFront = 0;
    q->manualRear = 0;
    q->manualSize = 0;
    
    // 初始化手动插入标记
    for (int i = 0; i < CAPACITY; i++) {
        q->manuallyInserted[i] = false;
    }
    
    return q;
}

// 释放优先队列
void freePriorityQueue(PriorityQueue* q) {
    free(q->data);
    free(q->manuallyInserted);
    free(q->manualQueue);
    free(q);
}

// 交换元素
static inline void swap(void** a, void** b) {
    void* temp = *a;
    *a = *b;
    *b = temp;
}

// 交换标记
static inline void swapBool(bool* a, bool* b) {
    bool temp = *a;
    *a = *b;
    *b = temp;
}

// 上浮调整（插入时使用）
static void siftUp(PriorityQueue* q, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        
        // 手动插入的元素不需要参与堆调整
        if (q->manuallyInserted[index] || q->manuallyInserted[parent]) {
            break;
        }
        
        // 使用自定义比较函数
        if (q->compare(q->data[parent], q->data[index]) <= 0)
            break;
        
        swap(&q->data[parent], &q->data[index]);
        swapBool(&q->manuallyInserted[parent], &q->manuallyInserted[index]);
        
        // 更新最大值索引
        if (q->maxIndex == parent) {
            q->maxIndex = index;
        } else if (q->maxIndex == index) {
            q->maxIndex = parent;
        }
        
        index = parent;
    }
}

// 下沉调整（删除时使用）
static void siftDown(PriorityQueue* q, int index) {
    int minIndex = index;
    
    while (1) {
        int left = 2 * index + 1;
        int right = left + 1;
        
        // 手动插入的元素不需要参与堆调整
        if (q->manuallyInserted[index]) {
            break;
        }
        
        // 使用自定义比较函数
        if (left < q->size && !q->manuallyInserted[left] &&
            q->compare(q->data[left], q->data[minIndex]) < 0) {
            minIndex = left;
        }
        
        if (right < q->size && !q->manuallyInserted[right] &&
            q->compare(q->data[right], q->data[minIndex]) < 0) {
            minIndex = right;
        }
        
        if (minIndex == index) break;
        
        swap(&q->data[index], &q->data[minIndex]);
        swapBool(&q->manuallyInserted[index], &q->manuallyInserted[minIndex]);
        
        // 更新最大值索引
        if (q->maxIndex == index) {
            q->maxIndex = minIndex;
        } else if (q->maxIndex == minIndex) {
            q->maxIndex = index;
        }
        
        index = minIndex;
    }
}

static void findMax(PriorityQueue* q);

// 入队操作 - 保存最小的CAPACITY个元素
bool enqueue(PriorityQueue* q, void* value) {
    if (q->size >= CAPACITY) {
        // 队列已满，只有当新元素小于当前最大值时才替换
        if (q->compare(value, q->data[q->maxIndex]) >= 0) {
            return false;
        }
        
        // 替换最大值位置的元素
        void* oldMax = q->data[q->maxIndex];
        q->data[q->maxIndex] = value;
        q->manuallyInserted[q->maxIndex] = false; // 新元素不是手动插入的
        
        // 调整堆结构
        // 由于替换的是最大值，新值可能比父节点小，需要上浮
        siftUp(q, q->maxIndex);
        
        // 也可能比子节点大，需要下沉
        siftDown(q, q->maxIndex);
        
        // 重新查找最大值（因为堆结构已改变）
        findMax(q);
        
        return true;
    }
    
    // 队列未满，插入新元素
    q->data[q->size] = value;
    q->manuallyInserted[q->size] = false; // 新元素不是手动插入的
    
    // 更新最大值索引
    if (q->maxIndex == -1 ||
        q->compare(value, q->data[q->maxIndex]) > 0) {
        q->maxIndex = q->size;
    }
    
    // 上浮调整维持堆性质
    siftUp(q, q->size);
    q->size++;
    
    return true;
}

void batchEnqueue(PriorityQueue* q, void** values, int count) {
    // 阶段1: 快速填充队列
    if (q->size < CAPACITY) {
        int toFill = CAPACITY - q->size;
        if (toFill > count) toFill = count;
        
        for (int i = 0; i < toFill; i++) {
            enqueue(q, values[i]);
        }
        
        values += toFill;
        count -= toFill;
    }
    
    // 阶段2: 批量处理剩余元素
    if (count <= 0) return;
    
    // 获取当前最小值
    void* minValue = q->data[0];
    
    for (int i = 0; i < count; i++) {
        // 只处理大于最小值的元素
        if (q->compare(values[i], minValue) > 0) {
            // 替换堆顶
            void* oldMin = q->data[0];
            q->data[0] = values[i];
            
            // 更新最大值
            if (q->maxIndex == 0 ||
                q->compare(values[i], q->data[q->maxIndex]) > 0) {
                q->maxIndex = 0;
            }
            
            // 下沉调整
            siftDown(q, 0);
            
            // 更新最小值引用
            minValue = q->data[0];
            
            // 如果被替换的是最大值，需要重新查找
            if (oldMin == q->data[q->maxIndex]) {
                findMax(q);
            }
        }
    }
}

// 查找最大值（内部使用）
static void findMax(PriorityQueue* q) {
    if (q->size == 0) {
        q->maxIndex = -1;
        return;
    }
    
    q->maxIndex = 0;
    for (int i = 1; i < q->size; i++) {
        // 跳过手动插入的元素
        if (!q->manuallyInserted[i] &&
            q->compare(q->data[i], q->data[q->maxIndex]) > 0) {
            q->maxIndex = i;
        }
    }
}

// 获取最大值
void* getMax(PriorityQueue* q) {
    if (q->size == 0) {
        return NULL;
    }
    
    // 确保最大值索引有效
    if (q->maxIndex < 0 || q->maxIndex >= q->size) {
        findMax(q);
    }
    
    return q->data[q->maxIndex];
}

// 查找元素在队列中的索引（通过指针比较）
int findIndexByPtr(PriorityQueue* q, void* value) {
    for (int i = 0; i < q->size; i++) {
        if (q->data[i] == value) {
            return i;
        }
    }
    return -1;
}

// 手动插入元素到队首
bool manualEnqueue(PriorityQueue* q, void* value) {
    // 如果队列已满，需要先移除一个元素
    if (q->size >= CAPACITY) {
        // 尝试移除最后一个非手动插入的元素
        int lastNormal = -1;
        for (int i = q->size - 1; i >= 0; i--) {
            if (!q->manuallyInserted[i]) {
                lastNormal = i;
                break;
            }
        }
        
        if (lastNormal == -1) {
            // 所有元素都是手动插入的，无法添加新元素
            return false;
        }
        
        // 移除最后一个非手动插入的元素
        for (int i = lastNormal; i < q->size - 1; i++) {
            q->data[i] = q->data[i + 1];
            q->manuallyInserted[i] = q->manuallyInserted[i + 1];
        }
        q->size--;
    }
    
    // 在队首插入新元素
    for (int i = q->size; i > 0; i--) {
        q->data[i] = q->data[i - 1];
        q->manuallyInserted[i] = q->manuallyInserted[i - 1];
    }
    
    q->data[0] = value;
    q->manuallyInserted[0] = true; // 标记为手动插入
    q->size++;
    
    // 添加到手动队列
    if (q->manualSize < CAPACITY) {
        q->manualQueue[q->manualRear] = value;
        q->manualRear = (q->manualRear + 1) % CAPACITY;
        q->manualSize++;
    }
    
    // 更新最大值
    findMax(q);
    
    return true;
}

bool removeElement(PriorityQueue* q, void* value);
bool restoreElement(PriorityQueue* q, void* value);

// 检查元素并根据条件删除或调整位置
bool checkAndAdjust(PriorityQueue* q, void* value) {
    int index = findIndexByPtr(q, value);
    if (index == -1) {
        // 元素不在队列中
        return false;
    }
    
    // 获取当前最大值
    void* maxValue = getMax(q);
    if (maxValue == NULL) {
        return false;
    }
    
    // 比较当前元素值与最大值
    if (q->compare(value, maxValue) > 0) {
        // 值大于最大值，从队列中删除
        removeElement(q, value);
        return true;
    } else if (q->manuallyInserted[index]) {
        // 如果是手动插入的元素，将其恢复到正常位置
        restoreElement(q, value);
        return true;
    } else {
        // 值小于最大值，下沉到合适位置
        siftDown(q, index);
        return true;
    }
}

// 移除指定元素
bool removeElement(PriorityQueue* q, void* value) {
    int index = findIndexByPtr(q, value);
    if (index == -1) {
        return false;
    }
    
    // 从手动队列中移除（如果存在）
    for (int i = 0; i < q->manualSize; i++) {
        int pos = (q->manualFront + i) % CAPACITY;
        if (q->manualQueue[pos] == value) {
            // 从手动队列中移除
            for (int j = i; j < q->manualSize - 1; j++) {
                int curr = (q->manualFront + j) % CAPACITY;
                int next = (q->manualFront + j + 1) % CAPACITY;
                q->manualQueue[curr] = q->manualQueue[next];
            }
            q->manualSize--;
            q->manualRear = (q->manualRear - 1 + CAPACITY) % CAPACITY;
            break;
        }
    }
    
    // 从主队列中移除
    for (int i = index; i < q->size - 1; i++) {
        q->data[i] = q->data[i + 1];
        q->manuallyInserted[i] = q->manuallyInserted[i + 1];
    }
    q->size--;
    
    // 更新最大值索引
    if (q->maxIndex == index) {
        findMax(q);
    } else if (q->maxIndex > index) {
        q->maxIndex--;
    }
    
    return true;
}

// 恢复手动插入的元素到正常位置
bool restoreElement(PriorityQueue* q, void* value) {
    int index = findIndexByPtr(q, value);
    if (index == -1 || !q->manuallyInserted[index]) {
        return false;
    }
    
    // 从手动队列中移除
    for (int i = 0; i < q->manualSize; i++) {
        int pos = (q->manualFront + i) % CAPACITY;
        if (q->manualQueue[pos] == value) {
            // 从手动队列中移除
            for (int j = i; j < q->manualSize - 1; j++) {
                int curr = (q->manualFront + j) % CAPACITY;
                int next = (q->manualFront + j + 1) % CAPACITY;
                q->manualQueue[curr] = q->manualQueue[next];
            }
            q->manualSize--;
            q->manualRear = (q->manualRear - 1 + CAPACITY) % CAPACITY;
            break;
        }
    }
    
    // 取消手动插入标记
    q->manuallyInserted[index] = false;
    
    // 调整元素位置
    siftDown(q, index);
    siftUp(q, index);
    
    // 更新最大值
    findMax(q);
    
    return true;
}

// 出队操作（移除并返回最小值）
void* dequeue(PriorityQueue* q) {
    if (q->size == 0) {
        return NULL;
    }
    
    // 先检查手动插入的元素
    for (int i = 0; i < q->size; i++) {
        if (q->manuallyInserted[i]) {
            void* result = q->data[i];
            removeElement(q, result);
            return result;
        }
    }
    
    // 如果没有手动插入的元素，返回堆顶元素
    void* min = q->data[0];
    q->size--;
    
    if (q->size > 0) {
        // 将最后一个元素移到堆顶
        q->data[0] = q->data[q->size];
        q->manuallyInserted[0] = q->manuallyInserted[q->size];
        
        // 如果被移除的是最大值，需要重新查找
        if (q->maxIndex == q->size) {
            q->maxIndex = 0;
            findMax(q);
        }
        // 如果移动的是最大值，更新索引
        else if (q->maxIndex == q->size) {
            q->maxIndex = 0;
        }
        
        // 下沉调整
        siftDown(q, 0);
    } else {
        q->maxIndex = -1;
    }
    
    return min;
}

// 查看队首元素（不移除）
void* peek(PriorityQueue* q, int *mode) {
    if (q->size == 0) {
        *mode = -1;
        return NULL;
    }
    
    // 先检查手动插入的元素
    for (int i = 0; i < q->size; i++) {
        if (q->manuallyInserted[i]) {
            *mode = 0;
            return q->data[i];
        }
    }
    
    *mode = 1;
    // 如果没有手动插入的元素，返回堆顶元素
    return q->data[0];
}

// 检查队列是否为空
bool isEmpty(PriorityQueue* q) {
    return q->size == 0;
}

// 重置队列（清空元素）
void resetQueue(PriorityQueue* q) {
    q->size = 0;
    q->maxIndex = -1;
    q->manualFront = 0;
    q->manualRear = 0;
    q->manualSize = 0;
    
    // 重置手动插入标记
    for (int i = 0; i < CAPACITY; i++) {
        q->manuallyInserted[i] = false;
    }
}

// 打印队列内容
void printQueue(PriorityQueue* q, void (*printFunc)(void*)) {
    printf("PriorityQueue[%d/%d]:\n", q->size, CAPACITY);
    if(isEmpty(q)){
        printf("Empty");
    }else{
        int mode;
        printf("Min: ");
        printFunc(peek(q,&mode));
        printf("Max: ");
        printFunc(getMax(q));
        
        printf("Elements: ");
        for (int i = 0; i < q->size; i++) {
            if (q->manuallyInserted[i]) {
                printf("[M]");
            }
            printFunc(q->data[i]);
            printf(" ");
        }
    }
    printf("\n");
}

// 打印手动队列内容
void printManualQueue(PriorityQueue* q, void (*printFunc)(void*)) {
    printf("ManualQueue[%d/%d]:\n", q->manualSize, CAPACITY);
    if (q->manualSize == 0) {
        printf("Empty");
    } else {
        for (int i = 0; i < q->manualSize; i++) {
            int pos = (q->manualFront + i) % CAPACITY;
            printFunc(q->manualQueue[pos]);
            printf(" ");
        }
    }
    printf("\n");
}

// 示例打印函数：整数打印
void intPrint(void* data) {
    printf("%d", *(int*)data);
}

#endif
