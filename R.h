//
//  R.h
//  test
//
//  Created by BoBo W on 2025/7/23.
//

#ifndef R_H
#define R_H

//#include "memory_system.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdio.h>
#include "Z.h"
#include "D.h"
#include "S.h"
#include "N.h"

#define PRINT_TIME(t) do { \
    char buffer[80]; \
    struct tm *tm_info = localtime(&(t)); \
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info); \
    printf("%s\n", buffer); \
} while (0)

// 内部常量
//#define MIN_STABILITY 0.1f
//#define MAX_STABILITY 0.9f
//#define MIN_DIFFICULTY 0.1f
//#define MAX_DIFFICULTY 0.9f
#define SLEEP_REVIEW_WINDOW (21 * 3600) // 晚上9点
#define MAX_WORD_L 60
#define history_num (50+1)

typedef struct {
    double stability;   // 记忆稳定性 (0~1)
    double difficulty;  // 单词难度 (0~1)
    time_t last_review; // 上次复习时间戳
    uint32_t review_count; // 复习次数
    uint32_t success_count; // 成功回忆次数
} MemoryState;

typedef struct {
    MemoryState memory;
    time_t next_review;
    uint32_t fingerprint;
    //0 未学; >0 已学; -1 不再出现; 1 第二次见，确定初次复习间隔; 2 后续复习，选择  ; >=7 clicked; -2 已在学习队列
    int8_t flag;
    float freq;
} Uen;

typedef struct {
    time_t UID;
    uint32_t wordNum;
    uint32_t learned;
    uint32_t tobereviewed2d;
    float currentLearningThreshold;
    uint32_t currentLevelRemain;
    int _2bLearn[50];
    Uen *Ur;
    cmph_t *hash;
    const char **wordList_U;
    PriorityQueue *review;
    time_t last_sleep_review;
    const char file_path[100];
    int learn_history[history_num];
} UD;

typedef struct{
    char word[MAX_WORD_L];
    char word_masked[MAX_WORD_L];
} test1;

typedef struct{
    char word[MAX_WORD_L];
    char context[ZRESSENTENCE_SIZE];
    char context_masked[ZRESSENTENCE_SIZE];
} test2;

typedef union{
    test1 T1;
    test2 T2;
} Test;

typedef struct {
    UD ud;
    Uen *r_ent;
    Test T;
    int T_type;
} URes;

void replaceWordWithUnderscores(const char *input, char *output, const char *word) {
    if (!input || !output || !word) return;
    
    int wordLen = strlen(word);
    if (wordLen == 0) {
        strcpy(output, input);
        return;
    }
    
    const char *src = input;
    char *dest = output;
    
    while (*src) {
        // 检查当前位置是否匹配目标单词
        if (strncmp(src, word, wordLen) == 0) {
            // 检查单词边界
            int isIsolated = 1;
            if (src != input) {  // 检查前一个字符
                char prev = *(src - 1);
                if (!isspace(prev) && !ispunct(prev)) {
                    isIsolated = 0;
                }
            }
            
            if (*(src + wordLen)) {  // 检查后一个字符
                char next = *(src + wordLen);
                if (!isspace(next) && !ispunct(next) && next != '\0') {
                    isIsolated = 0;
                }
            }
            
            if (isIsolated) {
                // 替换为下划线
                for (int i = 0; i < wordLen; i++) {
                    *dest++ = '_';
                }
                src += wordLen;
                continue;
            }
        }
        
        // 复制当前字符
        *dest++ = *src++;
    }
    
    *dest = '\0';  // 终止输出字符串
}

