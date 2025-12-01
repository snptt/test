//
//  V.h
//  test
//
//  Created by BoBo W on 2025/7/17.
//

#ifndef V_H
#define V_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <arm_neon.h>
#include <cmph.h>
#include "he.h"

#define MAX_WORDS 3000000
#define MAX_WORD_LEN 100
#define MAX_DIM 500
#define HASH_SIZE 3000017
#define CACHE_EXT ".bin.cache"



//typedef struct {
//    char word[MAX_WORD_LEN];
////    char *word;
//    float norm;
//    size_t vec_offset;
//} VWordEntry;
typedef struct {
//    char *word;
//    size_t word_offset;
    uint32_t fingerprint;
    float norm;
    size_t vec_offset;
} VWord;
//typedef struct {
//    char word[MAX_WORD_LEN];
//} Word;

typedef struct {
    int index;
    float similarity;
} HeapItem;

typedef struct {
    VWord *entries;
//    char **wordlist;
//    int *hashTable;
    cmph_t *hash;
    int num_words;
    int vec_dim;
    char *vec_data;  // 改为 char* 以支持字节偏移
    char *word_data;
    void *mapped_base;
    size_t mapped_size;
    int cache_fd;
} VectorDB;

typedef struct {
    HeapItem *words;
    char wordstr[10][MAX_WORD_LEN];
    char content[256];
} Voutput;

typedef struct {
    const VectorDB db;
    Voutput output;
} VRES;

// 最小堆操作
void heapify_down(HeapItem *heap, int heap_size, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap_size && heap[left].similarity < heap[smallest].similarity)
        smallest = left;
    if (right < heap_size && heap[right].similarity < heap[smallest].similarity)
        smallest = right;

    if (smallest != i) {
        HeapItem temp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = temp;
        heapify_down(heap, heap_size, smallest);
    }
}

void heap_replace(HeapItem *heap, int heap_size, HeapItem item) {
    heap[0] = item;
    heapify_down(heap, heap_size, 0);
}

//// 哈希函数
//unsigned int hash(const char *str) {
//    unsigned int h = 5381;
//    int c;
//    while ((c = *str++)) {
//        h = ((h << 5) + h) ^ c;
//    }
//    return h % HASH_SIZE;
//}

// 从文本文件创建二进制缓存
int create_vector_cache(const char *text_file, const char *cache_file,
                        VWord **entries, char ***wordlist, int *num_words, int *vec_dim, size_t *word_data) {
    FILE *tfile = fopen(text_file, "r");
    if (!tfile) {
        perror("Text file open failed");
        return 0;
    }

    // 读取头部信息
    char header[256];
    if (!fgets(header, sizeof(header), tfile)) {
        fclose(tfile);
        return 0;
    }
    
    // 解析词数和维度
    if (sscanf(header, "%d %d", num_words, vec_dim) != 2) {
        fprintf(stderr, "Invalid header format\n");
        fclose(tfile);
        return 0;
    }
    
    if (*num_words <= 0 || *vec_dim <= 0 || *vec_dim > MAX_DIM) {
        fprintf(stderr, "Invalid dimensions: words=%d, dim=%d\n", *num_words, *vec_dim);
        fclose(tfile);
        return 0;
    }

    FILE *cfile = fopen(cache_file, "wb");
    if (!cfile) {
        perror("Cache file creation failed");
        fclose(tfile);
        return 0;
    }

    size_t wordoffset = 0;
    // 写入头部信息
    fwrite(num_words, sizeof(int), 1, cfile);
    fwrite(vec_dim, sizeof(int), 1, cfile);
    fwrite(&wordoffset, sizeof(size_t), 1, cfile);

    VWord *local_entries = malloc((*num_words) * sizeof(VWord));
    *wordlist = malloc((*num_words) * sizeof(char*));

    if (!local_entries) {
        perror("Memory allocation failed");
        fclose(tfile);
        fclose(cfile);
        return 0;
    }

    char line[10000];
    int count = 0;
    size_t vec_data_offset = 0;
    const int dim = *vec_dim;

    while (fgets(line, sizeof(line), tfile) && count < *num_words) {
        // 跳过空行
        if (strlen(line) < 5) continue;
        
        char *word_start = line;
        while (*word_start == ' ') word_start++;
        
        // 查找单词结束位置
        char *vector_start = word_start;
        while (*vector_start && *vector_start != ' ') vector_start++;
        if (*vector_start == '\0') continue;
        
        // 提取单词
        size_t word_len = vector_start - word_start;
        if (word_len >= MAX_WORD_LEN) word_len = MAX_WORD_LEN - 1;
        (*wordlist)[count] = calloc(word_len+1, sizeof(char));
        
        strncpy((*wordlist)[count], word_start, word_len);
        (*wordlist)[count][word_len] = '\0';
        local_entries[count].fingerprint = compute_fingerprint((*wordlist)[count], word_len);
        
        // 解析向量
        float vector[MAX_DIM];
        int current_dim = 0;
        char *token = strtok(vector_start, " \t\n");
        
        while (token && current_dim < dim) {
            vector[current_dim] = strtof(token, NULL);
            token = strtok(NULL, " \t\n");
            current_dim++;
        }
        
        if (current_dim != dim) {
            fprintf(stderr, "Dimension mismatch at word %d: expected %d, got %d\n",
                    count, dim, current_dim);
            fclose(tfile);
            fclose(cfile);
            free(local_entries);
            return 0;
        }
        
        // 计算范数
        float norm = 0.0f;
        for (int i = 0; i < dim; i++) {
            norm += vector[i] * vector[i];
        }
        local_entries[count].norm = sqrtf(norm);
        local_entries[count].vec_offset = vec_data_offset;
        
        // 写入向量
        fwrite(vector, sizeof(float), dim, cfile);
        vec_data_offset += dim * sizeof(float);
        
        count++;
    }
    
    fwrite(local_entries, sizeof(VWord), (count), cfile);
    wordoffset = ftell(cfile);
    
    // 写入词条信息
    for (int i = 0; i < count; i++) {
        char words[MAX_WORD_LEN]={};
        strncpy(words, (*wordlist)[i], strlen((*wordlist)[i]));
//        local_entries[i].word_offset = ftell(cfile);
        fwrite(words, MAX_WORD_LEN, 1, cfile);
    }
    
    fseek(cfile, sizeof(int)*2, SEEK_SET);
    fwrite(&wordoffset, sizeof(size_t), 1, cfile);
    
    fclose(tfile);
    fclose(cfile);
    
    *entries = local_entries;
    *num_words = count;
    *word_data = wordoffset;
    return 1;
}

