//
//  Z.h
//  test
//
//  Created by BoBo W on 2025/7/11.
//

#ifndef Z_H
#define Z_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdint.h>
#include <errno.h>
#include <cmph.h>
#include <openssl/evp.h>

#define maxWordL 60
#define MAGIC_NUMBER 0x53494458
#define MAX_RESULTS 1000
#define MAX_CHAIN_LENGTH 100
#define READ_BUFFER_SIZE (4 * 1024 * 1024)
#define ZRESSENTENCE_SIZE (1024*256)

typedef struct {
    uint32_t magic;
    uint16_t version;
    uint32_t num_lines;      // 使用32位行数
    uint32_t num_words;      // 使用32位单词数
    uint64_t lines_offset;
    uint64_t line_num_offset;
    uint64_t value_offset;
    uint64_t data_end;
} __attribute__((packed)) ZCompactFileHeader;
typedef struct {
    off_t offset;
} __attribute__((packed)) ZCompactLineRecord;
// 索引文件句柄
typedef struct {
    int fd;
    ZCompactFileHeader header;
    size_t file_size;
    void* map;
    const ZCompactLineRecord* lines;
    const uint64_t* value;
} ZIndexFile;
typedef struct ZMemWordEntry {
    char word[maxWordL];
    uint32_t* lines;       // 原始行号列表
    uint32_t count;        // 实际行号数
    uint32_t fingerprint;
} ZMemWordEntry;
typedef struct Zoutput {
    char sentence[ZRESSENTENCE_SIZE];
} Zoutput;
typedef struct {
    const ZIndexFile IndexFile;
    int subfd;
    cmph_t *hash;
    ZMemWordEntry word;
    Zoutput value;
} ZRES;
void cleanZword(ZMemWordEntry *word){
    if(word){
        if(word->lines){
            free(word->lines);
            word->lines = NULL;
        }
    }
}
void cleanZoutput(Zoutput *output){
    output->sentence[0]='\0';
//    if(output){
//        if(output->sentence){
//            free(output->sentence);
//            output->sentence=NULL;
//        }
//    }
}
uint32_t decode_varint(const uint8_t** buffer) {
    uint32_t value = 0;
    int shift = 0;
    uint8_t byte;
    
    do {
        byte = *(*buffer)++;
        value |= (byte & 0x7F) << shift;
        shift += 7;
    } while (byte & 0x80);
    
    return value;
}

void index_open(ZIndexFile *idx, const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Z: Error opening %s: %s\n", filename, strerror(errno));
    }
    
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        fprintf(stderr, "Z: fstat error: %s\n", strerror(errno));
        close(fd);
    }
    size_t file_size = sb.st_size;
    
    void* map = mmap(NULL, file_size, PROT_READ, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        fprintf(stderr, "Z: mmap error: %s\n", strerror(errno));
        close(fd);
    }
    
    ZCompactFileHeader* header = (ZCompactFileHeader*)map;
    if (header->magic != MAGIC_NUMBER) {
        fprintf(stderr, "Z: Invalid magic number: %x (expected %x)\n",
                header->magic, MAGIC_NUMBER);
        munmap(map, file_size);
        close(fd);
    }
    
    printf("Z: Index Header Information (Compact Format):\n");
    printf("  Version: %u\n", header->version);
    printf("  Lines: %u\n", header->num_lines);
    printf("  Words: %u\n", header->num_words);
    printf("  Lines offset: %llu\n", header->lines_offset);
    printf("  Value offset: %llu\n", header->value_offset);
    printf("  Data end: %llu\n", header->data_end);
    printf("  File size: %zu (%.2f MB)\n", file_size, file_size / (1024.0 * 1024.0));
    
    if (!idx) {
        munmap(map, file_size);
        close(fd);
    }
    
    idx->fd = fd;
    idx->header = *header;
    idx->file_size = file_size;
    idx->map = map;
    idx->lines = (ZCompactLineRecord*)((char*)map + header->lines_offset);
    idx->value = (uint64_t*)((char*)map + header->value_offset);
}

void index_close(ZIndexFile* idx) {
    if (idx) {
        if (idx->map) {
            munmap(idx->map, idx->file_size);
        }
        if (idx->fd != -1) {
            close(idx->fd);
        }
        free(idx);
    }
}

