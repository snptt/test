//
//  U.h
//  test
//
//  Created by BoBo W on 2025/7/23.
//

#ifndef U_H
#define U_H

#include <stdio.h>
#include <stdlib.h>
#include "he.h"
#include "D.h"
#include "pq.h"
#include "R.h"
//#include "N_h.h"
#define uhashp ".hash.mph"

typedef struct {
    time_t UID;
    uint32_t wordNum;
//    uint32_t learned;
//    uint32_t tobereviewed2d;
    time_t last_sleep_review;
    float currentLearningThreshold;
} Uheader;

int iniUen(const char **wordlist, int num, Uen **ures, cmph_t **hash, const DRES *d){
    *ures = calloc(num, sizeof(Uen));
    uint32_t *t4freq = calloc(num, sizeof(uint32_t));
    uint32_t max = 0;
    int i=0;
    while (i<num) {
        (*ures)[i].fingerprint = compute_fingerprint(wordlist[i], strlen(wordlist[i]));
        t4freq[i] = log(getTotal(d, wordlist[i])+1);
        if(t4freq[i]>max)max = t4freq[i];
        i++;
    }
    i=0;
    while (i<num) {
        (*ures)[i].freq = (float)t4freq[i]/(float)max;
//        if(strcmp(wordlist[i], "apple")==0)printf("%s: %f\n",wordlist[i],(*ures)[i].freq);
        iniMemStat(*ures+i);
        i++;
    }
    
    free(t4freq);

    cmph_io_adapter_t *source = cmph_io_vector_adapter((char **)wordlist, num);

    cmph_config_t *config = cmph_config_new(source);
    cmph_config_set_algo(config, CMPH_CHM); // 选择算法

    *hash = cmph_new(config);
    cmph_config_destroy(config);
    cmph_io_vector_adapter_destroy(source);

    if(hash)return 0;
    
    return 1;
}

void cleanUen(Uen *res){
    free(res);
}

int urCompare(const void* a, const void* b){
    Uen x = *(const Uen*)a;
    Uen y = *(const Uen*)b;
//    PRINT_TIME(x.next_review);
//    if((x.next_review > y.next_review) - (x.next_review < y.next_review)>0)printf(">");
//    if((x.next_review > y.next_review) - (x.next_review < y.next_review)==0)printf("=");
//    if((x.next_review > y.next_review) - (x.next_review < y.next_review)<0)printf("<");
//    PRINT_TIME(y.next_review);
//    printf("\n");
    return (x.next_review > y.next_review) - (x.next_review < y.next_review);
}

int loadUD(UD *ud, const char *UD_file_path, const char **wordList, int num, const DRES *d){
//    *ud = calloc(1, sizeof(UD));
    ud->wordList_U = wordList;
    snprintf((char*)ud->file_path, 100, "%s", UD_file_path);
    
    char UD_hash_file[256];
    snprintf(UD_hash_file, 100, "%s%s", UD_file_path, uhashp);
    
    FILE *Ufile = fopen(UD_file_path, "rb");
    FILE *Hfile = fopen(UD_hash_file, "r");
    if (Ufile != NULL&&Hfile != NULL&&wordList) {
        // 文件存在：读取数据
        Uheader header;
        fread(&header, sizeof(Uheader), 1, Ufile);
        ud->UID = header.UID;
        ud->wordNum = header.wordNum;
//        ud->learned = header.learned;
        ud->currentLearningThreshold = header.currentLearningThreshold;
        ud->Ur = calloc(ud->wordNum, sizeof(Uen));
        fread(ud->Ur, sizeof(Uen), ud->wordNum, Ufile);
        fread(ud->learn_history, sizeof(int), history_num, Ufile);
        fclose(Ufile);
        ud->hash = cmph_load(Hfile);
        fclose(Hfile);
        if(num!=ud->wordNum){
            printf("Alert! User data damaged!\n");
            return 1;
        }
        else printf("User data loaded. %d words total. %d words learned\n", ud->wordNum, ud->learned);
    } else {
        if(Ufile)fclose(Ufile);
        if(Hfile)fclose(Hfile);
        if(wordList){
            iniUen(wordList, num, &(ud->Ur), &(ud->hash), d);
//            int i=0;
//            while (i<num) {
//                if(strcmp(wordList[i], "the")==0)printf("%s %f\n",wordList[i],ud->Ur[i].freq);
//                i++;
//            }
            FILE *mph_file = fopen(UD_hash_file, "wb");
            if (mph_file == NULL) {
                perror("Error opening output file");
                return 1;
            }
            cmph_dump((ud->hash), mph_file);
            fclose(mph_file);
            Uheader header;
            header.UID = time(NULL);
//            header.learned = 0;
            header.wordNum = num;
            header.currentLearningThreshold = 0.8;
            ud->currentLearningThreshold = 0.8;
            ud->UID = header.UID;
            ud->learned = 0;
            ud->wordNum = num;
            memset(ud->learn_history, -1, sizeof(ud->learn_history));
            Ufile = fopen(UD_file_path, "wb");
            fwrite(&header, sizeof(Uheader), 1, Ufile);
            fwrite(ud->Ur, sizeof(Uen), num, Ufile);
            fwrite(ud->learn_history, sizeof(int), history_num, Ufile);
            fclose(Ufile);
        }
    }
    ud->review = createPriorityQueue(urCompare);
    ud->learned = 0;
    int i=0;
    ud->currentLevelRemain = 0;
    ud->tobereviewed2d = 0;
    memset(ud->_2bLearn, -1, sizeof(ud->_2bLearn));
    while (i<ud->wordNum) {
        if(ud->Ur[i].flag==-2)ud->Ur[i].flag=0;
        if(ud->Ur[i].freq>=ud->currentLearningThreshold&&ud->Ur[i].flag==0)ud->currentLevelRemain++;
        if(ud->Ur[i].flag>0){
            ud->learned++;
            if(is_before_tomorrow(ud->Ur[i].next_review))ud->tobereviewed2d++;
        }
        i++;
    }
//    printf("%s",ud->file_path);
    return 0;
}

