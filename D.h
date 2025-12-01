//
//  D.h
//  test
//
//  Created by BoBo W on 2025/7/13.
//

#ifndef D_H
#define D_H
#include "he.h"
#define  LINE_BREAK 0x01
#define NUM_MARKER 0x1E

#define MAX_TABS 20
/*
 ------
 FileHeader
 poslist
 Wordlist
 dic
 entrydata
    ---
    uint16_t-ety_len ety uint8_t-glo_num glo: uint8_t-sour uint8_t-exsNum gloex: uint8_t-num uint16_t-pos uint16_t-len1... uint16_t-len2...
    ---
 ------
 */
typedef struct dicf {
    uint64_t offset;         // 8字节 - 较大类型放前面
    uint32_t fingerprint;    // 4字节
    // 统计字段按类型分组
    uint32_t TOTAL;          // 4字节
    uint32_t SPOKEN;         // 4字节
    uint32_t FICTION;        // 4字节
    uint32_t MAGAZINE;       // 4字节
    uint32_t NEWSPAPER;      // 4字节
    uint32_t ACADEMIC;       // 4字节
    uint16_t rank;           // 2字节
} dicf;
typedef struct gloex {
    //0为无
    uint16_t pos;
    int num;
    char **para;
}gloex;
typedef struct Glo{
    uint8_t sour;
    //    char *glo;
    uint8_t exsNum;
    gloex **exs;
}Glo;
typedef struct {
    uint32_t magic;
    uint16_t version;
    uint32_t num_words;      // 使用32位单词数
    uint16_t num_pos;
    uint64_t wordlist_offset;
    uint64_t dic_offset;
    uint64_t value_offset;
    uint64_t data_end;
    char sources[4][4];
} __attribute__((packed)) DFileHeader;

// 索引文件句柄
typedef struct {
    int fd;
    DFileHeader header;
    size_t file_size;
    void* map;
} DFile;

typedef struct {
    uint32_t n;
    char *ety;
    uint8_t gloNum;
    Glo **gloss;
    char content[MAX_TABS][5120];
} Doutput;

typedef struct {
    const DFile dic_file;
    cmph_t *hash;
    const char **poslist;
    const char **wordlist;
    const dicf *dic;
    Doutput value;
} DRES;
void cleanDoutput(Doutput *o){
    if(o->ety)
        free(o->ety);
    o->ety=NULL;
    if(o->gloss){
        int i=0;
        while (i<o->gloNum) {
            int j=0;
            while (j<o->gloss[i]->exsNum) {
                if(o->gloss[i]->exs[j]){
                    int k=0;
                    while (k<o->gloss[i]->exs[j]->num) {
                        if(o->gloss[i]->exs[j]->para[k])
                            free(o->gloss[i]->exs[j]->para[k]);
                        k++;
                    }
                    free(o->gloss[i]->exs[j]->para);
                    free(o->gloss[i]->exs[j]);
                }
                j++;
            }
            if(o->gloss[i]->exs)
                free(o->gloss[i]->exs);
            if(o->gloss[i])
                free(o->gloss[i]);
            i++;
        }
        free(o->gloss);
        o->gloss=NULL;
    }
    o->gloNum=0;
    for (int i=0; i<MAX_TABS; i++) {
        o->content[i][0]='\0';
    }
}
void DicFile_open(DFile *dic ,const char* filename) {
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
        close(fd);
        return;
    }
    
    DFileHeader* header = (DFileHeader*)map;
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
    printf("  Pos: %u\n", header->num_pos);
    printf("  PosList offset: %lu\n", sizeof(DFileHeader));
    printf("  WordList offset: %llu\n", header->wordlist_offset);
    printf("  Dic offset: %llu\n", header->dic_offset);
    printf("  Value offset: %llu\n", header->value_offset);
    printf("  Data end: %llu\n", header->data_end);
    printf("  Sources1: %s",header->sources[0]);
    printf("  Sources2: %s",header->sources[1]);
    printf("  Sources3: %s",header->sources[2]);
    printf("  Sources4: %s\n",header->sources[3]);
    printf("  File size: %zu (%.2f MB)\n", file_size, file_size / (1024.0 * 1024.0));
    
    dic->fd = fd;
    dic->header = *header;
    dic->file_size = file_size;
    dic->map = map;
}