// 获取系统页大小
size_t get_page_size(void) {
    static size_t page_size = 0;
    if (page_size == 0) {
        page_size = sysconf(_SC_PAGESIZE);
    }
    return page_size;
}
void free_vector_db(VectorDB *db);
// 初始化向量数据库
void init_vector_db(VRES * res, const char *filename, const char *hash_file) {
    char cache_file[256];
    snprintf(cache_file, sizeof(cache_file), "%s%s", filename, CACHE_EXT);
    
    struct stat text_stat, cache_stat;
    int use_cache = 0;
    
    if (stat(filename, &text_stat)) {
        perror("Text file stat failed");
        return ;
    }
    
    if (!stat(cache_file, &cache_stat)) {
        if (cache_stat.st_mtime >= text_stat.st_mtime) {
            use_cache = 1;
        }
    }
    
    VectorDB *db =(VectorDB *) &(res->db);
    if (!db) {
        perror("DB allocation failed");
        return ;
    }
    size_t word_data;
    memset(db, 0, sizeof(VectorDB));
//    use_cache = 0;
    if (!use_cache) {
        printf("Creating new vector cache & hashfile...\n");
        char **key;
        if (!create_vector_cache(filename, cache_file, &db->entries, &(key),
                                &db->num_words, &db->vec_dim, &word_data)) {
            free(db);
            return ;
        }
        free(db->entries);
        // 1. 准备键集合
        unsigned int num = db->num_words;
        
        // 2. 创建向量适配器
        cmph_io_adapter_t *source = cmph_io_vector_adapter(key, num);
    
        // 3. 配置和构建哈希函数
        cmph_config_t *config = cmph_config_new(source);
        cmph_config_set_algo(config, CMPH_CHM); // 选择算法
    
        cmph_t *hash = cmph_new(config);
        free(key);
        cmph_config_destroy(config);
        cmph_io_vector_adapter_destroy(source);
        if (hash == NULL) {
            fprintf(stderr, "Failed to create perfect hash function\n");
            return ;
        }
        // 3. 保存哈希函数到文件
        FILE *mph_file = fopen(hash_file, "wb");
        if (mph_file == NULL) {
            perror("Error opening output file");
            cmph_destroy(hash);
            cmph_io_nlfile_adapter_destroy(source);
            return ;
        }
        cmph_dump(hash, mph_file);
        fclose(mph_file);
        db->hash = hash;
    } else {
        printf("Using existing vector cache & hashfile\n");
        FILE *cfile = fopen(cache_file, "rb");
        if (!cfile) {
            perror("Cache file open failed");
            free(db);
            return ;
        }
        
        // 读取头部
        fread(&db->num_words, sizeof(int), 1, cfile);
        fread(&db->vec_dim, sizeof(int), 1, cfile);
        fread(&word_data, sizeof(size_t), 1, cfile);
        
//        // 分配词条内存
//        db->entries = malloc(db->num_words * sizeof(VWord));
//        if (!db->entries) {
//            perror("Entries allocation failed");
//            fclose(cfile);
//            free(db);
//            return ;
//        }
        
//        // 计算向量数据大小并跳过
//        size_t vec_data_size = (size_t)db->num_words * db->vec_dim * sizeof(float);
//        fseek(cfile, vec_data_size, SEEK_CUR);
//        fread(db->entries, sizeof(VWord), db->num_words, cfile);
        
        fclose(cfile);
        
        // 从文件加载哈希函数
        FILE *f = fopen(hash_file, "r");
        db->hash = cmph_load(f);
        fclose(f);
    }
    
    // 打开缓存用于内存映射
    db->cache_fd = open(cache_file, O_RDONLY);
    if (db->cache_fd == -1) {
        perror("Cache file open for mmap failed");
        free_vector_db(db);
        return ;
    }
    
    // 获取文件大小
    if (fstat(db->cache_fd, &cache_stat)) {
        perror("Cache file stat failed");
        free_vector_db(db);
        return ;
    }
    
    // 映射整个文件
//    size_t page_size = get_page_size();
    size_t offset = 0; // 从文件开头映射
    
    db->mapped_size = cache_stat.st_size;
    db->mapped_base = mmap(NULL, db->mapped_size, PROT_READ, MAP_SHARED,
                           db->cache_fd, offset);
    
    if (db->mapped_base == MAP_FAILED) {
        perror("File mmap failed");
        free_vector_db(db);
        return ;
    }
    
    db->entries = (VWord*) ((char*)db->mapped_base + 2 * sizeof(int) + sizeof(size_t) + db->num_words * db->vec_dim * sizeof(float));
    printf(" %u", db->entries[0].fingerprint);
    printf(" %u", db->entries[1].fingerprint);
    printf(" %u", db->entries[2].fingerprint);
    
    // 设置向量数据指针 (跳过头部)
    db->vec_data = (char*)db->mapped_base + 3 * sizeof(int);
    db->word_data = (char*)db->mapped_base + word_data;
    
    // 构建哈希表
//    db->hashTable = malloc(HASH_SIZE * sizeof(int));
//    if (!db->hashTable) {
//        perror("Hash table allocation failed");
//        free_vector_db(db);
//        return NULL;
//    }
//    memset(db->hashTable, -1, HASH_SIZE * sizeof(int));
//
//    for (int i = 0; i < db->num_words; i++) {
//        unsigned int h = hash(db->entries[i].word);
//        while (db->hashTable[h] != -1) {
//            h = (h + 1) % HASH_SIZE;
//        }
//        db->hashTable[h] = i;
//    }
    
}
// 使用NEON查找最近的k个词
HeapItem* find_k_nearest(const VectorDB *db, const char *query_word, int k, int *result_size) {
    // 查找查询词
//    unsigned int h = hash(query_word);
    int query_idx = cmph_search(db->hash, query_word, (cmph_uint32) strlen(query_word));
//    if(strcmp(query_word, db->entries[query_idx].word))query_idx=-1;
    if(compute_fingerprint(query_word, strlen(query_word))!=db->entries[query_idx].fingerprint)query_idx=-1;
//    while (db->hashTable[h] != -1) {
//        int idx = db->hashTable[h];
//        if (strcmp(db->entries[idx].word, query_word) == 0) {
//            query_idx = idx;
//            break;
//        }
//        h = (h + 1) % HASH_SIZE;
//    }
    
    if (query_idx == -1) {
        fprintf(stderr, "Word not found: %s\n", query_word);
        *result_size = 0;
        return NULL;
    }
    
    const int dim = db->vec_dim;
    const float query_norm = db->entries[query_idx].norm;
    const float *query_vec = (float*)(db->vec_data + db->entries[query_idx].vec_offset);
    
    // 预加载查询向量到NEON寄存器
    float32x4_t query_vectors[dim / 4 + 1];
    int vec_index;
    for (vec_index = 0; vec_index <= dim - 4; vec_index += 4) {
        query_vectors[vec_index/4] = vld1q_f32(query_vec + vec_index);
    }
    
    // 准备最小堆
    HeapItem *heap = malloc(k * sizeof(HeapItem));
    if (!heap) {
        perror("Heap allocation failed");
        *result_size = 0;
        return NULL;
    }
    int heap_size = 0;
    float min_similarity = -1.0f;
    
    // 分批处理以提高缓存效率
    const int BATCH_SIZE = 2048;
    for (int start = 0; start < db->num_words; start += BATCH_SIZE) {
        int end = (start + BATCH_SIZE < db->num_words) ?
                 start + BATCH_SIZE : db->num_words;
        
        for (int idx = start; idx < end; idx++) {
            if (idx == query_idx) continue;
            
            const float *vec = (float*)(db->vec_data + db->entries[idx].vec_offset);
            const float norm = db->entries[idx].norm;
            
            // 使用NEON计算点积
            float32x4_t dot_sum = vdupq_n_f32(0.0f);
            int i;
            
            // 处理完整的4元素块
            for (i = 0; i <= dim - 4; i += 4) {
                float32x4_t v = vld1q_f32(vec + i);
                dot_sum = vmlaq_f32(dot_sum, query_vectors[i/4], v);
            }
            
            // 水平相加
            float dot_product = vaddvq_f32(dot_sum);
            
            // 处理剩余元素
            for (; i < dim; i++) {
                dot_product += query_vec[i] * vec[i];
            }
            
            const float similarity = dot_product / (query_norm * norm);
            
            // 更新最小堆
            if (heap_size < k) {
                heap[heap_size] = (HeapItem){idx, similarity};
                heap_size++;
                
                if (heap_size == k) {
                    // 建堆
                    for (int j = k/2 - 1; j >= 0; j--) {
                        heapify_down(heap, k, j);
                    }
                    min_similarity = heap[0].similarity;
                }
            } else if (similarity > min_similarity) {
                heap_replace(heap, k, (HeapItem){idx, similarity});
                min_similarity = heap[0].similarity;
            }
        }
    }
    
    // 如果没有足够的结果
    *result_size = (heap_size < k) ? heap_size : k;
    
    // 将堆转为有序数组（降序）
    for (int i = *result_size - 1; i > 0; i--) {
        HeapItem temp = heap[0];
        heap[0] = heap[i];
        heap[i] = temp;
        heapify_down(heap, i, 0);
    }
    
    return heap;
}