void generate_test(/*const char *word, Test *T, int T_type, */Uen *uen, URes *U, ZRES *Z1, ZRES *Z2, DRES *D){
    if(uen==NULL)return;
    const char *word = U->ud.wordList_U[uen-U->ud.Ur];
    Test *T = &U->T;
    int T_type = U->T_type;
    if(T_type==1||(Z1==NULL&&Z2&&D==NULL)){
        strncpy(T->T1.word, word, MAX_WORD_L);
        T->T1.word[strlen(word)]='\0';
        strcpy(T->T1.word_masked, T->T1.word);
        unsigned long len = strlen(T->T1.word_masked);
        int mask_count = 0;
        for (int i = 1; i < len - 1; i++) {
            if (rand() % 3 == 0) {
                T->T1.word_masked[i] = '_';
                mask_count++;
            }
        }
        // 确保至少遮挡一个字符
        if (mask_count == 0 && len > 2) {
            T->T1.word_masked[rand() % (len - 2) + 1] = '_';
        }
    }else if(T_type==2){
        strncpy(T->T2.word, word, MAX_WORD_L);
        T->T2.word[strlen(word)]='\0';
        if(Z1&&!getZresValue(Z1, word)){
            strncpy(T->T2.context, Z1->value.sentence, ZRESSENTENCE_SIZE);
        }else if(Z2&&!getZresValue(Z2, word)){
            strncpy(T->T2.context, Z2->value.sentence, ZRESSENTENCE_SIZE);
        }else if(D&&!getDresValue(D, word)){
            if(D->value.ety[0]){
                strncpy(T->T2.context, D->value.ety, ZRESSENTENCE_SIZE);
            }else{
                int i=rand()%(D->value.gloss[0]->exsNum-1)+1;
                int j=rand()%(D->value.gloss[0]->exs[i]->num);
                strncpy(T->T2.context, D->value.gloss[0]->exs[i]->para[j], ZRESSENTENCE_SIZE);
            }
        }
        replaceWordWithUnderscores(T->T2.context, T->T2.context_masked, word);
    }
}

#include <errno.h>

int is_before_tomorrow(time_t t) {
//    PRINT_TIME(t);
    // 获取当前时间
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        // 获取当前时间失败，设置errno并返回错误指示
        errno = EINVAL;
        return -1;
    }

    struct tm now_tm;
    if (localtime_r(&now, &now_tm) == NULL) {
        // 转换本地时间失败
        errno = EINVAL;
        return -1;
    }

    // 创建当天午夜时间结构
    struct tm midnight_tm = now_tm;
    midnight_tm.tm_hour = 0;
    midnight_tm.tm_min = 0;
    midnight_tm.tm_sec = 0;
    midnight_tm.tm_isdst = -1; // 保留夏令时状态

    // 计算当天午夜的时间戳
    time_t today_midnight = mktime(&midnight_tm);
    if (today_midnight == (time_t)-1) {
        // 转换当天午夜时间失败
        errno = EINVAL;
        return -1;
    }

    // 计算第二天午夜的时间戳（当天午夜 + 86400秒）
    time_t tomorrow_midnight = today_midnight + 86400;

    // 检查目标时间是否在第二天午夜之前
    return t < tomorrow_midnight;
}

// 内部函数声明
static float calculate_initial_stability(float frequency);
static float calculate_initial_difficulty(float frequency);
//static time_t calculate_initial_interval(void);
static void apply_sleep_optimization(Uen *vocab);

void iniMemStat(Uen *u){
    u->memory.difficulty = calculate_initial_difficulty(u->freq);
    u->memory.last_review = 0;
    u->memory.review_count = 0;
    u->memory.stability = calculate_initial_stability(u->freq);
    u->memory.success_count = 0;
}

// ===== 记忆操作 =====
//
//int memsys_active_recall_test() {
//    // 在实际应用中，这里会有图形界面
//    // 以下是简化版的命令行实现
//    
//    printf("\n=== 神经提取练习 ===\n");
//    printf("单词: %s [%s]\n", vocab->word, vocab->phonetic);
//    printf("释义: %s\n", vocab->translation);
//    
//    if (vocab->context_count > 0) {
//        int ctx_index = rand() % vocab->context_count;
//        printf("例句: %s\n", vocab->contexts[ctx_index].sentence);
//    }
//    
//    // 生成部分遮挡的单词
//    char masked[MAX_WORD_LEN];
//    strcpy(masked, vocab->word);
//    int len = strlen(masked);
//    int mask_count = 0;
//    
//    for (int i = 1; i < len - 1; i++) {
//        if (rand() % 3 == 0) {
//            masked[i] = '_';
//            mask_count++;
//        }
//    }
//    
//    // 确保至少遮挡一个字符
//    if (mask_count == 0 && len > 2) {
//        masked[rand() % (len - 2) + 1] = '_';
//    }
//    
//    printf("请补全单词: %s\n> ", masked);
//    
//    // 获取用户输入
//    char answer[MAX_WORD_LEN];
//    fgets(answer, sizeof(answer), stdin);
//    answer[strcspn(answer, "\n")] = '\0';
//    
//    int correct = (strcasecmp(answer, vocab->word) == 0);
//    
//    if (correct) {
//        printf("✅ 正确！神经通路强化成功\n");
//    } else {
//        printf("❌ 错误！正确答案: %s\n", vocab->word);
//        
//        // 提供多感官反馈
//        if (vocab->context_count > 0) {
//            int ctx_index = rand() % vocab->context_count;
//            printf(">> 播放发音: %s\n", vocab->contexts[ctx_index].audio_path);
//            printf(">> 查看图像: %s\n", vocab->contexts[ctx_index].image_path);
//        }
//    }
//    
//    return correct;
//}