void addReviewQ(UD *ud, Uen *currentUres){
    if(currentUres!=NULL){
        if(is_before_tomorrow(currentUres->next_review))ud->tobereviewed2d++;
        if(currentUres->flag>0)enqueue(ud->review, currentUres);
    }
}

void updateReviewQ(UD *ud, Uen *currentUres){
    if(isEmpty(ud->review)||currentUres==NULL){
        void **ptr = (void**) calloc(ud->wordNum, sizeof(void*));
        int i=0,j=0;
        while (i<ud->wordNum) {
            if(ud->Ur[i].flag>0)ptr[j++] = &(ud->Ur[i]);
            i++;
        }
        batchEnqueue(ud->review, ptr, j);
        free(ptr);
    }else{
//        if(currentUres->next_review<=((Uen*)getMax(ud->review))->next_review){
        if(is_before_tomorrow(currentUres->next_review))ud->tobereviewed2d++;
        if(currentUres->flag>0)enqueue(ud->review, currentUres);
//        }
    }
}

//void addReviewQ(UD *ud, Uen *currentUres){
//    if(currentUres->flag==0){
//        ud->learned++;
//        currentUres->flag = 1;
//        currentUres->next_review = time(NULL);
//        enqueue(ud->review, currentUres);
//    }
//}

void updateUD(UD *ud){
//    int i=0;
//    while (i<ud->wordNum) {
//        if(strcmp(ud->wordList_U[i], "the")==0)printf("%s %f\n",ud->wordList_U[i],ud->Ur[i].freq);
//        i++;
//    }
    FILE *Ufile = fopen(ud->file_path, "wb");
//    printf("%s",ud->file_path);
    Uheader header;
    header.UID = ud->UID;
//    header.learned = ud->learned;
    header.wordNum = ud->wordNum;
    header.currentLearningThreshold = ud->currentLearningThreshold;
    header.last_sleep_review = ud->last_sleep_review;
    fwrite(&header, sizeof(Uheader), 1, Ufile);
    fwrite(ud->Ur, sizeof(Uen), ud->wordNum, Ufile);
    fwrite(ud->learn_history, sizeof(int), history_num, Ufile);
}

void cleanUD(UD *ud){
    cleanUen(ud->Ur);
    freePriorityQueue(ud->review);
    cmph_destroy(ud->hash);
//    if(ud->wordList_U)free(ud->wordList_U);
//    free(ud);
}

URes * iniURes(const char *UD_file_path, const char **wordList, int num, const DRES *d){
    URes *res = calloc(1, sizeof(URes));
    if(!loadUD(&(res->ud), UD_file_path, wordList, num, d)){
        updateReviewQ(&res->ud, NULL);
//        res->r_ent = dequeue(res->ud.review);
        return res;
    }
    free(res);
    return NULL;
}