// 释放资源
void free_vector_db(VectorDB *db) {
    if (db) {
        if (db->mapped_base) munmap(db->mapped_base, db->mapped_size);
        if (db->cache_fd != -1) close(db->cache_fd);
//        if (db->entries) free(db->entries);
//        if (db->hashTable) free(db->hashTable);
        if(db->hash) cmph_destroy(db->hash);
        free(db);
    }
}
//// 类比探索函数
//HeapItem* find_analogy(VectorDB *db, const char *wordA, const char *wordB,
//                      const char *wordC, int k, int *result_size) {
//    // 获取三个词的索引和向量
//    int indices[3] = {-1, -1, -1};
//    const char *words[] = {wordA, wordB, wordC};
//    const float *vectors[3] = {NULL, NULL, NULL};
//    float norms[3] = {0};
//    
//    for (int i = 0; i < 3; i++) {
//        unsigned int h = cmph_search(db->hash, words[i], (cmph_uint32)strlen(words[i]));
////        while (db->hashTable[h] != -1) {
////            int idx = db->hashTable[h];
////            if (strcmp(db->entries[idx].word, words[i]) == 0) {
////                indices[i] = idx;
////                norms[i] = db->entries[idx].norm;
////                vectors[i] = (float*)(db->vec_data + db->entries[idx].vec_offset);
////                break;
////            }
////            h = (h + 1) % HASH_SIZE;
////        }
//        if(strcmp(db->entries[h].word, words[i])==0)indices[i]=h;
//        if (indices[i] == -1) {
//            fprintf(stderr, "Word not found: %s\n", words[i]);
//            *result_size = 0;
//            return NULL;
//        }
//    }
//
//    const int dim = db->vec_dim;
//    
//    // 计算目标向量: vecD = vecB - vecA + vecC
//    float *target_vec = malloc(dim * sizeof(float));
//    if (!target_vec) {
//        perror("Target vector allocation failed");
//        *result_size = 0;
//        return NULL;
//    }
//
//    // 使用NEON加速向量运算
//    for (int i = 0; i < dim; i += 4) {
//        float32x4_t vecA = vld1q_f32(vectors[0] + i);
//        float32x4_t vecB = vld1q_f32(vectors[1] + i);
//        float32x4_t vecC = vld1q_f32(vectors[2] + i);
//        
//        // vecD = vecB - vecA + vecC
//        float32x4_t vecD = vaddq_f32(vsubq_f32(vecB, vecA), vecC);
//        vst1q_f32(target_vec + i, vecD);
//    }
//
//    // 计算目标向量范数
//    float target_norm = 0.0f;
//    for (int i = 0; i < dim; i++) {
//        target_norm += target_vec[i] * target_vec[i];
//    }
//    target_norm = sqrtf(target_norm);
//
//    // 准备最小堆
//    HeapItem *heap = malloc(k * sizeof(HeapItem));
//    if (!heap) {
//        perror("Heap allocation failed");
//        free(target_vec);
//        *result_size = 0;
//        return NULL;
//    }
//    int heap_size = 0;
//    float min_similarity = -1.0f;
//
//    // 分批处理
//    const int BATCH_SIZE = 2048;
//    for (int start = 0; start < db->num_words; start += BATCH_SIZE) {
//        int end = (start + BATCH_SIZE < db->num_words) ?
//                 start + BATCH_SIZE : db->num_words;
//        
//        for (int idx = start; idx < end; idx++) {
//            // 跳过查询词本身
//            if (idx == indices[0] || idx == indices[1] || idx == indices[2])
//                continue;
//            
//            const float *vec = (float*)(db->vec_data + db->entries[idx].vec_offset);
//            const float norm = db->entries[idx].norm;
//            
//            // NEON计算点积
//            float32x4_t dot_sum = vdupq_n_f32(0.0f);
//            int i;
//            for (i = 0; i <= dim - 4; i += 4) {
//                float32x4_t v = vld1q_f32(vec + i);
//                float32x4_t t = vld1q_f32(target_vec + i);
//                dot_sum = vmlaq_f32(dot_sum, t, v);
//            }
//            
//            float dot_product = vaddvq_f32(dot_sum);
//            
//            // 处理剩余元素
//            for (; i < dim; i++) {
//                dot_product += target_vec[i] * vec[i];
//            }
//            
//            const float similarity = dot_product / (target_norm * norm);
//            
//            // 更新最小堆
//            if (heap_size < k) {
//                heap[heap_size] = (HeapItem){idx, similarity};
//                heap_size++;
//                
//                if (heap_size == k) {
//                    for (int j = k/2 - 1; j >= 0; j--) {
//                        heapify_down(heap, k, j);
//                    }
//                    min_similarity = heap[0].similarity;
//                }
//            } else if (similarity > min_similarity) {
//                heap_replace(heap, k, (HeapItem){idx, similarity});
//                min_similarity = heap[0].similarity;
//            }
//        }
//    }
//    
//    free(target_vec);
//    *result_size = (heap_size < k) ? heap_size : k;
//    
//    // 将堆转为有序数组（降序）
//    for (int i = *result_size - 1; i > 0; i--) {
//        HeapItem temp = heap[0];
//        heap[0] = heap[i];
//        heap[i] = temp;
//        heapify_down(heap, i, 0);
//    }
//    
//    return heap;
//}
HeapItem* find_k_nearest_to_vector(VectorDB *db,
                                  const float *target_vec,
                                  int k,
                                   int *result_size);