/*
void memsys_update_memory_state(Uen *vocab, int recall_success, long response_time) {
    const float alpha = 0.28f;   // 稳定性增长系数
    const float beta = 0.64f;    // 难度敏感系数
    const float gamma = 1.45f;   // 成功回忆增益
    
    // 更新复习次数
    vocab->memory.review_count++;
    if (recall_success) {
        vocab->memory.success_count++;
    }
    
    // 计算时间间隔(天)
    double delta_t = difftime(time(NULL), vocab->memory.last_review) / 86400.0;
    if (delta_t < 0.01) delta_t = 0.01; // 最小0.01天
    
    // 基于反应时间调整稳定性
    float time_factor = 1.0f;
    if (response_time < 1500) { // 快速反应(1.5秒内)
        time_factor = 1.2f;
    } else if (response_time > 4000) { // 慢速反应(4秒以上)
        time_factor = 0.8f;
    }
    
    if (recall_success) {
        // LTP强化公式
        vocab->memory.stability = vocab->memory.stability * time_factor *
            (1.0f + expf(alpha) * (11.0f - vocab->memory.difficulty) * powf(delta_t, -beta));
    } else {
        // LTD衰减公式
        vocab->memory.stability = vocab->memory.stability * powf(gamma, -0.5f) * time_factor;
    }
    
    // 更新难度
    float expected_recall = 1.0f / (1.0f + expf(-5.0f * (vocab->memory.difficulty - 0.5f)));
    vocab->memory.difficulty += 0.1f * (recall_success - expected_recall);
    
    // 边界检查
    if (vocab->memory.stability < MIN_STABILITY) vocab->memory.stability = MIN_STABILITY;
    if (vocab->memory.stability > MAX_STABILITY) vocab->memory.stability = MAX_STABILITY;
    if (vocab->memory.difficulty < MIN_DIFFICULTY) vocab->memory.difficulty = MIN_DIFFICULTY;
    if (vocab->memory.difficulty > MAX_DIFFICULTY) vocab->memory.difficulty = MAX_DIFFICULTY;
    
    // 计算下次复习间隔(天)
    float days = expf(1.0f / (0.002f * vocab->memory.stability + 0.0005f)) - 1.0f;
    
    // 转换为秒数
    time_t interval = (time_t)(days * 86400);
    
    // 确保最小间隔为10分钟
    if (interval < 600) interval = 600;
    
    vocab->next_review = time(NULL) + interval;
    vocab->memory.last_review = time(NULL);
    
    PRINT_TIME(vocab->memory.last_review);
    PRINT_TIME(vocab->next_review);
    
    // 应用睡眠优化
    apply_sleep_optimization(vocab);
}
*/
// 常量定义 - 根据您的需求调整这些值
#define MIN_STABILITY 0.1
#define MAX_STABILITY 1.0
#define MIN_DIFFICULTY 0.1
#define MAX_DIFFICULTY 1.0
#define MIN_INTERVAL 600 // 10分钟
#define MAX_INTERVAL 31536000 // 1年

// 算法参数结构
typedef struct {
    double alpha;           // 稳定性增长系数
    double beta;            // 时间衰减系数
    double gamma;           // 失败衰减系数
    double difficulty_factor; // 难度调整系数
    double time_factor_fast;  // 快速反应系数
    double time_factor_slow;  // 慢速反应系数
    long time_threshold_fast; // 快速反应阈值(毫秒)
    long time_threshold_slow; // 慢速反应阈值(毫秒)
} MemAlgorithmParams;

