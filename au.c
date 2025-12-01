//
//  au.c
//  test
//
//  Created by BoBo W on 2025/7/15.
//

#include "audio_player.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

// 音频播放器内部状态
struct AudioPlayer {
    ma_engine engine;          // 音频引擎
    ma_sound sound;            // 音频对象
    int is_initialized;        // 初始化标志
    int is_playing;            // 播放状态
    int sound_initialized;     // 声音对象是否已初始化
};

// 初始化音频播放器
AudioPlayer* audio_player_init(void) {
    AudioPlayer* player = (AudioPlayer*)malloc(sizeof(AudioPlayer));
    if (!player) {
        fprintf(stderr, "内存分配失败\n");
        return NULL;
    }
    
    memset(player, 0, sizeof(AudioPlayer));
    
    // 初始化音频引擎
    ma_result result = ma_engine_init(NULL, &player->engine);
    if (result != MA_SUCCESS) {
        fprintf(stderr, "音频引擎初始化失败: %s\n", ma_result_description(result));
        free(player);
        return NULL;
    }
    
    player->is_initialized = 1;
    player->sound_initialized = 0; // 声音对象尚未初始化
    return player;
}

// 播放音频文件
int audio_player_play(AudioPlayer* player, const char* filePath) {
    if (!player || !player->is_initialized) {
        fprintf(stderr, "音频播放器未初始化\n");
        return -1;
    }
    
    // 如果声音对象已初始化，先停止并清理
    if (player->sound_initialized) {
        ma_sound_stop(&player->sound);
        ma_sound_uninit(&player->sound);
        player->sound_initialized = 0;
        player->is_playing = 0;
    }
    
    // 加载并播放新音频
    ma_result result = ma_sound_init_from_file(
        &player->engine,
        filePath,
        MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_ASYNC,
        NULL, NULL, &player->sound
    );
    
    if (result != MA_SUCCESS) {
        fprintf(stderr, "无法加载音频文件 '%s': %s\n", filePath, ma_result_description(result));
        return -2;
    }
    
    player->sound_initialized = 1; // 标记声音对象已初始化
    
    // 开始异步播放
    result = ma_sound_start(&player->sound);
    if (result != MA_SUCCESS) {
        fprintf(stderr, "无法开始播放: %s\n", ma_result_description(result));
        ma_sound_uninit(&player->sound);
        player->sound_initialized = 0;
        return -3;
    }
    
    player->is_playing = 1;
//    printf("开始播放: %s\n", filePath);
    return 0;
}

// 检查是否正在播放
int audio_player_is_playing(AudioPlayer* player) {
    if (!player || !player->is_initialized || !player->sound_initialized) {
        return 0;
    }
    
    // 更新播放状态
    player->is_playing = ma_sound_is_playing(&player->sound);
    return player->is_playing;
}

// 停止当前播放
void audio_player_stop(AudioPlayer* player) {
    if (!player || !player->is_initialized || !player->sound_initialized) {
        return;
    }
    
    if (player->is_playing) {
        ma_sound_stop(&player->sound);
        player->is_playing = 0;
        printf("播放已停止\n");
    }
}

// 清理音频资源
void audio_player_cleanup(AudioPlayer* player) {
    if (!player) return;
    
    if (player->is_initialized) {
        // 停止并释放音频对象（如果已初始化）
        if (player->sound_initialized) {
            if (player->is_playing) {
                ma_sound_stop(&player->sound);
            }
            ma_sound_uninit(&player->sound);
        }
        
        // 释放音频引擎
        ma_engine_uninit(&player->engine);
        
        printf("音频资源已释放\n");
    }
    
    free(player);
}