//// 寻找满足条件的目标位置（改进版）
//int find_target_position(VectorDB *db,
//                         const float *start_vec,
//                         int start_index,
//                         int direction_index,
//                         float *result_vec) {
//    const int dim = db->vec_dim;
//    const float *direction_vec = (float*)(db->vec_data + db->entries[direction_index].vec_offset);
//    
//    // 计算方向向量（从起始位置指向方向词）
//    float *dir_vector = malloc(dim * sizeof(float));
//    for (int i = 0; i < dim; i++) {
//        dir_vector[i] = direction_vec[i] - start_vec[i];
//    }
//    
//    // 计算方向向量长度
//    float dir_magnitude = 0.0f;
//    for (int i = 0; i < dim; i++) {
//        dir_magnitude += dir_vector[i] * dir_vector[i];
//    }
//    dir_magnitude = sqrtf(dir_magnitude);
////    printf("%f",dir_magnitude);
//    // 初始化目标位置
//    memcpy(result_vec, start_vec, dim * sizeof(float));
//    
//    // 尝试不同的移动距离（增加范围和步长）
//    float best_distance = 0.0f;
//    int best_candidate = -1;
//    float best_similarity = -1.0f;
//    
//    // 扩展距离范围：1.0x 到 5.0x
//    for (float distance_factor = 0.4f; distance_factor <= 5.0f; distance_factor += 0.2f) {
//        // 计算目标位置
//        float *target_vec = malloc(dim * sizeof(float));
//        for (int i = 0; i < dim; i++) {
//            target_vec[i] = start_vec[i] + distance_factor * dir_vector[i] / dir_magnitude;
//        }
//        
//        // 在目标位置附近寻找最近的词
//        int result_size;
//        HeapItem *candidates = find_k_nearest_to_vector(db, target_vec, 10, &result_size);
//        
////        printf("Distance: %f\n",distance_factor);
////        for (int i = 0; i < result_size; i++) {
////            printf("%s\n",db->entries[candidates[i].index].word);
////        }
//        
//        if (candidates && result_size > 0) {
//            // 检查是否满足条件：不能包含起始词
//            int valid = 1;
//            int direction_found = 0;
//            int start_found = 0;
//            
//            for (int i = 0; i < result_size; i++) {
//                // 跳过自身比较
//                if (candidates[i].index == direction_index) {
//                    direction_found = 1;
//                    continue;
//                }
////                printf("%f\n",candidates[i].similarity);
//                // 检查是否包含起始词
//                if (candidates[i].index == start_index && i<2) {
//                    start_found = 1;
//                    break;
//                }
//            }
//            // 找到满足条件的候选词：包含方向词且不包含起始词
//            if (valid && direction_found && !start_found) {
//                for(int i=0;i<result_size;i++){
//                    // 选择相似度最高的候选词
//                    if (candidates[i].index!=direction_index &&candidates[i].index!=start_index && candidates[i].similarity > best_similarity) {
//                        best_similarity = candidates[i].similarity;
//                        best_candidate = candidates[i].index;
//                        best_distance = distance_factor;
//                        memcpy(result_vec, target_vec, dim * sizeof(float));
//                        break;
//                    }
//                }
//                
//                free(candidates);
//                free(target_vec);
//                break;
//            }
//            free(candidates);
//        }
//        free(target_vec);
//    }
//    
//    free(dir_vector);
//    return best_candidate;  // 返回最佳候选词的索引
//}
//
//// 在指定向量附近查找最近的词
//HeapItem* find_k_nearest_to_vector(VectorDB *db,
//                                  const float *target_vec,
//                                  int k,
//                                  int *result_size) {
//    const int dim = db->vec_dim;
//    
//    // 计算目标向量范数
//    float target_norm = 0.0f;
//    for (int i = 0; i < dim; i++) {
//        target_norm += target_vec[i] * target_vec[i];
//    }
//    target_norm = sqrtf(target_norm);
//    
//    // 准备最小堆
//    HeapItem *heap = malloc(k * sizeof(HeapItem));
//    if (!heap) {
//        *result_size = 0;
//        return NULL;
//    }
//    int heap_size = 0;
//    float min_similarity = -1.0f;
//    
//    // 分批处理
//    const int BATCH_SIZE = 2048;
//    for (int start = 0; start < db->num_words; start += BATCH_SIZE) {
//        int end = (start + BATCH_SIZE < db->num_words) ?
//                 start + BATCH_SIZE : db->num_words;
//        
//        for (int idx = start; idx < end; idx++) {
//            const float *vec = (float*)(db->vec_data + db->entries[idx].vec_offset);
//            const float norm = db->entries[idx].norm;
//            
//            // 计算相似度
//            float similarity = 0.0f;
//            for (int i = 0; i < dim; i++) {
//                similarity += target_vec[i] * vec[i];
//            }
//            similarity /= (target_norm * norm);
//            
//            // 更新最小堆
//            if (heap_size < k) {
//                heap[heap_size] = (HeapItem){idx, similarity};
//                heap_size++;
//                
//                if (heap_size == k) {
//                    for (int j = k/2 - 1; j >= 0; j--) {
//                        heapify_down(heap, k, j);
//                    }
//                    min_similarity = heap[0].similarity;
//                }
//            } else if (similarity > min_similarity) {
//                heap_replace(heap, k, (HeapItem){idx, similarity});
//                min_similarity = heap[0].similarity;
//            }
//        }
//    }
//    
//    *result_size = (heap_size < k) ? heap_size : k;
//    
//    // 将堆转为有序数组（降序）
//    for (int i = *result_size - 1; i > 0; i--) {
//        HeapItem temp = heap[0];
//        heap[0] = heap[i];
//        heap[i] = temp;
//        heapify_down(heap, i, 0);
//    }
//    
//    return heap;
//}
////方向键
//enum dirr {
//    LEFT,
//    RIGHT,
//    UP,
//    DOWN
//};
//char dirr_index[4][4]={
//    "\xef\x9c\x82",
//    "\xef\x9c\x83",
//    "\xef\x9c\x80",
//    "\xef\x9c\x81"
//};