// 默认参数配置
static const MemAlgorithmParams default_params = {
    .alpha = 0.28,
    .beta = 0.64,
    .gamma = 1.45,
    .difficulty_factor = 0.12,
    .time_factor_fast = 1.2,
    .time_factor_slow = 0.85,
    .time_threshold_fast = 1500,
    .time_threshold_slow = 4000
};

void memsys_update_memory_state(Uen *vocab, int recall_success, long response_time) {
    // 使用默认参数
    const MemAlgorithmParams *params = &default_params;
    
    // 更新复习次数
    vocab->memory.review_count++;
    if (recall_success) {
        vocab->memory.success_count++;
    }
    
    // 计算时间间隔(天)，确保最小间隔
    time_t now = time(NULL);
    double delta_t = difftime(now, vocab->memory.last_review) / 86400.0;
    if (delta_t < 0.01) delta_t = 0.01;
    
    // 基于反应时间的连续调整因子
    double time_factor = 1.0;
    if (response_time < params->time_threshold_fast) {
        // 快速反应 - 使用平滑过渡
        double ratio = (double)response_time / params->time_threshold_fast;
        time_factor = params->time_factor_fast + (1.0 - params->time_factor_fast) * ratio;
    } else if (response_time > params->time_threshold_slow) {
        // 慢速反应 - 使用平滑过渡
        double ratio = (double)(response_time - params->time_threshold_slow) / params->time_threshold_slow;
        time_factor = fmax(params->time_factor_slow, 1.0 - 0.15 * ratio);
    }
    
    // 计算回忆概率 (使用sigmoid函数)
    double recall_probability = 1.0 / (1.0 + exp(-5.0 * (vocab->memory.difficulty - 0.5)));
    
    if (recall_success) {
        // 优化后的LTP强化公式
        double strength_increase = exp(params->alpha) *
                                  (11.0 - 10.0 * vocab->memory.difficulty) *
                                  pow(delta_t, -params->beta);
        
        vocab->memory.stability = vocab->memory.stability * time_factor *
                                 (1.0 + strength_increase);
    } else {
        // 优化后的LTD衰减公式 - 考虑期望回忆概率
        double decay_factor = params->gamma * (1.0 - recall_probability);
        vocab->memory.stability = vocab->memory.stability *
                                 pow(decay_factor, -0.5) *
                                 time_factor;
    }
    
    // 优化难度更新 - 基于实际表现与期望表现的差异
    vocab->memory.difficulty += params->difficulty_factor *
                               (recall_success - recall_probability);
    
    // 边界检查 (确保值在0~1范围内)
    vocab->memory.stability = fmax(MIN_STABILITY, fmin(MAX_STABILITY, vocab->memory.stability));
    vocab->memory.difficulty = fmax(MIN_DIFFICULTY, fmin(MAX_DIFFICULTY, vocab->memory.difficulty));
    
    // 优化间隔计算 - 使用对数增长模型适应0~1的稳定性范围
    double days = log(1.0 + 10.0 * vocab->memory.stability) / log(2.0);
    
    // 转换为秒数并应用边界
    time_t interval = (time_t)(days * 86400);
    interval = fmax(MIN_INTERVAL, fmin(MAX_INTERVAL, interval));
    
    vocab->next_review = now + interval;
    vocab->memory.last_review = now;
    
//    printf("mu\n");
//    PRINT_TIME(vocab->memory.last_review);
//    PRINT_TIME(vocab->next_review);
    
    // 应用睡眠优化 (如果已实现)
    // apply_sleep_optimization(vocab);
}
 
// ===== 睡眠复习处理 =====