int getLearn(UD *ud){
    int i=0;
    Uen *res;
    while (i<50) {
        if(ud->_2bLearn[i]>=0){
            res = ud->Ur+ud->_2bLearn[i];
            ud->_2bLearn[i]=-1;
            if(res->freq>=ud->currentLearningThreshold)ud->currentLevelRemain--;
            res->flag = 1;
            ud->learned++;
            res->next_review = time(NULL);
            return res-ud->Ur;
        }
        i++;
    }
    if(ud->currentLevelRemain==0){
        ud->currentLearningThreshold-=0.1;
        int i=0;
        ud->currentLevelRemain = 0;
        ud->learned = 0;
        while (i<ud->wordNum) {
            if(ud->Ur[i].freq>=ud->currentLearningThreshold&&ud->Ur[i].flag==0)ud->currentLevelRemain++;
            if(ud->Ur[i].flag>0)ud->learned++;
            i++;
        }
    }
    srand((unsigned int)time(NULL));
    if(ud->currentLevelRemain>50){
        i=0;
        int a;
        while (i<50) {
            a = rand()%ud->wordNum;
            if(ud->Ur[a].freq>=ud->currentLearningThreshold&&ud->Ur[a].flag==0){
                ud->_2bLearn[i++] = a;
                ud->Ur[a].flag=-2;
            }
        }
    }else{
        if(ud->currentLevelRemain==0){
            again:
            if(ud->currentLearningThreshold>-0.1){
                ud->currentLearningThreshold-=0.1;
                i=0;
                while (i<ud->wordNum) {
                    if(ud->Ur[i].freq>=ud->currentLearningThreshold&&ud->Ur[i].flag==0)ud->currentLevelRemain++;
                    if(ud->Ur[i].flag==-2)ud->Ur[i].flag=0;
                    i++;
                }
                if(ud->currentLevelRemain>0){
                    srand((unsigned int)time(NULL));
                    if(ud->currentLevelRemain>50){
                        i=0;
                        int a;
                        while (i<50) {
                            a = rand()%ud->wordNum;
                            if(ud->Ur[a].freq>=ud->currentLearningThreshold&&ud->Ur[a].flag==0){
                                ud->_2bLearn[i++] = a;
                                ud->Ur[a].flag=-2;
                            }
                        }
                    }else{
                        i=0;
                        int a = 0;
                        while (a<ud->wordNum) {
                            if(ud->Ur[a].freq>=ud->currentLearningThreshold&&ud->Ur[a].flag==0){
                                ud->_2bLearn[i++] = a;
                                ud->Ur[a].flag=-2;
                            }
                            a++;
                        }
                    }
                }else{
                    goto again;
                }
            }else{
                ud->learned = 0;
                int i=0;
                while (i<ud->wordNum) {
                    if(ud->Ur[i].flag>0)ud->learned++;
                    i++;
                }
            }
        }else{
            i=0;
            int a = 0;
            while (a<ud->wordNum) {
                if(ud->Ur[a].freq>=ud->currentLearningThreshold&&ud->Ur[a].flag==0){
                    ud->_2bLearn[i++] = a;
                    ud->Ur[a].flag=-2;
                }
                a++;
            }
        }
    }
    res = ud->Ur + ud->_2bLearn[0];
    ud->_2bLearn[0] = -1;
    if(res->freq>=ud->currentLearningThreshold)ud->currentLevelRemain--;
    res->flag = 1;
    ud->learned++;
    res->next_review = time(NULL);
    return res-ud->Ur;
}

int getReview(URes *res/*, Uen* current*/){
    int mode;
    if(peek(res->ud.review,&mode)==NULL/*||peek(res->ud.review)==current*/)return 0;
    if(((Uen*)peek(res->ud.review,&mode))->next_review<=time(NULL)||mode==0){
        res->r_ent = dequeue(res->ud.review);
        res->T_type = res->r_ent->flag;
        return 1;
    }else{
        return 0;
    }
}

void cleanURes(URes *res){
    updateUD(&res->ud);
    cleanUD(&res->ud);
    free(res);
}

/*-------N.h------*/
#define MAX_WORDS_N 5000
// 单词位置信息
typedef struct {
    int start_y;        // 起始行（窗口坐标）
    int start_x;        // 起始列（窗口坐标）
    int width;          // 单词宽度（字符数）
    wchar_t word[MAX_WORD_LEN];   // 单词内容
//    bool clicked;
} WordPos;

// 内容区域结构（统一用于所有区域）
typedef struct {
    const char *content;
    int scroll_offset;
    WordPos *word_positions;
    int word_pos_count;
    wchar_t hovered_word[MAX_WORD_LEN];
    bool active; // 标记当前区域是否处于活动状态
    int clicked_word[MAX_WORDS_N];
//    int clicked_count;
} ContentArea;