//// 自动化的向量空间探索（简化交互版）
//void auto_vector_explorer(VectorDB *db, const char *start_word, int mode) {
//    char current_word[MAX_WORD_LEN];
//    strncpy(current_word, start_word, MAX_WORD_LEN);
//    int current_index = -1;
//    
//    // 获取当前词索引
//    unsigned int h = cmph_search(db->hash, current_word, (cmph_uint32) strlen(current_word));
//    if(strcmp(db->entries[h].word, current_word)==0)current_index = h;
//    //    while (db->hashTable[h] != -1) {
////        int idx = db->hashTable[h];
////        if (strcmp(db->entries[idx].word, current_word) == 0) {
////            current_index = idx;
////            break;
////        }
////        h = (h + 1) % HASH_SIZE;
////    }
//    
//    if (current_index == -1) {
//        fprintf(stderr, "起始词未找到: %s\n", start_word);
//        return;
//    }
//    
//    printf("\n=== 向量空间探索: 从 [%s] 开始 ===\n", current_word);
//    printf("输入 'q' 退出，或输入方向词继续探索\n\n");
//    
//    // 首次显示邻居
//    int result_size;
//    HeapItem *neighbors = find_k_nearest(db, current_word, 10, &result_size);
//    if (neighbors && result_size > 0) {
//        printf("当前位置: [%s]\n", current_word);
//        printf("邻居:\n");
//        for (int i = 0; i < result_size; i++) {
//            if (neighbors[i].index == current_index) continue;
//            printf("%2d. %-20s (相似度: %.4f)\n", i+1,
//                   db->entries[neighbors[i].index].word,
//                   neighbors[i].similarity);
//        }
//        free(neighbors);
//    }
//    
//    const float *current_vec = (float*)(db->vec_data + db->entries[current_index].vec_offset);
//    const int dim = db->vec_dim;
//    float *cv = malloc(dim*sizeof(float));
//    for(int i=0;i<dim;i++){
//        cv[i]=current_vec[i];
//    }
//    int direction_index = -1;
//    // 简化交互循环
//    while (1) {
//        printf("\n输入方向词 (或 'q' 退出): \n");
//        char input[MAX_WORD_LEN];
////        if (scanf("%99s", input) != 1) continue;
//        if(fgets(input, MAX_WORD_LEN, stdin)==NULL){
//
//            continue;
//        }
//        int i=0;
//        while (i<MAX_WORD_LEN&&input[i]!='\n')i++;
//        input[i]='\0';
//        
//        // 退出条件
//        if (strcmp(input, "q") == 0 || strcmp(input, "exit") == 0) {
//            printf("探索结束。最终位置: [%s]\n", current_word);
//            break;
//        }
//        
//        float df = 0;
//        int zf = 0;
//        
//        // 查找方向词
//        if(strcmp(input, dirr_index[LEFT])==0){
//            zf = 1;
//            df = -0.5;
//        }else if(strcmp(input, dirr_index[RIGHT])==0){
//            zf = 1;
//            df = 0.5;
//        }else if(strcmp(input, dirr_index[UP])==0){
//            df = -0.5;
//        }else if(strcmp(input, dirr_index[DOWN])==0){
//            df = 0.5;
//        }
//        else{
////            h = hash(input);
////            while (db->hashTable[h] != -1) {
////                int idx = db->hashTable[h];
////                if (strcmp(db->entries[idx].word, input) == 0) {
////                    direction_index = idx;
////                    break;
////                }
////                h = (h + 1) % HASH_SIZE;
////            }
//            h = cmph_search(db->hash, input, (cmph_uint32) strlen(input));
//            if(strcmp(db->entries[h].word, current_word)==0)direction_index = h;
//            
//            if (direction_index == -1) {
//                if(mode==1){
//                    printf("词库中未找到: %s\n", input);
//                    continue;
//                }
//            }
//        }
//        if(mode==1){
//            // 获取当前向量
//            current_vec = (float*)(db->vec_data + db->entries[current_index].vec_offset);
//            
//            // 寻找目标位置
//            float *target_vec = malloc(dim * sizeof(float));
//            int new_index = find_target_position(db, current_vec, current_index,
//                                                 direction_index, target_vec);
//            
//            if (new_index != -1) {
//                // 更新位置
//                strncpy(current_word, db->entries[new_index].word, MAX_WORD_LEN);
//                current_index = new_index;
//                
//                printf("\n移动到新位置: [%s]\n", current_word);
//                
//                // 显示新位置的邻居
//                neighbors = find_k_nearest(db, current_word, 10, &result_size);
//                
//                if (neighbors && result_size > 0) {
//                    printf("新邻居:\n");
//                    for (int i = 0; i < result_size; i++) {
//                        if (neighbors[i].index == current_index) continue;
//                        
//                        // 标记方向词
//                        const char *prefix = (neighbors[i].index == direction_index) ? "→ " : "  ";
//                        
//                        printf("%s%-20s (相似度: %.4f)\n", prefix,
//                               db->entries[neighbors[i].index].word,
//                               neighbors[i].similarity);
//                    }
//                    free(neighbors);
//                }
//            } else {
//                printf("无法找到有效的新位置\n");
//            }
//            free(target_vec);
//        }else{
//            if(direction_index==-1){
//                printf("请指定方向\n");
//                continue;
//            }else if(df==0){
//                printf("方向设置成功. 请按方向键\n");
//                continue;
//
//            }
//            const float *direction_vec = (float*)(db->vec_data + db->entries[direction_index].vec_offset);
//            
//            // 计算方向向量（从起始位置指向方向词）
//            float *dir_vector = malloc(dim * sizeof(float));
//            for (int i = 0; i < dim; i++) {
//                dir_vector[i] = direction_vec[i] /*- cv[i]*/;
//            }
//            
//            // 计算方向向量长度
//            float dir_magnitude = 0.0f;
//            if(zf==0){
//                for (int i = 0; i < dim; i++) {
//                    dir_magnitude += dir_vector[i] * dir_vector[i];
//                }
//                dir_magnitude = sqrtf(dir_magnitude);
//            }
//            if(zf==0){
//                for (int i = 0; i < dim; i++) {
//                    cv[i] += df * dir_vector[i] / dir_magnitude;
//                }
//            }else{
//                for (int i = 0; i < dim; i++) {
//                    cv[i] += df * dir_vector[i];
//                }
//            }
//            free(dir_vector);
//            // 在目标位置附近寻找最近的词
//            int result_size;
//            HeapItem *circum = find_k_nearest_to_vector(db, cv, 10, &result_size);
//            if (circum && result_size > 0) {
//                printf("附近:\n");
//                for (int i = 0; i < result_size; i++) {
////                    if (circum[i].index == current_index) continue;
//                    
//                    // 标记方向词
//                    const char *prefix = (circum[i].index == direction_index) ? "→ " : "  ";
//                    
//                    printf("%s%-20s (相似度: %.4f)\n", prefix,
//                           db->entries[circum[i].index].word,
//                           circum[i].similarity);
//                }
//                free(circum);
//            }
//        }
//        
//    }
//    free(cv);
//    printf("=== 探索结束 ===\n\n");
//}
//void _2vector_explorer(VectorDB *db, const char *word1, const char *word2) {
//    char current_word1[MAX_WORD_LEN];
//    strncpy(current_word1, word1, MAX_WORD_LEN);
//    int current_index1 = -1;
//    char current_word2[MAX_WORD_LEN];
//    strncpy(current_word2, word2, MAX_WORD_LEN);
//    int current_index2 = -1;
//    
//    // 获取当前词索引
////    unsigned int h = hash(current_word1);
////    while (db->hashTable[h] != -1) {
////        int idx = db->hashTable[h];
////        if (strcmp(db->entries[idx].word, current_word1) == 0) {
////            current_index1 = idx;
////            break;
////        }
////        h = (h + 1) % HASH_SIZE;
////    }
//    unsigned int h = cmph_search(db->hash, current_word1, (cmph_uint32) strlen(current_word1));
//    if(strcmp(db->entries[h].word, current_word1)==0)current_index1 = h;
////    h = hash(current_word2);
////    while (db->hashTable[h] != -1) {
////        int idx = db->hashTable[h];
////        if (strcmp(db->entries[idx].word, current_word2) == 0) {
////            current_index2 = idx;
////            break;
////        }
////        h = (h + 1) % HASH_SIZE;
////    }
//    h = cmph_search(db->hash, current_word2, (cmph_uint32) strlen(current_word2));
//    if(strcmp(db->entries[h].word, current_word2)==0)current_index2 = h;
//    
//    if (current_index1 == -1) {
//        fprintf(stderr, "word1未找到: %s\n", word1);
//        return;
//    }
//    if (current_index2 == -1) {
//        fprintf(stderr, "word2未找到: %s\n", word2);
//        return;
//    }
//    const int dim = db->vec_dim;
//    const float *current_vec1 = (float*)(db->vec_data + db->entries[current_index1].vec_offset);
//    const float *current_vec2 = (float*)(db->vec_data + db->entries[current_index2].vec_offset);
//    float *mid_vector = malloc(dim * sizeof(float));
//    for (int i = 0; i < dim; i++) {
//        mid_vector[i] = (current_vec1[i] + current_vec2[i])/2;
//    }
//    int result_size;
//    HeapItem *circum = find_k_nearest_to_vector(db, mid_vector, 10, &result_size);
//    free(mid_vector);
//    if (circum && result_size > 0) {
//        printf("附近:\n");
//        for (int i = 0; i < result_size; i++) {
//            
//            printf("%-20s (相似度: %.4f)\n",
//                   db->entries[circum[i].index].word,
//                   circum[i].similarity);
//        }
//        free(circum);
//    }
//    
//}