void memsys_process_sleep_review(UD *db) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    int current_hour = tm_info->tm_hour;
    
    // 只在晚上9点到12点处理睡眠复习
    if (current_hour >= 21 || current_hour < 24) {
        // 避免过于频繁处理
        if (difftime(now, db->last_sleep_review) > 3600) { // 每小时最多一次
            db->last_sleep_review = now;
            
            for (size_t i = 0; i < db->wordNum; i++) {
                Uen *vocab = &db->Ur[i];
                
                // 如果单词在睡眠优化窗口
                if (vocab->next_review > now && vocab->next_review < now + 86400) {
                    // 应用睡眠优化
                    apply_sleep_optimization(vocab);
                }
            }
        }
    }
}

// ===== 内部辅助函数 =====

static float calculate_initial_stability(float frequency) {
    float stability = 0.35f; // 基础值
//    
//    // 基于词类型调整
//    switch (type) {
//        case CONCRETE_NOUN: stability = 0.4f; break;
//        case ABSTRACT_CONCEPT: stability = 0.25f; break;
//        case VERB: stability = 0.35f; break;
//        case ADJECTIVE: stability = 0.3f; break;
//        case ADVERB: stability = 0.32f; break;
//        case PHRASAL_VERB: stability = 0.28f; break;
//        case IDIOM: stability = 0.22f; break;
//        default: break;
//    }
    
    // 基于词频调整
    stability *= (0.7f + 0.3f * frequency);
//
//    // 基于学习风格调整
//    switch (style) {
//        case VISUAL_LEARNER:
//            if (type == CONCRETE_NOUN) stability *= 1.1f;
//            break;
//        case AUDITORY_LEARNER:
//            if (type == VERB || type == ADVERB) stability *= 1.1f;
//            break;
//        case KINESTHETIC_LEARNER:
//            if (type == PHRASAL_VERB || type == IDIOM) stability *= 1.1f;
//            break;
//        default: break;
//    }
    
    // 边界检查
    if (stability < MIN_STABILITY) stability = MIN_STABILITY;
    if (stability > MAX_STABILITY) stability = MAX_STABILITY;
    
    return stability;
}

static float calculate_initial_difficulty(float frequency) {
    float difficulty = 0.5f; // 基础值
//    
//    // 基于词类型调整
//    switch (type) {
//        case CONCRETE_NOUN: difficulty = 0.3f; break;
//        case ABSTRACT_CONCEPT: difficulty = 0.65f; break;
//        case VERB: difficulty = 0.6f; break;
//        case ADJECTIVE: difficulty = 0.5f; break;
//        case ADVERB: difficulty = 0.55f; break;
//        case PHRASAL_VERB: difficulty = 0.7f; break;
//        case IDIOM: difficulty = 0.75f; break;
//        default: break;
//    }
//    
//    // 基于母语调整（示例逻辑）
//    if (strcmp(native_lang, "zh_CN") == 0) {
//        // 中文母语者特定调整
//        if (type == IDIOM) difficulty *= 1.2f;
//    }
//
    
    difficulty *= (0.6f - 0.4f * frequency);
    
    // 边界检查
    if (difficulty < MIN_DIFFICULTY) difficulty = MIN_DIFFICULTY;
    if (difficulty > MAX_DIFFICULTY) difficulty = MAX_DIFFICULTY;
    
    return difficulty;
}
//
//static time_t calculate_initial_interval(void) {
//    // 基础间隔6小时
//    time_t interval = 6 * 3600;
////    
////    // 基于词类型调整
////    switch (type) {
////        case ABSTRACT_CONCEPT: interval = 4 * 3600; break; // 抽象概念提前复习
////        case IDIOM: interval = 5 * 3600; break;
////        default: break;
////    }
////    
////    // 基于学习风格调整
////    switch (style) {
////        case VISUAL_LEARNER: interval += 3600; break; // 视觉学习者稍晚复习
////        case AUDITORY_LEARNER: interval -= 1800; break; // 听觉学习者稍早复习
////        default: break;
////    }
//    
//    return interval;
//}

static void apply_sleep_optimization(Uen *vocab) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    int current_hour = tm_info->tm_hour;
    
    // 只在晚上9点到12点应用睡眠优化
    if (current_hour >= 21 && current_hour < 24) {
        // 如果下次复习在24小时后，提前到1小时后
        if (difftime(vocab->next_review, now) > 86400) {
            vocab->next_review = now + 3600; // 1小时后复习
            vocab->memory.stability *= 1.15f; // 稳定性提升
        }
    }
}

#endif
