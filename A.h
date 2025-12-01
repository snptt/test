//
//  A.h
//  test
//
//  Created by BoBo W on 2025/7/15.
//

#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H
#include <stdio.h>
#define MAXPATHLEN 100
// 音频播放器状态
typedef struct AudioPlayer AudioPlayer;

// 初始化音频播放系统
AudioPlayer* audio_player_init(void);

// 播放音频文件
int audio_player_play(AudioPlayer* player, const char* filePath);

// 检查是否正在播放
int audio_player_is_playing(AudioPlayer* player);

// 停止当前播放
void audio_player_stop(AudioPlayer* player);

// 清理音频资源
void audio_player_cleanup(AudioPlayer* player);

///**
// * main.c - 单词学习程序主文件
// * 演示音频播放模块的使用
// */
//#include "audio_player.h"
//#include <stdio.h>
//#include <unistd.h> // 用于 sleep 函数
//
//int main() {
//    printf("=== 单词学习程序 ===\n");
//    
//    // 初始化音频播放器
//    AudioPlayer* player = audio_player_init();
//    if (!player) {
//        fprintf(stderr, "无法初始化音频播放器\n");
//        return 1;
//    }
//    
//    // 播放单词发音
//    const char* words[] = {
//        "/Users/bobow/wp/res/pronn/VWLD.txt_res/hwd/ame/0/air_traffic_controller.mp3",
//        "/Users/bobow/wp/res/pronn/VWLD.txt_res/pronunciations/en/us/wav/c/c-pillar_1.wav",
//        "/Users/bobow/wp/res/pronn/VWLD.txt_res/voc/E/1A5H3R0H7VIOZ.mp3"
//    };
//    
//    for (int i = 0; i < sizeof(words)/sizeof(words[0]); i++) {
//        // 播放当前单词
//        if (audio_player_play(player, words[i]) != 0) {
//            fprintf(stderr, "播放失败: %s\n", words[i]);
//            continue;
//        }
//        
//        // 等待播放完成（在实际应用中，这里可以处理其他任务）
//        printf("播放中...");
//        fflush(stdout);
//        
//        while (audio_player_is_playing(player)) {
//            printf(".");
////            fflush(stdout);
//            sleep(1); // 每秒检查一次
//        }
//        
//        printf("\n播放完成\n\n");
//        
//        // 单词之间间隔2秒
//        sleep(2);
//    }
//    
//    // 清理资源
//    audio_player_cleanup(player);
//    
//    printf("程序结束\n");
//    return 0;
//}
// 紧凑文件头
typedef struct {
    uint32_t magic;
    uint16_t version;
    uint32_t num_words;
} __attribute__((packed)) AFileHeader;

typedef struct {
    uint32_t fingerprint;
    uint32_t offset;
    uint8_t len;
}SoundF;

// 索引文件句柄
typedef struct {
    int fd;
    size_t file_size;
    AFileHeader header;
    void *map;
    SoundF *sound;
} AFile;

typedef struct {
    const AFile idx;
    int subfd;
    cmph_t *hash;
    AudioPlayer* player;
    const char *relative_path;
    char path[MAXPATHLEN];
} ARES;

void Aread_record(int fd, off_t offset, size_t record_size, void *record_data) {
    // 获取系统页大小
    long page_size = sysconf(_SC_PAGE_SIZE);
    if (page_size < 0) {
        perror("sysconf failed");
        return;
    }
    size_t page_mask = (size_t)page_size - 1;
    
    // 计算映射区域（按页对齐）
    size_t map_offset = offset & ~page_mask;  // 向下页对齐
    size_t offset_in_page = offset - map_offset;
    size_t map_size = record_size + offset_in_page;

    // 获取文件大小检查边界
    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat failed");
//        close(fd);
        return;
    }
    
    // 检查请求是否超出文件范围
    if (offset >= (size_t)st.st_size) {
        fprintf(stderr, "Offset %lld exceeds file size %lld\n", offset, st.st_size);
//        close(fd);
        return;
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
        return;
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
//    if(record_size>size_remain)record_size=size_remain;
    memcpy(record_data, record_ptr, record_size);
    
    // 清理资源
    if (munmap(map, map_size) == -1) {
        perror("munmap failed");
    }
//    close(fd);
    
}

void AidxFile_open(AFile *A ,const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Error opening %s: %s\n", filename, strerror(errno));
        return;
    }
    
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        fprintf(stderr, "fstat error: %s\n", strerror(errno));
        close(fd);
        return;
    }
    size_t file_size = sb.st_size;
    
    void* map = mmap(NULL, file_size, PROT_READ, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        fprintf(stderr, "mmap error: %s\n", strerror(errno));
        munmap(map, file_size);
        close(fd);
        return;
    }
    
    AFileHeader* header = (AFileHeader*)map;
    if (header->magic != MAGIC_NUMBER) {
        fprintf(stderr, "Invalid magic number: %x (expected %x)\n",
                header->magic, MAGIC_NUMBER);
        munmap(map, file_size);
        close(fd);
        return;
    }
    
    printf("Index Header Information (Compact Format):\n");
    printf("  Version: %u\n", header->version);
    printf("  Words: %u\n", header->num_words);
    printf("  File size: %zu (%.2f MB)\n", file_size, file_size / (1024.0 * 1024.0));
    
    A->file_size = file_size;
    A->map = map;
    A->fd = fd;
    A->header = *header;
    A->sound =(SoundF*)((char*)map + sizeof(AFileHeader));
}
void AFile_close(AFile* idx) {
    if (idx) {
        if(idx->map){
            munmap(idx->map, idx->file_size);
        }
        if (idx->fd != -1) {
            close(idx->fd);
        }
    }
}

ARES* iniARES(const char *relative_path, const char *idx_file_path, const char *hash_file_path, const char *source_file_path){
    ARES *res = calloc(1, sizeof(ARES));
    FILE *f = fopen(hash_file_path, "r");
    res->hash = cmph_load(f);
    fclose(f);
    AidxFile_open((AFile*)&(res->idx), idx_file_path);
    res->subfd = open(source_file_path, O_RDONLY);
    res->relative_path = relative_path;
    res->player = audio_player_init();
    return res;
}

void getSound(ARES *res, const char *word){
    cmph_uint32 id = cmph_search(res->hash, word, (cmph_uint32) strlen(word));
    uint32_t ve_fingetprint = compute_fingerprint(word, strlen(word));
    uint32_t fingetprint = res->idx.sound[id].fingerprint;
    if(ve_fingetprint==fingetprint){
        char * p=calloc(res->idx.sound[id].len+1, sizeof(char));
        Aread_record(res->subfd, res->idx.sound[id].offset, res->idx.sound[id].len, p);
        p[res->idx.sound[id].len]='\0';
        snprintf(res->path, MAXPATHLEN, "%s%s", res->relative_path, p);
        free(p);
    }else{
//        printf("sound not found\n");
    }
}

void playSound(const ARES *res){
    if(res->path[0]){
        audio_player_play(res->player, res->path);
    }
}

void cleanARES(ARES *res){
    close(res->subfd);
    cmph_destroy(res->hash);
    AFile_close((AFile*)&(res->idx));
    audio_player_cleanup(res->player);
    free(res);
}

#endif // AUDIO_PLAYER_H