VRES* iniVres(const char* source_file_path, const char * hash_file_path){
    VRES *res = calloc(1, sizeof(VRES));
    init_vector_db(res, source_file_path, hash_file_path);
    return res;
}

void getSimilar(VRES *res, const char* word){
    int k = 10;
    int result_size = 0;
    if(res->output.words)free(res->output.words);
    res->output.words = find_k_nearest(&(res->db), word, k, &result_size);
    if(res->output.words){
        for (int i=0; i<10; i++) {
            strncpy(res->output.wordstr[i], res->db.word_data + res->output.words[i].index*MAX_WORD_LEN, MAX_WORD_LEN);
        }
    }else{
        for (int i=0; i<10; i++) {
            res->output.wordstr[i][0]='\0';
        }
    }
    snprintf(res->output.content, 256, "%s %s %s %s %s %s %s %s %s %s",res->output.wordstr[0],res->output.wordstr[1],res->output.wordstr[2],res->output.wordstr[3],res->output.wordstr[4],res->output.wordstr[5],res->output.wordstr[6],res->output.wordstr[7],res->output.wordstr[8],res->output.wordstr[9]);
//    res->output.content[0]='\0';
}

void cleanVres(VRES *res){
    if(res->output.words)free(res->output.words);
    free_vector_db((VectorDB*)&(res->db));
//    free(res);
}