uint32_t* decode_line_list(const uint8_t* data, uint32_t size, uint32_t* count) {
    uint32_t max_lines = MAX_RESULTS * 2;
    uint32_t* lines = malloc(max_lines * sizeof(uint32_t));
    if (!lines) {
        perror("malloc lines");
        return NULL;
    }
    
    *count = 0;
    uint32_t prev_line = 0;
    const uint8_t* end = data + size;
    
    while (data < end && *count < max_lines) {
        uint32_t delta = decode_varint(&data);
        prev_line += delta;
        lines[(*count)++] = prev_line;
    }
    
    return lines;
}

void get_word_entry(ZMemWordEntry *res, const ZIndexFile* idx, uint64_t offset, uint64_t end) {
    const uint32_t *fingerprint = (uint32_t *)((const char*)idx->map+offset);
    res->fingerprint = *fingerprint;
    const uint8_t* data = (uint8_t *)((const char*)idx->map+offset+sizeof(uint32_t));
    uint32_t size = decode_varint(&data);
    res->lines = decode_line_list(data, size, &(res->count));
}
size_t read_record(int fd, off_t offset, size_t record_size, void *record_data, size_t size_remain) {
    // 获取系统页大小
    long page_size = sysconf(_SC_PAGE_SIZE);
    if (page_size < 0) {
        perror("sysconf failed");
        return 0;
    }
    size_t page_mask = (size_t)page_size - 1;
    
    // 计算映射区域（按页对齐）
    size_t map_offset = offset & ~page_mask;  // 向下页对齐
    size_t offset_in_page = offset - map_offset;
    size_t map_size = record_size + offset_in_page;
    
//    // 打开文件
//    int fd = open(filename, O_RDONLY);
//    if (fd == -1) {
//        perror("open failed");
//        return NULL;
//    }
    
    // 获取文件大小检查边界
    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat failed");
//        close(fd);
        return 0;
    }
    
    // 检查请求是否超出文件范围
    if (offset >= (size_t)st.st_size) {
        fprintf(stderr, "Offset %lld exceeds file size %lld\n", offset, st.st_size);
//        close(fd);
        return 0;
    }
    
    // 调整映射大小防止超出文件范围
    size_t max_map_size = st.st_size - map_offset;
    if (map_size > max_map_size) {
        map_size = max_map_size;
        // 如果记录被截断，发出警告
        if (offset_in_page + record_size > max_map_size) {
            size_t actual_size = max_map_size - offset_in_page;
            fprintf(stderr, "Warning: Record truncated from %zu to %zu bytes\n",
                    record_size, actual_size);
            record_size = actual_size;
        }
    }
    
    // 执行内存映射
    void* map = mmap(NULL, map_size, PROT_READ, MAP_PRIVATE, fd, map_offset);
    if (map == MAP_FAILED) {
        perror("mmap failed");
//        close(fd);
        return 0;
    }
    
//    // 为记录数据分配内存（避免返回映射指针）
//    void* record_data = malloc(record_size);
//    if (!record_data) {
//        perror("malloc failed");
//        munmap(map, map_size);
////        close(fd);
//        return NULL;
//    }
    
    // 计算记录位置并复制数据
    void* record_ptr = (char*)map + offset_in_page;
    if(record_size>size_remain)record_size=size_remain;
    memcpy(record_data, record_ptr, record_size);
    
    // 清理资源
    if (munmap(map, map_size) == -1) {
        perror("munmap failed");
    }