void DicFile_close(DFile* idx) {
    if (idx) {
        if (idx->map) {
            munmap(idx->map, idx->file_size);
        }
        if (idx->fd != -1) {
            close(idx->fd);
        }
    }
}
void Dread_record(void *map, off_t offset, size_t record_size, char **res) {
    
    if(*res==NULL)*res=calloc(record_size, sizeof(char));
    // 计算记录位置并复制数据
    void* record_ptr = (char*)map + offset;
    memcpy(*res, record_ptr, record_size);
    
}
DRES *iniDres(const char* hash_file_path, const char* dic_file_path){
    DRES *res = calloc(1, sizeof(DRES));
    FILE *f = fopen(hash_file_path, "r");
    res->hash = cmph_load(f);
    fclose(f);
    DicFile_open((DFile *)&(res->dic_file), dic_file_path);
    res->poslist = calloc(res->dic_file.header.num_pos, sizeof(char*));
    char *pm = (char*)res->dic_file.map +sizeof(DFileHeader);
    char *pm_end = (char*)res->dic_file.map + res->dic_file.header.wordlist_offset;
    int counter = 0;
    res->poslist[counter++] = pm;
    while (pm<pm_end&&counter<res->dic_file.header.num_pos) {
        if(*pm=='\0'){
            res->poslist[counter] = pm+1;
            counter++;
        }
        pm++;
    }
    res->wordlist = calloc(res->dic_file.header.num_words, sizeof(char*));
    char *wm = (char*)res->dic_file.map + res->dic_file.header.wordlist_offset;
    char *wm_end = (char*)res->dic_file.map + res->dic_file.header.dic_offset;
    counter = 0;
    res->wordlist[counter++] = wm;
    while (wm<wm_end&&counter<res->dic_file.header.num_words) {
        if(*wm=='\0'){
            res->wordlist[counter] = wm+1;
            counter++;
        }
        wm++;
    }
    printf("%d\n",counter);
    res->dic = (const dicf*) ((char*)res->dic_file.map + res->dic_file.header.dic_offset);
    return res;
}
uint32_t getTotal(const DRES *res, const char * word){
    cmph_uint32 n = cmph_search(res->hash, word, (cmph_uint32) strlen(word));
    uint32_t ve_fingerprint = compute_fingerprint(word, strlen(word));
    uint32_t fingerprint = res->dic[n].fingerprint;
    if(ve_fingerprint == fingerprint){
        return res->dic[n].TOTAL;
    }
    return 0;
}
int getDresValue(DRES *res, const char * word){
    cleanDoutput(&(res->value));
    cmph_uint32 n = cmph_search(res->hash, word, (cmph_uint32) strlen(word));
    uint32_t ve_fingerprint = compute_fingerprint(word, strlen(word));
    uint32_t fingerprint = res->dic[n].fingerprint;
//    printf("%s\n",res->wordlist[n]);
    if(ve_fingerprint == fingerprint){
        Doutput *output = &(res->value);
        output->n = n;
        uint16_t *ety_len = (uint16_t *)((char *)res->dic_file.map + res->dic[n].offset);
        if(*ety_len) Dread_record(res->dic_file.map, res->dic[n].offset + sizeof(uint16_t), *ety_len, &(output->ety));
        else output->ety=NULL;
        if(output->ety){
            int i=0;
            while (i<strlen(output->ety)) {
                if(output->ety[i]==NUM_MARKER)output->ety[i]='\n';
                i++;
            }
        }
        uint8_t *glo_num = (uint8_t *)((char *)res->dic_file.map + res->dic[n].offset + sizeof(uint16_t) + *ety_len);
        output->gloss = calloc(*glo_num, sizeof(Glo*));
        off_t glo_offset = res->dic[n].offset + sizeof(uint16_t) + *ety_len + sizeof(uint8_t);
        int i=0;
        output->gloNum = *glo_num;
        
        while (i<*glo_num) {
            output->gloss[i] = calloc(1, sizeof(Glo));
            uint8_t *sour = (uint8_t *)((char *)res->dic_file.map + glo_offset);
            glo_offset+=sizeof(uint8_t);
            output->gloss[i]->sour=*sour;
            uint8_t *exsNum = (uint8_t *)((char *)res->dic_file.map + glo_offset);
            glo_offset+=sizeof(uint8_t);
            output->gloss[i]->exsNum=*exsNum;
            output->gloss[i]->exs=calloc(*exsNum, sizeof(gloex*));
            int j = 0;
            while (j<*exsNum) {
                int content_count=0;
                output->gloss[i]->exs[j] = calloc(1, sizeof(gloex));
                uint8_t *paraNum = (uint8_t *)((char *)res->dic_file.map + glo_offset);
                glo_offset+=sizeof(uint8_t);
                output->gloss[i]->exs[j]->num=*paraNum;
                uint16_t *pos = (uint16_t *)((char *)res->dic_file.map + glo_offset);
                glo_offset+=sizeof(uint16_t);
                output->gloss[i]->exs[j]->pos=*pos;
                output->gloss[i]->exs[j]->para=calloc(*paraNum, sizeof(char*));
                int k=0;
                while (k<*paraNum) {
                    uint16_t *len = (uint16_t *)((char *)res->dic_file.map + glo_offset);
                    glo_offset+=sizeof(uint16_t);
                    Dread_record(res->dic_file.map, glo_offset, *len, &(output->gloss[i]->exs[j]->para[k]));
                    glo_offset+=*len;
                    int t = 0;
//                    output->content[j][content_count++] = '-';
                    while (t<5&&content_count<5120) {
                        output->content[j][content_count++] = '-';
                        t++;
                    }
//                    output->content[j][content_count++] = 'x';
                    if(content_count<5120)
                    output->content[j][content_count++] = '\n';
                    t=0;
                    while (t<strlen(output->gloss[i]->exs[j]->para[k])&&content_count<5120) {
                        if(output->gloss[i]->exs[j]->para[k][t]!=LINE_BREAK)
                        output->content[j][content_count++] = output->gloss[i]->exs[j]->para[k][t];
                        else output->content[j][content_count++] = '\n';
                        t++;
                    }
//                    output->content[j][content_count++] = '\n';
                    k++;
                }
                output->content[j][content_count]='\0';
                j++;
            }
            i++;
        }
        return 0;
    }
    return 1;
}
void cleanDres(DRES* res){
//    free((void*)res->dic);
    free(res->poslist);
    free(res->wordlist);
    cmph_destroy(res->hash);
    DicFile_close((DFile *)&(res->dic_file));
    free(res);
}

#endif