//// 修改主函数支持探索模式
//int main(int argc, char *argv[]) {
////    if (argc < 4) {
////        fprintf(stderr, "用法:\n");
////        fprintf(stderr, "  单词查询: %s <词向量文件> word <查询词> <k>\n", argv[0]);
////        fprintf(stderr, "  类比查询: %s <词向量文件> analogy <词A> <词B> <词C> <k>\n", argv[0]);
////        fprintf(stderr, "  空间探索: %s <词向量文件> explore <起始词>\n", argv[0]);
////        return 1;
////    }
////
////    const char *filename = argv[1];
////    const char *mode = argv[2];
//    
//    const char *filename = "/Users/bobow/wp/res/vec_testing/wiki-news-300d-1M.vec";
//    const char *hash_file = "/Users/bobow/wp/res/vec_testing/vec_hash.mph";
//    const char *mode = "word";
//    
//    struct timeval start, end;
//    gettimeofday(&start, NULL);
//    
//    VectorDB *db = init_vector_db(filename, hash_file);
//    if (!db) return 1;
//    
//    gettimeofday(&end, NULL);
//    double init_time = (end.tv_sec - start.tv_sec) +
//                      (end.tv_usec - start.tv_usec) / 1000000.0;
//    printf("初始化完成: %.3f 秒\n", init_time);
//    printf("词数: %d, 维度: %d\n", db->num_words, db->vec_dim);
//    
//    gettimeofday(&start, NULL);
//    
//    int result_size = 0;
//    HeapItem *results = NULL;
//    
//    if (strcmp(mode, "word") == 0 /*&& argc == 5*/) {
//        //        const char *query_word = argv[3];
//        //        int k = atoi(argv[4]);
//                
//        const char *query_word = "word";
//        int k = 10;
//        
//        if (k <= 0) {
//            fprintf(stderr, "k必须为正整数\n");
//            free_vector_db(db);
//            return 1;
//        }
//        
//        results = find_k_nearest(db, query_word, k, &result_size);
//        
//        if (results && result_size > 0) {
//            printf("与 '%s' 最接近的 %d 个词:\n", query_word, result_size);
//            for (int i = 0; i < result_size; i++) {
//                printf("%d. %s (相似度: %.4f)\n", i + 1,
//                       db->entries[results[i].index].word,
//                       results[i].similarity);
//            }
//        }
//    }
//    else if (strcmp(mode, "analogy") == 0/* && argc == 7*/) {
//    //        const char *wordA = argv[3];
//    //        const char *wordB = argv[4];
//    //        const char *wordC = argv[5];
//    //        int k = atoi(argv[6]);
//        const char *wordA = "cloud";
//        const char *wordB = "rain";
//        const char *wordC = "wedding";
//        int k = 5;
//
//        if (k <= 0) {
//            fprintf(stderr, "k必须为正整数\n");
//            free_vector_db(db);
//            return 1;
//        }
//
//        results = find_analogy(db, wordA, wordB, wordC, k, &result_size);
//
//        if (results && result_size > 0) {
//            printf("类比: %s : %s :: %s : ?\n", wordA, wordB, wordC);
//            printf("最可能的 %d 个结果:\n", result_size);
//            for (int i = 0; i < result_size; i++) {
//                printf("%d. %s (匹配度: %.4f)\n", i + 1,
//                       db->entries[results[i].index].word,
//                       results[i].similarity);
//            }
//        }
//    }
//    else if (strcmp(mode, "explore") == 0/* && argc == 4*/) {
////        const char *start_word = argv[3];
//        const char *start_word = "man";
////        auto_vector_explorer(db, start_word, 1);
//        _2vector_explorer(db, "man", "man");
//    }
//    else {
//        fprintf(stderr, "无效的参数或模式\n");
//        free_vector_db(db);
//        return 1;
//    }
//    
//    free_vector_db(db);
//    return 0;
//}


#endif