//    close(fd);
    
    return record_size;
}
size_t Zgetlinesize(ZRES *res, uint32_t line){
    uint64_t line_offset = res->IndexFile.lines[line].offset;
    return ((line>=res->IndexFile.header.num_lines-1)?res->IndexFile.lines[res->IndexFile.header.num_lines-1].offset:res->IndexFile.lines[line+1].offset) - line_offset;
}
void* Zcopylinedata(ZRES *res, uint32_t line, void*data, size_t *size_remain){
    if(size_remain<=0)return data;
    uint64_t line_offset = res->IndexFile.lines[line].offset;
    size_t line_size = ((line>=res->IndexFile.header.num_lines-1)?res->IndexFile.lines[res->IndexFile.header.num_lines-1].offset:res->IndexFile.lines[line+1].offset) - line_offset;
    size_t real_size = read_record(res->subfd, line_offset, line_size, data, *size_remain);
    *size_remain -=real_size;
    ((char*)data)[real_size-1]='\0';
    return (char*)data + real_size-1;
}
char* Zgetonelinedata(ZRES *res, uint32_t line){
    uint64_t line_offset = res->IndexFile.lines[line].offset;
    size_t line_size = ((line>=res->IndexFile.header.num_lines-1)?res->IndexFile.lines[res->IndexFile.header.num_lines-1].offset:res->IndexFile.lines[line+1].offset) - line_offset;
    char *r = calloc(line_size, sizeof(char));
    read_record(res->subfd, line_offset, line_size, r, line_size);
    r[line_size-1]='\0';
    return r;
}
int Zsearch_word(ZRES*res, const char* word) {
    char lower_word[maxWordL];
    size_t word_len = strlen(word);
    if (word_len >= maxWordL) {
//        printf("Z: Word too long: %s\n", word);
    }
    
    for (size_t i = 0; i < word_len; i++) {
        lower_word[i] = tolower(word[i]);
    }
    lower_word[word_len] = '\0';
    
//    printf("Z: Searching for: '%s'\n", lower_word);
    
    cmph_uint32 id = cmph_search(res->hash, lower_word, (cmph_uint32) strlen(word));
    
    const off_t offset = res->IndexFile.value[id];
    
    const uint32_t *fingerprint = (uint32_t *)((const char*)res->IndexFile.map+offset);
    uint32_t ve_fingerprint = compute_fingerprint(lower_word, word_len);
    if(ve_fingerprint!=*fingerprint){
//        printf("Z: Word not found!\n");
        return 1;
    }else{
        get_word_entry(&(res->word), &(res->IndexFile), offset, (id==res->IndexFile.header.num_words-1?res->IndexFile.header.data_end: res->IndexFile.value[id+1]-1));
        for (size_t i = 0; i < word_len; i++) {
            res->word.word[i] = lower_word[i];
        }
        res->word.word[word_len] = '\0';
    }
    return 0;
}
ZRES * iniZres(char * hash_file_path, char *idx_file_path, char* source_file_path){
    ZRES *res = calloc(1, sizeof(ZRES));
    FILE *f = fopen(hash_file_path, "r");
    res->hash = cmph_load(f);
    fclose(f);
    index_open((ZIndexFile*)&(res->IndexFile), idx_file_path);
    res->subfd = open(source_file_path, O_RDONLY);
    if (res->subfd == -1) {
        perror("Z: open failed");
    }
    return res;
}
int getZresValue(ZRES *res, const char * word){
    cleanZoutput(&(res->value));
    cleanZword(&(res->word));
    if(!Zsearch_word(res, word)){
        srand((unsigned)time(NULL));
        int a = rand()%res->word.count;
        uint32_t line = res->word.lines[a];
        if(line==0){
            size_t size_remain = ZRESSENTENCE_SIZE;
            void*t = Zcopylinedata(res, 0, res->value.sentence, &size_remain);
            *((char*)t) = '\n';
            t = Zcopylinedata(res, 1, (char*)t+1, &size_remain);
            *((char*)t) = '\0';
        }else if(line==res->IndexFile.header.num_lines-1){
            size_t size_remain = ZRESSENTENCE_SIZE;
            void*t = Zcopylinedata(res, line-1, res->value.sentence, &size_remain);
            *((char*)t) = '\n';
            t = Zcopylinedata(res, line, (char*)t+1, &size_remain);
            *((char*)t) = '\0';
        }else{
            size_t size_remain = ZRESSENTENCE_SIZE;
            void*t = Zcopylinedata(res, line, res->value.sentence, &size_remain);
            *((char*)t) = '\0';
            if(strlen(res->value.sentence)<50){
                void*t = Zcopylinedata(res, line-1, res->value.sentence, &size_remain);
                *((char*)t) = '\n';
                t = Zcopylinedata(res, line, (char*)t+1, &size_remain);
                *((char*)t) = '\n';
                t = Zcopylinedata(res, line+1, (char*)t+1, &size_remain);
                *((char*)t) = '\0';
            }
        }
        return 0;
    }
    return 1;
}
void cleanZRES(ZRES *res){
    cleanZoutput(&res->value);
    cleanZword(&res->word);
    close(res->subfd);
    cmph_destroy(res->hash);
    index_close((ZIndexFile*)&res->IndexFile);
    
}

#endif