// 标签结构
typedef struct {
    const char *label;
    ContentArea content_area; // 使用统一的内容区域结构
} Tab;

/**
 * @brief 显示多标签文本浏览界面
 *
 * @param parent 父窗口指针（可为NULL，表示使用标准屏幕）
 * @param title 主标题文本
 * @param subtitle 副标题文本
 * @param tabs 标签数组
 * @param tab_count 标签数量
 * @param active_tab 初始激活标签索引
 * @param sres 系统资源结构体指针（包含Trie树等资源）
 * @param top_content 顶部区域内容
 * @param bottom1_content 底部区域1内容
 * @param bottom2_content 底部区域2内容
 * @param right_content 右侧区域内容
 */
int display_template_with_content(
    URes *ures,
    WINDOW *parent,
    const char *title,
    const char *subtitle,
    Tab *tabs,
    int tab_count,
    int active_tab,
    SRes *sres,
    const char *top_content,
    const char *bottom1_content,
    const char *bottom2_content,
    const char *right_content,
    ARES *sound
);

// 自定义函数原型
int on_word_clicked(URes *ures, wchar_t *word);  // 单词被点击时调用

typedef void (*ButtonCallback)(void);

typedef struct {
    const char *text;
    ButtonCallback callback;
    int x, y, width, height;
    bool is_focused;
    bool is_hovered;
} Button;

// 输入框模板函数（封装版本）
// 参数:
//   prompt: 提示文本
//   default_input: 默认输入内容
// 返回值: 用户输入的字符串（需要调用者释放内存）
int input_box_template(const char *Prompt, const char *Default_input, const char *Answer);

// 在template_ui函数中使用改进的布局
int template_ui(const char *title, const char *content, const char *button_texts[4], ButtonCallback callbacks[4]);

/*-------------*/

/*
 getReview();-
 reviewTest();
 getLearn();-
 displayLearning();
 addReviewQ();-
 
 */

int memsys_active_recall_test(SRes *sres, URes *ures, ZRES *Z1, ZRES *Z2, DRES *D, ARES *A) {
    if(time(NULL)>=ures->r_ent->next_review){
        
        Uen *uen = ures->r_ent;
//        ures->r_ent = NULL;
        if(uen->flag==1){
            ures->T_type = 1;
            generate_test(ures->r_ent,ures, Z1, Z2, D);
            
            getSound(A, ures->T.T1.word);
            playSound(A);
            struct timespec start, end;
            clock_gettime(CLOCK_MONOTONIC, &start);
            int correct = input_box_template(ures->T.T1.word_masked, "", ures->T.T1.word);
//            if(getch()=='Y')correct=1;
//            else correct = 0;
//            printf("%s\n%s\n",ures->T.T1.word_masked,ures->T.T1.word);
//            sleep(1);
            clock_gettime(CLOCK_MONOTONIC, &end);
            // 计算时间差（毫秒）
            long duration = (end.tv_sec - start.tv_sec) * 1000;  // 秒转毫秒
            
//            duration -= 0.5;
            
            memsys_update_memory_state(uen, correct/*rand()%2*/, duration/*2000*/);
            uen -> flag = 2;
        }else if(uen->flag==2){
            ures->T_type = 2;
            generate_test(ures->r_ent,ures,Z1, Z2, D);
            const char *title = "";
            ButtonCallback callbacks[] = {NULL, NULL, NULL, NULL};
            char *buttons[4];

            char similar[3][MAX_WORD_LEN];
            simiG(ures->T.T2.word, sres->trie_root, similar);
            int answer = rand()%4;
            int j=0;
            for (int i=0; i<4; i++) {
                if(i==answer){
                    buttons[i] = ures->T.T2.word;
                }else{
                    buttons[i] = similar[j++];
                }
            }
            
            struct timespec start, end;
            clock_gettime(CLOCK_MONOTONIC, &start);
            int result = template_ui(title, ures->T.T2.context_masked, buttons, callbacks);
//            sleep(1);
            clock_gettime(CLOCK_MONOTONIC, &end);
            // 计算时间差（毫秒）
            long duration = (end.tv_sec - start.tv_sec) * 1000;  // 秒转毫秒
            
//            duration -= 0.7;
            
            memsys_update_memory_state(uen,(result==answer) /*rand()%2*/, duration/*2000*/);
        }
        return 1;
    }
    return 0;
}

#endif
