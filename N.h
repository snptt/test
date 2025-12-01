//
//  N.h
//  test
//
//  Created by BoBo W on 2025/8/14.
//

#ifndef N_H
#define N_H
/*
 1+2V1
 */
#define _XOPEN_SOURCE_EXTENDED 1
#include <locale.h>
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <wchar.h>
#include <wctype.h>
#include "U.h"
#include "S.h"
//#include "N_h.h"
#include "he.h"

#define MAX_LINES 300
#define MAX_PHYS_LINES 300

#define MIN_TERM_WIDTH 100
#define MIN_TERM_HEIGHT 40
#define MAX(x,y) ((x)>(y)?(x):(y))
#define MIN(x,y) ((x)<(y)?(x):(y))



int finish;
int cursor_display_pos(const wchar_t *str, int cursor_index);


// 修改 init_utf8 函数，添加终端尺寸检查
void init_utf8(void) {
    setlocale(LC_ALL, "");
    initscr();
    
    // 检查终端尺寸
    if (COLS < MIN_TERM_WIDTH || LINES < MIN_TERM_HEIGHT) {
        endwin();
        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
                MIN_TERM_WIDTH, MIN_TERM_HEIGHT);
        exit(1);
    }
    
    keypad(stdscr, TRUE);
    raw();
    noecho();
    curs_set(0);
    
    // 启用鼠标支持
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    mouseinterval(0);
    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
    
    if (!has_colors() || !has_ic() || !has_il()) {
        endwin();
        fprintf(stderr, "Your terminal doesn't support required features\n");
        exit(1);
    }
}

//// 优化后的背景检测函数
//bool is_dark_background(void) {
//    // 首先检查是否启用了专注模式
//    const char* focus_mode = getenv("FOCUS_MODE");
//    if (focus_mode && strcmp(focus_mode, "1") == 0) {
//        return true; // 专注模式使用深色背景
//    }
//    
//    if (use_default_colors() != OK) {
//        return true;
//    }
//    
//    const char* _term = getenv("TERM");
//    if (_term && (strstr(_term, "light") || strstr(_term, "Light"))) {
//        return false;
//    }
//    
//    const char* colorfgbg = getenv("COLORFGBG");
//    if (colorfgbg) {
//        char* bg_str = strrchr(colorfgbg, ';');
//        if (bg_str) {
//            bg_str++;
//            int bg = atoi(bg_str);
//            
//            // 扩展浅色背景检测
//            if (bg == 7 || bg == 15) { // 7=浅灰, 15=亮白
//                return false;
//            }
//            // 保持原有深色检测
//            if (bg < 8 && bg != 7) {
//                return true;
//            }
//        }
//    }
//    
//    return true; // 默认深色背景
//}

// 增强版背景检测函数
bool is_dark_background(void) {
    // 首先检查是否设置了强制模式的环境变量
    const char* force_mode = getenv("NCURSES_FORCE_MODE");
    if (force_mode) {
        if (strcmp(force_mode, "dark") == 0) return true;
        if (strcmp(force_mode, "light") == 0) return false;
    }
    
    // macOS 系统外观检测
#ifdef __APPLE__
    FILE *fp = popen("defaults read -g AppleInterfaceStyle 2>/dev/null", "r");
    if (fp != NULL) {
        char result[16];
        if (fgets(result, sizeof(result), fp) != NULL) {
            pclose(fp);
            if (strstr(result, "Dark") != NULL) {
                return true;
            } else {
                return false;
            }
        }
        pclose(fp);
    }
#endif
    
    // 原有检测逻辑
    if (use_default_colors() != OK) {
        return true;
    }
    
    const char* _term = getenv("TERM");
    if (_term && (strstr(_term, "light") || strstr(_term, "Light"))) {
        return false;
    }
    
    const char* colorfgbg = getenv("COLORFGBG");
    if (colorfgbg) {
        char* bg_str = strrchr(colorfgbg, ';');
        if (bg_str) {
            bg_str++;
            int bg = atoi(bg_str);
            
            if (bg == 7 || bg == 15) {
                return false;
            }
            if (bg < 8 && bg != 7) {
                return true;
            }
        }
    }
    
//    // 4. 默认根据时间判断（日间浅色，夜间深色）
//    time_t now = time(NULL);
//    struct tm *tm = localtime(&now);
//    if (tm->tm_hour >= 6 && tm->tm_hour < 18) {
//        return false; // 日间使用浅色
//    }
    
    return true; // 默认深色背景
}

// 颜色对定义 (已在外部初始化)
enum ColorPairs {
    CP_DEFAULT = 1,    // 默认文本
    CP_CLICK_WORD,     // 单词点击后
    CP_HF,       // 记忆佳的单词
    CP_MF,       // 记忆一般单词
    CP_LF,       // 记忆差单词
    CP_NORMAL_WORD,    // 普通单词
    CP_SCROLLBAR,      // 滚动条指示器
    CP_ERROR,          // 错误/警告
    CP_STATUSBAR,      // 状态栏
    CP_HOVER,          // 悬停效果
    CP_TITLE,          // 标题
    CP_SUBTITLE,       // 副标题
    CP_BORDER          // 边框
};

//void init_adaptive_colors(void) {
//    start_color();
//    use_default_colors();
//    
//    bool dark_bg = is_dark_background();
//    
//    if (dark_bg) {
//        // 深色背景方案 - 柔和低对比度，减少视觉疲劳
//        init_pair(CP_DEFAULT,    COLOR_WHITE,      -1);          // 默认文本：纯白
//        init_pair(CP_CLICK_WORD, COLOR_YELLOW,     -1);          // 点击单词：柔和黄色
//        init_pair(CP_HF,         COLOR_CYAN,       -1);          // 记忆佳的单词：青色
//        init_pair(CP_MF,         COLOR_GREEN,      -1);          // 记忆一般单词：柔绿色
//        init_pair(CP_LF,         COLOR_MAGENTA,    -1);          // 记忆差单词：洋红
//        init_pair(CP_NORMAL_WORD,COLOR_WHITE,      -1);          // 普通单词：与默认相同
//        init_pair(CP_SCROLLBAR,  COLOR_BLUE,       COLOR_BLACK); // 滚动条：蓝黑对比
//        init_pair(CP_ERROR,      COLOR_RED,        -1);          // 错误提示：醒目红色
//        init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_BLUE);  // 状态栏：白蓝对比
//        init_pair(CP_HOVER,      COLOR_BLACK,      COLOR_CYAN);  // 悬停：黑青对比
//        init_pair(CP_TITLE,      COLOR_CYAN,       -1);          // 标题：青色
//        init_pair(CP_SUBTITLE,   COLOR_GREEN,      -1);          // 副标题：绿色
//        init_pair(CP_BORDER,     COLOR_BLUE,       -1);          // 边框：深蓝
//    } else {
//        // 浅色背景方案 - 清晰高对比度
//        init_pair(CP_DEFAULT,    COLOR_BLACK,      -1);          // 默认文本：纯黑
//        init_pair(CP_CLICK_WORD, COLOR_BLUE,       -1);          // 点击单词：蓝色
//        init_pair(CP_HF,         COLOR_BLUE,       -1);          // 记忆佳的单词：蓝色
//        init_pair(CP_MF,         COLOR_GREEN,      -1);          // 记忆一般单词：绿色
//        init_pair(CP_LF,         COLOR_RED,        -1);          // 记忆差单词：红色
//        init_pair(CP_NORMAL_WORD,COLOR_BLACK,      -1);          // 普通单词：与默认相同
//        init_pair(CP_SCROLLBAR,  COLOR_BLUE,       COLOR_WHITE); // 滚动条：蓝白对比
//        init_pair(CP_ERROR,      COLOR_RED,        -1);          // 错误提示：红色
//        init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_BLUE);  // 状态栏：白蓝对比
//        init_pair(CP_HOVER,      COLOR_WHITE,      COLOR_BLUE);  // 悬停：白蓝对比
//        init_pair(CP_TITLE,      COLOR_BLUE,       -1);          // 标题：蓝色
//        init_pair(CP_SUBTITLE,   COLOR_GREEN,      -1);          // 副标题：绿色
//        init_pair(CP_BORDER,     COLOR_BLUE,       -1);          // 边框：蓝色
//    }
//}

// 专注型单词学习颜色方案
void init_focus_mode_colors(void) {
    start_color();
    use_default_colors();
    
    // 如果终端支持自定义颜色，定义优化后的颜色
    if (can_change_color() && COLORS >= 16) {
        // 定义专注背景色 - 深蓝灰色 (RGB: 35, 40, 50) - 比之前稍亮一点，减少眼睛压力
        init_color(16, 137, 157, 196);  // 深蓝灰色背景 (35, 40, 50)
        
        // 定义优化的前景色
        init_color(17, 800, 800, 800);  // 柔白色 - 降低亮度，减少眩光
        init_color(18, 600, 800, 1000); // 柔蓝色 - 用于点击和高亮
        init_color(19, 600, 1000, 600); // 柔绿色 - 表示记忆良好
        init_color(20, 1000, 900, 400); // 琥珀色 - 表示中等记忆（比黄色更舒适）
        init_color(21, 1000, 500, 500); // 柔红色 - 表示记忆差
        init_color(22, 700, 600, 900);  // 淡紫色 - 用于边框和辅助元素
        init_color(23, 720, 720, 720);  // 柔灰色 - 降低亮度，减少眩光
        
        // 使用自定义颜色
        init_pair(CP_DEFAULT,    23, 16);  // 默认
        init_pair(CP_CLICK_WORD, 18, 16);  // 柔蓝/深蓝灰 - 点击的单词
        init_pair(CP_HF,         19, 16);  // 柔绿/深蓝灰 - 记忆良好的单词
        init_pair(CP_MF,         20, 16);  // 琥珀/深蓝灰 - 中等记忆单词
        init_pair(CP_LF,         21, 16);  // 柔红/深蓝灰 - 记忆差的单词
        init_pair(CP_NORMAL_WORD,17, 16);  // 柔白/深蓝灰 - 主要文本
        init_pair(CP_SCROLLBAR,  22, 16);  // 淡紫/深蓝灰 - 滚动条
        init_pair(CP_ERROR,      21, 16);  // 柔红/深蓝灰 - 错误提示
        init_pair(CP_STATUSBAR,  17, 22);  // 柔白/淡紫 - 状态栏
        init_pair(CP_HOVER,      16, 18);  // 深蓝灰/柔蓝 - 悬停效果
        init_pair(CP_TITLE,      18, 16);  // 柔蓝/深蓝灰 - 标题
        init_pair(CP_SUBTITLE,   19, 16);  // 柔绿/深蓝灰 - 副标题
        init_pair(CP_BORDER,     22, 16);  // 淡紫/深蓝灰 - 边框
    } else {
        // 回退到标准颜色，但使用更柔和的组合
        init_pair(CP_DEFAULT,    COLOR_WHITE,      COLOR_BLUE);
        init_pair(CP_CLICK_WORD, COLOR_CYAN,       COLOR_BLUE);
        init_pair(CP_HF,         COLOR_GREEN,      COLOR_BLUE);
        init_pair(CP_MF,         COLOR_YELLOW,     COLOR_BLUE);
        init_pair(CP_LF,         COLOR_RED,        COLOR_BLUE);
        init_pair(CP_NORMAL_WORD,COLOR_WHITE,      COLOR_BLUE);
        init_pair(CP_SCROLLBAR,  COLOR_MAGENTA,    COLOR_BLUE);
        init_pair(CP_ERROR,      COLOR_RED,        COLOR_BLUE);
        init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_MAGENTA);
        init_pair(CP_HOVER,      COLOR_BLUE,       COLOR_CYAN);
        init_pair(CP_TITLE,      COLOR_CYAN,       COLOR_BLUE);
        init_pair(CP_SUBTITLE,   COLOR_GREEN,      COLOR_BLUE);
        init_pair(CP_BORDER,     COLOR_MAGENTA,    COLOR_BLUE);
    }
    
    // 设置默认颜色属性为正常（非粗体），减少视觉压力
    attron(A_NORMAL);
}
//// 专注模式颜色对定义
//void init_focus_mode_colors(void) {
//    start_color();
//        use_default_colors();
//        
//        // 如果终端支持自定义颜色，定义更鲜明的颜色
//        if (can_change_color() && COLORS >= 16) {
//            // 定义专注背景色 - 深蓝灰色 (RGB: 30, 35, 45)
//            init_color(16, 118, 137, 176);  // 深蓝灰色背景
//            
//            // 定义更鲜明的前景色
//            init_color(17, 1000, 1000, 1000);  // 纯白色 - 提高默认文字对比度
//            init_color(18, 400, 800, 1000);    // 亮蓝色 - 用于点击单词和标题
//            init_color(19, 400, 1000, 400);    // 亮绿色 - 用于记忆佳的单词
//            init_color(20, 1000, 800, 200);    // 金黄色 - 用于记忆一般单词
//            init_color(21, 1000, 400, 400);    // 亮红色 - 用于记忆差单词和错误
//            init_color(22, 800, 600, 1000);    // 亮紫色 - 用于边框和滚动条
//            
//            // 使用自定义颜色
//            init_pair(CP_DEFAULT,    17, 16);  // 纯白/深蓝灰 - 高对比度
//            init_pair(CP_CLICK_WORD, 18, 16);  // 亮蓝/深蓝灰
//            init_pair(CP_HF,         19, 16);  // 亮绿/深蓝灰
//            init_pair(CP_MF,         20, 16);  // 金黄/深蓝灰
//            init_pair(CP_LF,         21, 16);  // 亮红/深蓝灰
//            init_pair(CP_NORMAL_WORD,17, 16);  // 与默认相同
//            init_pair(CP_SCROLLBAR,  18, 22);  // 亮蓝/亮紫 - 提高对比度
//            init_pair(CP_ERROR,      21, 16);  // 亮红/深蓝灰
//            init_pair(CP_STATUSBAR,  17, 18);  // 白/蓝 - 提高状态栏可见性
//            init_pair(CP_HOVER,      16, 18);  // 深蓝灰/蓝 - 悬停效果更明显
//            init_pair(CP_TITLE,      18, 16);  // 蓝/深蓝灰
//            init_pair(CP_SUBTITLE,   19, 16);  // 绿/深蓝灰
//            init_pair(CP_BORDER,     22, 16);  // 紫/深蓝灰
//        } else {
//            // 回退到标准颜色索引，但使用更亮的变体
//            init_pair(CP_DEFAULT,    COLOR_WHITE,      COLOR_BLUE);
//            init_pair(CP_CLICK_WORD, COLOR_CYAN,       COLOR_BLUE);
//            init_pair(CP_HF,         COLOR_GREEN,      COLOR_BLUE);
//            init_pair(CP_MF,         COLOR_YELLOW,     COLOR_BLUE);
//            init_pair(CP_LF,         COLOR_RED,        COLOR_BLUE);
//            init_pair(CP_NORMAL_WORD,COLOR_WHITE,      COLOR_BLUE);
//            init_pair(CP_SCROLLBAR,  COLOR_CYAN,       COLOR_MAGENTA);
//            init_pair(CP_ERROR,      COLOR_RED,        COLOR_BLUE);
//            init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_CYAN);
//            init_pair(CP_HOVER,      COLOR_BLUE,       COLOR_CYAN);
//            init_pair(CP_TITLE,      COLOR_CYAN,       COLOR_BLUE);
//            init_pair(CP_SUBTITLE,   COLOR_GREEN,      COLOR_BLUE);
//            init_pair(CP_BORDER,     COLOR_MAGENTA,    COLOR_BLUE);
//        }
//    
//    // 设置默认颜色属性为粗体，提高可读性
//    attron(A_BOLD);
//}

// 修改颜色初始化函数
void init_adaptive_colors(void) {
    start_color();
    use_default_colors();
    
    // 检查是否启用了专注模式
    const char* focus_mode = getenv("FOCUS_MODE");
    if (focus_mode && strcmp(focus_mode, "1") == 0) {
        init_focus_mode_colors(); // 使用专注模式颜色
        return;
    }
    
    bool dark_bg = is_dark_background();
    
    if (dark_bg) {
        // 深色背景方案 - 柔和低对比度，减少视觉疲劳
        init_pair(CP_DEFAULT,    COLOR_WHITE,      -1);          // 默认文本：纯白
        init_pair(CP_CLICK_WORD, COLOR_YELLOW,     -1);          // 点击单词：柔和黄色
        init_pair(CP_HF,         COLOR_CYAN,       -1);          // 记忆佳的单词：青色
        init_pair(CP_MF,         COLOR_GREEN,      -1);          // 记忆一般单词：柔绿色
        init_pair(CP_LF,         COLOR_MAGENTA,    -1);          // 记忆差单词：洋红
        init_pair(CP_NORMAL_WORD,COLOR_WHITE,      -1);          // 普通单词：与默认相同
        init_pair(CP_SCROLLBAR,  COLOR_BLUE,       COLOR_BLACK); // 滚动条：蓝黑对比
        init_pair(CP_ERROR,      COLOR_RED,        -1);          // 错误提示：醒目红色
        init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_BLUE);  // 状态栏：白蓝对比
        init_pair(CP_HOVER,      COLOR_BLACK,      COLOR_CYAN);  // 悬停：黑青对比
        init_pair(CP_TITLE,      COLOR_CYAN,       -1);          // 标题：青色
        init_pair(CP_SUBTITLE,   COLOR_GREEN,      -1);          // 副标题：绿色
        init_pair(CP_BORDER,     COLOR_BLUE,       -1);          // 边框：深蓝
    } else {
        // 浅色背景方案 - 清晰高对比度
        init_pair(CP_DEFAULT,    COLOR_BLACK,      -1);          // 默认文本：纯黑
        init_pair(CP_CLICK_WORD, COLOR_BLUE,       -1);          // 点击单词：蓝色
        init_pair(CP_HF,         COLOR_BLUE,       -1);          // 记忆佳的单词：蓝色
        init_pair(CP_MF,         COLOR_GREEN,      -1);          // 记忆一般单词：绿色
        init_pair(CP_LF,         COLOR_RED,        -1);          // 记忆差单词：红色
        init_pair(CP_NORMAL_WORD,COLOR_BLACK,      -1);          // 普通单词：与默认相同
        init_pair(CP_SCROLLBAR,  COLOR_BLUE,       COLOR_WHITE); // 滚动条：蓝白对比
        init_pair(CP_ERROR,      COLOR_RED,        -1);          // 错误提示：红色
        init_pair(CP_STATUSBAR,  COLOR_WHITE,      COLOR_BLUE);  // 状态栏：白蓝对比
        init_pair(CP_HOVER,      COLOR_WHITE,      COLOR_BLUE);  // 悬停：白蓝对比
        init_pair(CP_TITLE,      COLOR_BLUE,       -1);          // 标题：蓝色
        init_pair(CP_SUBTITLE,   COLOR_GREEN,      -1);          // 副标题：绿色
        init_pair(CP_BORDER,     COLOR_BLUE,       -1);          // 边框：蓝色
    }
}

// 计算字符串的显示宽度
int display_width(const char *str) {
    if (!str) return 0;
    
    wchar_t wbuf[1024];
    size_t len = mbstowcs(wbuf, str, 1023);
    if (len == (size_t)-1) {
        return (int)strlen(str);
    }
    wbuf[len] = L'\0';
    
    int width = 0;
    for (size_t i = 0; i < len; i++) {
        int w = wcwidth(wbuf[i]);
        if (w > 0) width += w;
        else width += 1;
    }
    return width;
}

// 查找最长匹配词（大小写不敏感）
int find_longest_match(TrieNode *trie_root, wchar_t *text, int length) {
    if (!trie_root || !text || length <= 0) return 0;
    
    int max_match = 0;
    TrieNode *current = trie_root;
    
    for (int i = 0; i < length; i++) {
        wchar_t wc = towlower(text[i]);
        int found = 0;
        
        for (int j = 0; j < current->child_count; j++) {
            if (current->children[j].ch == wc) {
                current = current->children[j].child;
                found = 1;
                
                if (current->is_end) {
                    max_match = i + 1;
                }
                break;
            }
        }
        
        if (!found) break;
    }
    
    return max_match;
}

// 根据词语获取颜色
int get_word_color(URes *ures, TrieNode *trie_root, wchar_t *word,
                  wchar_t *hovered_word) {
    
    if (!trie_root || !word) return CP_DEFAULT;;

    // 检查是否是悬停的单词（忽略大小写）
    wchar_t lower_hovered[MAX_WORD_LEN];
    wchar_t lower_word[MAX_WORD_LEN];
    
    wcscpy(lower_hovered, hovered_word);
    wcscpy(lower_word, word);
    
    for (int i = 0; lower_hovered[i]; i++) {
        lower_hovered[i] = towlower(lower_hovered[i]);
    }
    for (int i = 0; lower_word[i]; i++) {
        lower_word[i] = towlower(lower_word[i]);
    }
    
    if (wcscmp(lower_word, lower_hovered) == 0) {
        return CP_HOVER; // 悬停颜色
    }

    // 转换为小写用于查找
    wchar_t lower_word2[MAX_WORD_LEN];
    wcscpy(lower_word2, word);
    for (int i = 0; lower_word2[i]; i++) {
        lower_word2[i] = towlower(lower_word2[i]);
    }

    // 在Trie树中查找词
    TrieNode *current = trie_root;
    for (int i = 0; word[i]; i++) {
        int found = 0;
        wchar_t wc = towlower(word[i]);
        for (int j = 0; j < current->child_count; j++) {
            if (current->children[j].ch == wc) {
                current = current->children[j].child;
                found = 1;
                break;
            }
        }
        if (!found) return CP_DEFAULT; // 未找到，使用默认颜色
    }

    char w[MAX_WORD_LEN];
    wcstombs(w, lower_word2, MAX_WORD_LEN);

    cmph_uint32 n = cmph_search(ures->ud.hash, w, (cmph_uint32) strlen(w));
    Uen *en = ures->ud.Ur + n;
    if(en->fingerprint == compute_fingerprint(w, strlen(w))){
        if(en->flag>0){
            if(en->flag>=6){
                return CP_CLICK_WORD;
            }
            if(en->memory.stability>0.7)return CP_HF;
            if(en->memory.stability>0.4)return CP_MF;
            else return CP_LF;
        }else if(en->flag==-1) return CP_DEFAULT;
    }

    return CP_NORMAL_WORD; // 默认颜色
}
//
//// 初始化颜色对
//void init_color_pairs() {
//    start_color();
//    use_default_colors();
//    
//    init_pair(CP_DEFAULT, COLOR_WHITE, COLOR_BLACK);
//    init_pair(CP_TITLE, COLOR_CYAN, COLOR_BLACK);
//    init_pair(CP_SUBTITLE, COLOR_YELLOW, COLOR_BLACK);
//    init_pair(CP_BORDER, COLOR_BLUE, COLOR_BLACK);
//    init_pair(CP_ERROR, COLOR_RED, COLOR_BLACK);
//    init_pair(CP_STATUSBAR, COLOR_BLACK, COLOR_WHITE);
//    // 可以根据需要初始化其他颜色对
//}

// 检查终端大小是否满足最小要求
bool check_terminal_size() {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    
    if (cols < MIN_TERM_WIDTH || rows < MIN_TERM_HEIGHT) {
        return false;
    }
    return true;
}

// 显示终端大小错误信息
void show_size_error() {
    clear();
    attron(COLOR_PAIR(CP_ERROR));
    mvprintw(0, 0, "错误: 终端窗口太小!");
    mvprintw(1, 0, "请调整窗口大小至至少 %dx%d", MIN_TERM_WIDTH, MIN_TERM_HEIGHT);
    mvprintw(3, 0, "按回车键退出...");
    attroff(COLOR_PAIR(CP_ERROR));
    refresh();
}

// 获取当前时间字符串
void get_current_time(char *time_str, size_t max_len) {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    strftime(time_str, max_len, "%Y-%m-%d %H:%M:%S", timeinfo);
}

// 绘制边框
void draw_border() {
    attron(COLOR_PAIR(CP_BORDER));
    
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    
    // 绘制水平边框
    for (int x = 0; x < cols; x++) {
        mvaddch(0, x, ACS_HLINE);
        mvaddch(rows - 1, x, ACS_HLINE);
    }
    
    // 绘制垂直边框
    for (int y = 0; y < rows; y++) {
        mvaddch(y, 0, ACS_VLINE);
        mvaddch(y, cols - 1, ACS_VLINE);
    }
    
    // 绘制角落
    mvaddch(0, 0, ACS_ULCORNER);
    mvaddch(0, cols - 1, ACS_URCORNER);
    mvaddch(rows - 1, 0, ACS_LLCORNER);
    mvaddch(rows - 1, cols - 1, ACS_LRCORNER);
    
    attroff(COLOR_PAIR(CP_BORDER));
}

// 艺术字定义
const char *art_text[] = {
    "  _   _    ___     _______   ____   ___  __  __ _____   ____  _____ ____ _____ ",
    " | | | |  / \\ \\   / / ____| / ___| / _ \\|  \\/  | ____| |  _ \\| ____/ ___|_   _|",
    " | |_| | / _ \\ \\ / /|  _|   \\___ \\| | | | |\\/| |  _|   | |_) |  _| \\___ \\ | |  ",
    " |  _  |/ ___ \\ V / | |___   ___) | |_| | |  | | |___  |  _ <| |___ ___) || |  ",
    " |_| |_/_/   \\_\\_/  |_____| |____/ \\___/|_|  |_|_____| |_| \\_\\_____|____/ |_|  "
};

#define ART_LINES (sizeof(art_text) / sizeof(art_text[0]))

void display_art_text() {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    
    // 计算艺术字的起始行
    int start_y = (rows - ART_LINES) / 2 - 2;
    
    // 显示艺术字
    attron(COLOR_PAIR(CP_SUBTITLE) | A_BOLD);
    for (int i = 0; i < ART_LINES; i++) {
        int len = strlen(art_text[i]);
        int x = (cols - len) / 2;
        mvprintw(start_y + i, x, "%s", art_text[i]);
    }
    attroff(COLOR_PAIR(CP_SUBTITLE) | A_BOLD);
}

// 显示主内容
void display_content() {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    
    // 清屏
    clear();
    
    // 绘制边框
    draw_border();
    
    // 显示艺术字
    display_art_text();
    
    // 显示当前时间
    char time_str[64];
    get_current_time(time_str, sizeof(time_str));
    int time_len = strlen(time_str);
    int time_y = rows - 3;
    int time_x = (cols - time_len) / 2;
    
    attron(COLOR_PAIR(CP_TITLE));
    mvprintw(time_y, time_x, "%s", time_str);
    attroff(COLOR_PAIR(CP_TITLE));
    
//    // 显示按键提示
//    char *hint = "按回车键退出...";
//    mvprintw(rows - 2, (cols - strlen(hint)) / 2, "%s", hint);
    
    refresh();
}

time_t START_LEARNING_TIME, START_RESTING_TIME;
time_t LEARNING_TIME = 1800;
time_t RESTING_TIME = 300;
bool resting;

int Resting() {
    // 设置非阻塞输入
    timeout(100);
    
    int ch;
    bool running = true;
    
    while (running) {
        
        if((time(NULL)-START_RESTING_TIME)>=RESTING_TIME){
            resting = 0;
            break;
        }
        
        // 显示内容
        display_content();
        
        if((time(NULL)-START_RESTING_TIME)>=RESTING_TIME/2){
            // 检查按键
            ch = getch();
            if (ch == '\n' || ch == KEY_ENTER) {  // 检测回车键
                running = false;
                resting = 0;
            }
            
            if(ch ==27){
                finish = 1;
                running = false;
            }
        }
        
        // 短暂休眠以减少CPU使用
        napms(50);
    }
    timeout(-1);
    
    return 0;
}
//3-V1
#define MAX_WORDS_PER_PAGE 500
#define GRID_UNIT_WIDTH 12  // 网格单位宽度（字符数）

// 单词位置信息结构体
typedef struct {
    int start_y;        // 单词起始行
    int start_x;        // 单词起始列
    int grid_span;      // 单词占据的网格单位数
    wchar_t word[MAX_WORD_LEN]; // 单词内容
//    bool clicked;
} WordPosG;

// 内容区域结构体
typedef struct {
    const char **words;      // 单词数组指针
    int word_count;          // 单词总数
    int page_offset;         // 页码偏移
    int grid_cols;           // 每行网格单位数
    int grid_unit_width;     // 每个网格单位的宽度
    int words_per_page;      // 每页最大单词数
    WordPosG *word_positions; // 单词位置数组
    int word_pos_count;      // 记录的单词位置数量
    wchar_t hovered_word[MAX_WORD_LEN]; // 当前悬停的单词
    bool active;             // 区域是否处于活动状态
    int win_y;               // 窗口起始行（绝对坐标）
    int win_x;               // 窗口起始列（绝对坐标）
    int clicked_word[MAX_WORDS_N];
} ContentAreaG;

// 初始化内容区域
void init_content_areaG(ContentAreaG *area, const char **words, int word_count,
                    int content_width, int content_height, int win_y, int win_x) {
    area->words = words;
    area->word_count = word_count;
    area->page_offset = 0;

    // 计算网格布局参数
    area->grid_unit_width = GRID_UNIT_WIDTH;
    area->grid_cols = content_width / area->grid_unit_width;
    if (area->grid_cols < 1) area->grid_cols = 1;

    // 计算每页最大单词数（基于网格布局）
    int grid_rows = content_height;
    area->words_per_page = area->grid_cols * grid_rows;
    if (area->words_per_page < 1) area->words_per_page = 1;

    area->word_positions = malloc(MAX_WORDS_PER_PAGE * sizeof(WordPos));
    area->word_pos_count = 0;
    area->hovered_word[0] = L'\0';
    area->active = false;
    area->win_y = win_y;
    area->win_x = win_x;
    
    memset(area->clicked_word, -1, sizeof(area->clicked_word));
}

void click_resetG(URes *ures, ContentAreaG *area){
    int i=0;
    while (area->clicked_word[i]!=-1&&i<MAX_WORDS_N) {
        Uen *en = ures->ud.Ur + area->clicked_word[i];
        if(en->flag>=6){
//            en->next_review+=31536000;
            en->flag-=8;
//            Testing = i;
        }
        if(en->flag>0){
            en->next_review = time(NULL);
        }
        i++;
    }
}

void cleanup_content_areaG(ContentAreaG *area) {
    if (area->word_positions) {
        free(area->word_positions);
        area->word_positions = NULL;
    }
    area->word_pos_count = 0;
}

// 计算单词需要的网格单位数
int calculate_word_span(const wchar_t *word, int grid_unit_width) {
    int word_width = 0;
    for (int i = 0; word[i] != L'\0'; i++) {
        int cw = wcwidth(word[i]);
        if (cw > 0) word_width += cw;
    }
    
    // 计算需要的网格单位数（向上取整）
    int span = (word_width + grid_unit_width - 1) / grid_unit_width;
    return (span < 1) ? 1 : span;
}

// 处理内容区域的鼠标事件（修复坐标问题）
void handle_content_mouse_eventG(URes *ures, ContentAreaG *area, MEVENT *event) {
    // 重置悬停单词
    area->hovered_word[0] = L'\0';
    
    // 检查鼠标是否在内容窗口内
    if (event->y < area->win_y || event->y >= area->win_y + LINES ||
        event->x < area->win_x || event->x >= area->win_x + COLS) {
        return;
    }
    
    // 遍历所有记录的单词位置
    for (int i = 0; i < area->word_pos_count; i++) {
        WordPosG *wp = &area->word_positions[i];
        
        // 计算单词占据的像素宽度
        int word_width = 0;
        for (int j = 0; j < wcslen(wp->word); j++) {
            word_width += wcwidth(wp->word[j]);
        }
        
        // 计算单词实际结束位置
        int end_x = wp->start_x + word_width;
        
        // 检查鼠标是否在当前单词区域（使用绝对坐标比较）
        if (event->y == wp->start_y &&
            event->x >= wp->start_x &&
            event->x < end_x) {
            
            // 更新悬停单词
            wcscpy(area->hovered_word, wp->word);
            // 处理左键点击事件
            if ((event->bstate & BUTTON1_CLICKED) || (event->bstate & BUTTON1_PRESSED)) {
                if (area->hovered_word[0] != L'\0') {
                    // 处理单词点击
                    int n = on_word_clicked(ures, area->hovered_word);
        //            Testing = n;
                    if(n!=-1){
                        int i=0;
                        while (area->clicked_word[i]!=-1&&i<MAX_WORDS_N) {
                            if(area->clicked_word[i]==n)break;
                            i++;
                        }
                        if(area->clicked_word[i]==-1){
                            area->clicked_word[i]=n;
                        }
                    }
                }
            }
            break;
        }
    }
}

const char ** generate_learned_words(URes *ud, int *res_num){
    int i=0,num=0;
    while (i<ud->ud.wordNum) {
        if(ud->ud.Ur[i].flag>0){
            num++;
        }
        i++;
    }
    *res_num = num;
    const char **res = calloc(num, sizeof(char *));
    i=0;
    int j=0;
    while (i<ud->ud.wordNum) {
        if(ud->ud.Ur[i].flag>0){
            res[j++] = ud->ud.wordList_U[i];
        }
        i++;
    }
    return res;
}

/**
 * @brief 全屏单词网格显示模板（虚拟网格布局）
 *
 * @param parent 父窗口（可为NULL）
 * @param title 标题
 * @param trie_root Trie树根节点（用于单词高亮）
 * @param default_color 默认颜色
 *
 * 功能：在单内容区以虚拟网格布局显示单词，支持整页滚动和鼠标交互
 */
void display_words_grid_fullscreen(
    URes *ures,
    WINDOW *parent,
    const char *title,
//    const char **words,
//    int word_count,
    TrieNode *trie_root,
    int default_color
) {
    int word_count;
    const char **words = generate_learned_words(ures, &word_count);
    
    WINDOW *main_win = parent;
    bool created_window = false;
    int max_y, max_x;
    
    // 设置locale以支持宽字符
    setlocale(LC_ALL, "");
    
    // 创建主窗口（如果未提供）
    if (!parent) {
        main_win = newwin(0, 0, 0, 0); // 使用0,0创建全屏窗口
        keypad(main_win, TRUE);
        curs_set(0);
        created_window = true;
    }
    
    // 获取窗口尺寸
    getmaxyx(stdscr, max_y, max_x);
    if (max_y <= 0) max_y = LINES;
    if (max_x <= 0) max_x = COLS;
    
    // 初始化内容区域
    int content_start_y = 3;      // 内容起始行（标题下方）
    int content_start_x = 1;      // 内容起始列
    int content_height = max_y - 4; // 内容高度（减去标题和状态栏）
    int content_width = max_x - 2;  // 内容宽度（减去边框）
    
    // 确保最小尺寸
    if (content_height < 5) content_height = 5;
    if (content_width < 20) content_width = 20;
    
    // 获取窗口绝对位置
    int win_y, win_x;
    getbegyx(main_win, win_y, win_x);
    
    ContentAreaG content_area;
    init_content_areaG(&content_area, words, word_count, content_width, content_height, win_y, win_x);
    
    // 主事件循环
    int ch;
    while (1) {
        werase(main_win);
        
        // 绘制标题
        wattron(main_win, COLOR_PAIR(CP_TITLE));
        box(main_win, 0, 0);
        wattroff(main_win, COLOR_PAIR(CP_TITLE));
        
//        char test[10];
//        snprintf(test, 10, "flag:%d", ures->ud.Ur[Testing].flag);
        
        wattron(main_win, COLOR_PAIR(8) | A_BOLD);
        int title_len = (int)strlen(title);
        int title_x = (max_x - title_len) / 2;
        if (title_x < 1) title_x = 1;
        mvwprintw(main_win, 1, title_x, "%s", title);
        wattroff(main_win, COLOR_PAIR(8) | A_BOLD);
        
//        wattron(main_win, COLOR_PAIR(8) | A_BOLD);
//        int title_len = strlen(test);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//        mvwprintw(main_win, 1, title_x, "%s", test);
//        wattroff(main_win, COLOR_PAIR(8) | A_BOLD);
        
        // 重置单词位置信息
        content_area.word_pos_count = 0;
        
        // 计算当前页的起始单词索引
        int start_index = content_area.page_offset * content_area.words_per_page;
        int end_index = start_index + content_area.words_per_page;
        if (end_index > word_count) end_index = word_count;
        
        // 虚拟网格布局
        int current_row = 0;
        int current_col = 0;
        
        for (int i = start_index; i < end_index; i++) {
            // 转换单词为宽字符
            wchar_t wword[256];
            size_t wlen = mbstowcs(wword, words[i], 255);
            if (wlen == (size_t)-1) {
                wword[0] = L'?';
                wword[1] = L'\0';
                wlen = 1;
            } else {
                wword[wlen] = L'\0';
            }
            
            // 计算单词需要的网格单位数
            int span = calculate_word_span(wword, content_area.grid_unit_width);
            
            // 检查当前行是否放得下
            if (current_col + span > content_area.grid_cols) {
                current_row++;
                current_col = 0;
                
                // 检查是否超出内容区域
                if (current_row >= content_height) break;
            }
            
            // 计算单词显示位置（窗口绝对坐标）
            int y = win_y + content_start_y + current_row;
            int x = win_x + content_start_x + current_col * content_area.grid_unit_width;
            
            // 计算单词实际宽度
            int word_width = 0;
            for (int j = 0; wword[j] != L'\0'; j++) {
                int cw = wcwidth(wword[j]);
                if (cw > 0) word_width += cw;
            }
            
            // 在网格内居中显示单词
            int grid_width = span * content_area.grid_unit_width;
            int padding = (grid_width - word_width) / 2;
            int display_x = x + (padding > 0 ? padding : 0);
            
            // 记录单词位置（使用窗口绝对坐标）
            if (content_area.word_pos_count < MAX_WORDS_PER_PAGE) {
                WordPosG *wp = &content_area.word_positions[content_area.word_pos_count];
                wp->start_y = y;
                wp->start_x = display_x;
                wp->grid_span = span;
                wcsncpy(wp->word, wword, MAX_WORD_LEN-1);
                wp->word[MAX_WORD_LEN-1] = L'\0';
//                wp->clicked=0;
                content_area.word_pos_count++;
            }
            
            // 获取单词颜色
            int color_idx = get_word_color(ures, trie_root, wword, content_area.hovered_word);
            
            // 绘制单词
            wattron(main_win, COLOR_PAIR(color_idx) | A_BOLD);
            mvwaddwstr(main_win, y - win_y, display_x - win_x, wword); // 转换为窗口相对坐标
            wattroff(main_win, COLOR_PAIR(color_idx) | A_BOLD);
            
            // 移动到下一个网格位置
            current_col += span;
        }
        
        // 绘制状态栏
        wattron(main_win, COLOR_PAIR(6) | A_BOLD);
        int max_pages = (word_count + content_area.words_per_page - 1) / content_area.words_per_page;
        if (max_pages == 0) max_pages = 1;
        
        char status[100];
        snprintf(status, sizeof(status),
                "Page %d/%d | ↑/↓: Scroll | Q: Quit",
                content_area.page_offset + 1, max_pages);
        mvwprintw(main_win, max_y - 2, 1, "%s", status);
        wattroff(main_win, COLOR_PAIR(6) | A_BOLD);
        
        // 绘制滚动条（右侧）
        if (max_pages > 1) {
            int scrollbar_height = content_height;
            int scrollbar_y = win_y + content_start_y;
            int scrollbar_x = win_x + max_x - 2;
            
            // 计算滚动块位置
            float ratio = (float)(content_area.page_offset) / (max_pages - 1);
            int thumb_pos = scrollbar_y + (int)(ratio * (scrollbar_height - 1));
            if (thumb_pos < scrollbar_y) thumb_pos = scrollbar_y;
            if (thumb_pos >= scrollbar_y + scrollbar_height) thumb_pos = scrollbar_y + scrollbar_height - 1;
            
            // 绘制滚动条背景
            wattron(main_win, COLOR_PAIR(1));
            for (int y = scrollbar_y - win_y; y < scrollbar_y - win_y + scrollbar_height; y++) {
                if (y >= 0 && y < max_y) {
                    mvwaddch(main_win, y, max_x - 2, ' ' | A_REVERSE);
                }
            }
            
            // 绘制滚动块
            wattron(main_win, COLOR_PAIR(4) | A_BOLD);
            if (thumb_pos - win_y >= 0 && thumb_pos - win_y < max_y) {
                mvwaddch(main_win, thumb_pos - win_y, max_x - 2, ACS_CKBOARD);
            }
            wattroff(main_win, COLOR_PAIR(4) | A_BOLD);
            
            // 绘制上下指示
            if (content_area.page_offset > 0) {
                mvwaddch(main_win, content_start_y, max_x - 2, ACS_UARROW);
            }
            if (content_area.page_offset < max_pages - 1) {
                mvwaddch(main_win, content_start_y + content_height - 1, max_x - 2, ACS_DARROW);
            }
        }
        
        wrefresh(main_win);
        
        // 获取输入
        ch = wgetch(main_win);
        if (ch == 27 || ch == 'd' || ch == 'D') break;
        
        // 处理鼠标事件
        if (ch == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) == OK) {
                // 处理鼠标事件（使用修复后的函数）
                handle_content_mouse_eventG(ures, &content_area, &event);
                
                // 处理滚动条点击
                int max_pages_val = (word_count + content_area.words_per_page - 1) / content_area.words_per_page;
                if (max_pages_val == 0) max_pages_val = 1;
                
                if (max_pages_val > 1 && event.x == win_x + max_x - 2) {
                    if (event.y == win_y + content_start_y && content_area.page_offset > 0) {
                        content_area.page_offset--;
                    }
                    else if (event.y == win_y + content_start_y + content_height - 1 &&
                            content_area.page_offset < max_pages_val - 1) {
                        content_area.page_offset++;
                    }
                    else {
                        // 计算点击位置对应的页码
                        float ratio = (float)(event.y - (win_y + content_start_y)) / content_height;
                        content_area.page_offset = (int)(ratio * (max_pages_val - 1));
                        if (content_area.page_offset < 0) content_area.page_offset = 0;
                        if (content_area.page_offset >= max_pages_val) content_area.page_offset = max_pages_val - 1;
                    }
//                    if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
//                        refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                                        &top_area, &tabs[active].content_area,
//                                        &bottom1_area, &bottom2_area, &right_area,
//                                        top_content_height, main_content_height,
//                                        bottom_content_height, right_content_width,
//                                        left_width, max_y, title_height, trie_root);
//                    }
                }
            }
            continue;
        }
        
        // 处理键盘滚动
        int max_pages_val = (word_count + content_area.words_per_page - 1) / content_area.words_per_page;
        if (max_pages_val == 0) max_pages_val = 1;
        
        switch(ch) {
            case KEY_UP:
            case 'l':
                if (content_area.page_offset > 0) {
                    content_area.page_offset--;
                }
                break;
                
            case KEY_DOWN:
            case 'k':
                if (content_area.page_offset < max_pages_val - 1) {
                    content_area.page_offset++;
                }
                break;
                
            case KEY_PPAGE:
                content_area.page_offset = (content_area.page_offset > 5) ?
                                          content_area.page_offset - 5 : 0;
                break;
                
            case KEY_NPAGE:
                content_area.page_offset = (content_area.page_offset < max_pages_val - 6) ?
                                          content_area.page_offset + 5 : max_pages_val - 1;
                break;
                
            case KEY_HOME:
                content_area.page_offset = 0;
                break;
                
            case KEY_END:
                content_area.page_offset = max_pages_val - 1;
                break;
        }
    }
    
    click_resetG(ures, &content_area);
    // 清理资源
    cleanup_content_areaG(&content_area);
    free(words);
    
    if (created_window) {
        delwin(main_win);
    }
}

//void draw_scrollable_text(URes *ures, WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int default_color,
//                         int *scroll_offset, TrieNode *trie_root, ContentArea *area) {
//    if (!text || !win || !area) return;
//    
//    // 保留单词位置信息
//    if (!area->word_positions) {
//        area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//    }
//    area->word_pos_count = 0;  // 重置计数器
//    
//    // 应用默认颜色
//    wattron(win, COLOR_PAIR(default_color));
//    
//    // 分割文本为逻辑行
//    char *lines[MAX_LINES];
//    int line_count = 0;
//    char *text_copy = strdup(text);
//    char *line = strtok(text_copy, "\n");
//    
//    while (line && line_count < MAX_LINES) {
//        lines[line_count++] = line;
//        line = strtok(NULL, "\n");
//    }
//    
//    // 物理行信息结构
//    typedef struct {
//        int line_idx;   // 逻辑行索引
//        int char_idx;   // 字符起始索引
//        int char_count; // 字符数量
//        int width;      // 行宽度
//    } PhysicalLine;
//    
//    PhysicalLine *phys_lines = malloc(MAX_LINES * 10 * sizeof(PhysicalLine));
//    int phys_line_count = 0;
//    int total_phys_lines = 0;
//    
//    // 计算物理行 - 确保字符完整性
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) {
//            // UTF-8转换失败时的回退处理
//            wlen = 0;
//            wline[0] = L'\0';
//        } else {
//            wline[wlen] = L'\0';
//        }
//        
//        int current_width = 0;
//        int start_idx = 0;
//        int j = 0;
//        
//        while (j < wlen) {
//            // 查找当前位置开始的最长匹配
//            int match_len = find_longest_match(trie_root, wline + j, wlen - j);
//            int word_width = 0;
//            
//            if (match_len > 0) {
//                // 计算单词宽度
//                for (int k = 0; k < match_len; k++) {
//                    int cw = wcwidth(wline[j + k]);
//                    if (cw > 0) word_width += cw;
//                }
//                
//                // 检查单词是否可以完整放入当前行
//                if (current_width + word_width > width && current_width > 0) {
//                    // 当前行已有内容，无法完整放入单词 - 创建新行
//                    phys_lines[phys_line_count].line_idx = i;
//                    phys_lines[phys_line_count].char_idx = start_idx;
//                    phys_lines[phys_line_count].char_count = j - start_idx;
//                    phys_lines[phys_line_count].width = current_width;
//                    phys_line_count++;
//                    total_phys_lines++;
//                    
//                    // 开始新行
//                    start_idx = j;
//                    current_width = 0;
//                    continue;  // 重新处理当前单词
//                }
//                
//                // 检查单词是否超过行宽
//                if (word_width > width) {
//                    // 单词过长，需要分割
//                    int chars_in_line = 0;
//                    int width_used = 0;
//                    
//                    for (int k = 0; k < match_len; k++) {
//                        int cw = wcwidth(wline[j + k]);
//                        if (cw < 0) cw = 1;
//                        
//                        if (width_used + cw > width) {
//                            // 创建新行
//                            phys_lines[phys_line_count].line_idx = i;
//                            phys_lines[phys_line_count].char_idx = start_idx;
//                            phys_lines[phys_line_count].char_count = j + chars_in_line - start_idx;
//                            phys_lines[phys_line_count].width = width_used;
//                            phys_line_count++;
//                            total_phys_lines++;
//                            
//                            // 开始新行
//                            start_idx = j + chars_in_line;
//                            current_width = 0;
//                            width_used = 0;
//                            
//                            // 继续处理剩余字符
//                            if (width_used + cw > width) {
//                                // 单个字符超过行宽 - 强制分割
//                                chars_in_line++;
//                                break;
//                            }
//                        }
//                        
//                        width_used += cw;
//                        chars_in_line++;
//                    }
//                    
//                    j += chars_in_line;
//                    current_width = width_used;
//                } else {
//                    // 单词可以完整放入当前行
//                    current_width += word_width;
//                    j += match_len;
//                }
//            } else {
//                // ========== 处理非单词字符（包括汉字）==========
//                wchar_t wch = wline[j];
//                int char_width = wcwidth(wch);
//                
//                // 处理无效宽度字符
//                if (char_width < 0) char_width = 1;
//                
//                // 特殊处理行首宽字符
//                if (current_width == 0 && char_width > 1 && char_width > width) {
//                    // 对于过宽的字符，跳过不显示
//                    j++;
//                    continue;
//                }
//                
//                // 宽字符保护：完整字符必须放在同一行
//                if (char_width > 1 && current_width + char_width > width && current_width > 0) {
//                    // 宽字符不能分割 - 创建新行
//                    phys_lines[phys_line_count].line_idx = i;
//                    phys_lines[phys_line_count].char_idx = start_idx;
//                    phys_lines[phys_line_count].char_count = j - start_idx;
//                    phys_lines[phys_line_count].width = current_width;
//                    phys_line_count++;
//                    total_phys_lines++;
//                    
//                    // 开始新行
//                    start_idx = j;
//                    current_width = 0;
//                    continue;
//                }
//                
//                if (current_width + char_width > width) {
//                    // 创建新行
//                    phys_lines[phys_line_count].line_idx = i;
//                    phys_lines[phys_line_count].char_idx = start_idx;
//                    phys_lines[phys_line_count].char_count = j - start_idx;
//                    phys_lines[phys_line_count].width = current_width;
//                    phys_line_count++;
//                    total_phys_lines++;
//                    
//                    // 开始新行
//                    start_idx = j;
//                    current_width = 0;
//                    continue;
//                }
//                
//                current_width += char_width;
//                j++;
//            }
//        }
//        
//        // 添加剩余部分作为最后一行
//        if (j > start_idx) {
//            phys_lines[phys_line_count].line_idx = i;
//            phys_lines[phys_line_count].char_idx = start_idx;
//            phys_lines[phys_line_count].char_count = j - start_idx;
//            phys_lines[phys_line_count].width = current_width;
//            phys_line_count++;
//            total_phys_lines++;
//        }
//    }
//    
//    // 滚动边界检查
//    int max_scroll = (total_phys_lines > height) ? total_phys_lines - height : 0;
//    if (*scroll_offset > max_scroll) *scroll_offset = max_scroll;
//    if (*scroll_offset < 0) *scroll_offset = 0;
//    
//    // 绘制可见内容
//    int current_y = start_y;
//    int skip_count = *scroll_offset;
//    int phys_index = 0;
//    
//    // 跳过不可见的物理行
//    while (phys_index < phys_line_count && skip_count > 0) {
//        skip_count--;
//        phys_index++;
//    }
//    
//    // 清除内容区域
//    for (int y = start_y; y < start_y + height; y++) {
//        for (int x = start_x; x < start_x + width; x++) {
//            if (y >= 0 && y < getmaxy(win) && x >= 0 && x < getmaxx(win)) {
//                mvwaddch(win, y, x, ' ');
//            }
//        }
//    }
//    
//    // 绘制可见物理行
//    for (; phys_index < phys_line_count && current_y < start_y + height; phys_index++) {
//        PhysicalLine *pl = &phys_lines[phys_index];
//        char *logical_line = lines[pl->line_idx];
//        
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, logical_line, 1023);
//        if (wlen == (size_t)-1) {
//            // UTF-8转换失败时的回退处理
//            wlen = 0;
//            wline[0] = L'\0';
//        } else {
//            wline[wlen] = L'\0';
//        }
//        
//        int current_x = start_x;
//        
//        // 处理当前物理行中的字符
//        int j = pl->char_idx;
//        int end_idx = pl->char_idx + pl->char_count;
//        
//        while (j < end_idx && current_x < start_x + width) {
//            // 查找当前位置开始的最长匹配
//            int match_len = find_longest_match(trie_root, wline + j, end_idx - j);
//            int word_width = 0;
//            
//            if (match_len > 0) {
//                // 获取匹配词
//                wchar_t word_buf[MAX_WORD_LEN];
//                wcsncpy(word_buf, wline + j, match_len);
//                word_buf[match_len] = L'\0';
//                
//                // 计算显示宽度
//                for (int k = 0; k < match_len; k++) {
//                    int cw = wcwidth(wline[j + k]);
//                    if (cw > 0) word_width += cw;
//                }
//                
//                // 记录单词位置（使用窗口内的绝对坐标）
//                if (area->word_pos_count < MAX_WORDS_N) {
//                    WordPos *wp = &area->word_positions[area->word_pos_count];
//                    wp->start_y = current_y;
//                    wp->start_x = current_x;
//                    wp->width = word_width;
//                    wcsncpy(wp->word, word_buf, match_len);
//                    wp->word[match_len] = L'\0';
//                    area->word_pos_count++;
//                }
//                
//                // 获取词颜色（考虑悬停状态）
//                int color_idx = get_word_color(ures, trie_root, word_buf,
//                                              area->hovered_word);
//                
//                // 检查是否完全在边界内
//                if (current_x + word_width <= start_x + width) {
////                    // 转换宽字符为多字节并绘制
////                    char mb_word[MAX_WORD_LEN * 4];
////                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
////                    if (converted == (size_t)-1) mb_word[0] = '\0';
//                    
//                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    mvwaddwstr(win, current_y, current_x, word_buf);
//                    wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    
//                    current_x += word_width;
//                    j += match_len;
//                }
//                else {
//                    // 只绘制可见部分
//                    int available_width = (start_x + width) - current_x;
//                    int chars_to_draw = 0;
//                    int drawn_width = 0;
//                    
//                    for (int k = 0; k < match_len; k++) {
//                        int cw = wcwidth(wline[j + k]);
//                        if (cw < 0) cw = 1;
//                        if (drawn_width + cw > available_width) break;
//                        drawn_width += cw;
//                        chars_to_draw++;
//                    }
//                    
//                    if (chars_to_draw > 0) {
//                        wchar_t partial_word[MAX_WORD_LEN];
//                        wcsncpy(partial_word, word_buf, chars_to_draw);
//                        partial_word[chars_to_draw] = L'\0';
//                        
////                        char mb_partial[MAX_WORD_LEN * 4];
////                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
//                        
//                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                        mvwaddwstr(win, current_y, current_x, partial_word);
//                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    }
//                    
//                    j += match_len;
//                    break; // 移动到下一行
//                }
//            } else {
//                // ========== 主要修改点：处理非单词字符（包括汉字）==========
//                wchar_t wch = wline[j];
//                int char_width = wcwidth(wch);
//                if (char_width < 0) char_width = 1;
//
//                // 检查是否超出边界 - 添加更严格的边界检查
//                if (current_x + char_width > start_x + width) {
//                    // 移动到下一行
//                    current_y++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                    
//                    // 宽字符保护：确保新行有足够空间
//                    if (char_width > width) {
//                        // 跳过过宽的字符
//                        j++;
//                        continue;
//                    }
//                }
//
//                // 特殊处理行首宽字符
//                if (current_x == start_x && char_width > 1 && char_width > (start_x + width - current_x)) {
//                    // 跳过无法完整显示的宽字符
//                    j++;
//                    continue;
//                }
//
//                // 直接使用宽字符输出
//                wattron(win, COLOR_PAIR(default_color));
//
//                // 确保字符不会绘制到边框位置
//                if (current_x + char_width <= start_x + width) {
//                    waddnwstr(win, &wch, 1);  // 输出一个宽字符
//                }
//
//                wattroff(win, COLOR_PAIR(default_color));
//                
//                current_x += char_width;
//                j++;
//            }
//        }
//        
//        // 移动到下一行
//        current_y++;
//        if (current_y >= start_y + height) break;
//    }
//    
//    wattroff(win, COLOR_PAIR(default_color));
//    free(text_copy);
//    free(phys_lines);
//    
//    // 绘制滚动条
//    if (total_phys_lines > height) {
//        float ratio = max_scroll > 0 ? (float)*scroll_offset / max_scroll : 0;
//        int scrollbar_height = height > 4 ? height - 2 : height;
//        int scrollbar_pos = start_y + 1 + (int)(ratio * (scrollbar_height - 1));
//        
//        if (scrollbar_pos < start_y + 1) scrollbar_pos = start_y + 1;
//        if (scrollbar_pos >= start_y + scrollbar_height) scrollbar_pos = start_y + scrollbar_height - 1;
//        
//        // 绘制滚动条背景
//        wattron(win, COLOR_PAIR(1));
//        for (int i = start_y + 1; i < start_y + scrollbar_height; i++) {
//            if (start_x + width < getmaxx(win)) {
//                mvwaddch(win, i, start_x + width, ACS_VLINE);
//            }
//        }
//        wattroff(win, COLOR_PAIR(1));
//        
//        // 绘制滚动块
//        if (start_x + width < getmaxx(win)) {
//            wattron(win, COLOR_PAIR(4) | A_REVERSE);
//            mvwaddch(win, scrollbar_pos, start_x + width, ACS_CKBOARD);
//            wattroff(win, COLOR_PAIR(4) | A_REVERSE);
//        }
//        
//        // 绘制滚动条上下指示
//        if (*scroll_offset > 0 && start_x + width < getmaxx(win)) {
//            wattron(win, COLOR_PAIR(4));
//            mvwaddch(win, start_y, start_x + width, ACS_UARROW);
//            wattroff(win, COLOR_PAIR(4));
//        }
//        if (*scroll_offset < max_scroll && start_x + width < getmaxx(win)) {
//            wattron(win, COLOR_PAIR(4));
//            mvwaddch(win, start_y + height - 1, start_x + width, ACS_DARROW);
//            wattroff(win, COLOR_PAIR(4));
//        }
//    }
//    
//    // 清理边界区域
//    for (int y = start_y; y < start_y + height; y++) {
//        if (y >= 0 && y < getmaxy(win) && start_x + width + 1 < getmaxx(win)) {
//            mvwaddch(win, y, start_x + width + 1, ' ');
//        }
//    }
//}

void draw_scrollable_text(URes *ures, WINDOW *win, int start_y, int start_x,
                         int height, int width,
                         const char *text, int default_color,
                         int *scroll_offset, TrieNode *trie_root, ContentArea *area) {
    if (!text || !win || !area) return;
    
    // 保留单词位置信息
    if (!area->word_positions) {
        area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
    }
    area->word_pos_count = 0;  // 重置计数器
    
    // 应用默认颜色
    wattron(win, COLOR_PAIR(default_color));
    
    // 分割文本为逻辑行
    char *lines[MAX_LINES];
    int line_count = 0;
    char *text_copy = strdup(text);
    char *line = strtok(text_copy, "\n");
    
    while (line && line_count < MAX_LINES) {
        lines[line_count++] = line;
        line = strtok(NULL, "\n");
    }
    
    // 物理行信息结构
    typedef struct {
        int line_idx;   // 逻辑行索引
        int char_idx;   // 字符起始索引
        int char_count; // 字符数量
        int width;      // 行宽度
    } PhysicalLine;
    
    PhysicalLine *phys_lines = malloc(MAX_LINES * 10 * sizeof(PhysicalLine));
    int phys_line_count = 0;
    int total_phys_lines = 0;
    
    // 计算物理行 - 确保字符完整性
    for (int i = 0; i < line_count; i++) {
        wchar_t wline[1024];
        size_t wlen = mbstowcs(wline, lines[i], 1023);
        if (wlen == (size_t)-1) {
            // UTF-8转换失败时的回退处理
            wlen = 0;
            wline[0] = L'\0';
        } else {
            wline[wlen] = L'\0';
        }
        
        // 处理空行
        if (wlen == 0) {
            phys_lines[phys_line_count].line_idx = i;
            phys_lines[phys_line_count].char_idx = 0;
            phys_lines[phys_line_count].char_count = 0;
            phys_lines[phys_line_count].width = 0;
            phys_line_count++;
            total_phys_lines++;
            continue;
        }
        
        int current_width = 0;
        int start_idx = 0;
        int j = 0;
        
        while (j < wlen) {
            // 查找当前位置开始的最长匹配
            int match_len = find_longest_match(trie_root, wline + j, (int)wlen - j);
            
            if (match_len > 0) {
                // 计算单词宽度
                int word_width = 0;
                for (int k = 0; k < match_len; k++) {
                    int cw = wcwidth(wline[j + k]);
                    if (cw > 0) word_width += cw;
                }
                
                // 检查单词是否可以完整放入当前行
                if (current_width + word_width > width && current_width > 0) {
                    // 当前行已有内容，无法完整放入单词 - 创建新行
                    phys_lines[phys_line_count].line_idx = i;
                    phys_lines[phys_line_count].char_idx = start_idx;
                    phys_lines[phys_line_count].char_count = j - start_idx;
                    phys_lines[phys_line_count].width = current_width;
                    phys_line_count++;
                    total_phys_lines++;
                    
                    // 开始新行
                    start_idx = j;
                    current_width = 0;
                    continue;  // 重新处理当前单词
                }
                
                // 检查单词是否超过行宽
                if (word_width > width) {
                    // 单词过长，需要分割
                    int chars_in_line = 0;
                    int width_used = 0;
                    
                    for (int k = 0; k < match_len; k++) {
                        int cw = wcwidth(wline[j + k]);
                        if (cw < 0) cw = 1;
                        
                        if (width_used + cw > width) {
                            // 创建新行
                            phys_lines[phys_line_count].line_idx = i;
                            phys_lines[phys_line_count].char_idx = start_idx;
                            phys_lines[phys_line_count].char_count = j + chars_in_line - start_idx;
                            phys_lines[phys_line_count].width = width_used;
                            phys_line_count++;
                            total_phys_lines++;
                            
                            // 开始新行
                            start_idx = j + chars_in_line;
                            current_width = 0;
                            width_used = 0;
                            
                            // 继续处理剩余字符
                            if (width_used + cw > width) {
                                // 单个字符超过行宽 - 强制分割
                                chars_in_line++;
                                break;
                            }
                        }
                        
                        width_used += cw;
                        chars_in_line++;
                    }
                    
                    j += chars_in_line;
                    current_width = width_used;
                } else {
                    // 单词可以完整放入当前行
                    current_width += word_width;
                    j += match_len;
                }
            } else {
                // ========== 处理非单词字符（包括汉字）==========
                wchar_t wch = wline[j];
                int char_width = wcwidth(wch);
                
                // 处理无效宽度字符
                if (char_width < 0) char_width = 1;
                
                // 检查字符是否可以放入当前行
                if (current_width + char_width > width && current_width > 0) {
                    // 当前行已有内容，无法放入字符 - 创建新行
                    phys_lines[phys_line_count].line_idx = i;
                    phys_lines[phys_line_count].char_idx = start_idx;
                    phys_lines[phys_line_count].char_count = j - start_idx;
                    phys_lines[phys_line_count].width = current_width;
                    phys_line_count++;
                    total_phys_lines++;
                    
                    // 开始新行
                    start_idx = j;
                    current_width = 0;
                    continue;
                }
                
                // 特殊处理行首宽字符
                if (current_width == 0 && char_width > 1 && char_width > width) {
                    // 对于过宽的字符，跳过不显示
                    j++;
                    continue;
                }
                
                // 宽字符保护：完整字符必须放在同一行
                if (char_width > 1 && current_width + char_width > width && current_width > 0) {
                    // 宽字符不能分割 - 创建新行
                    phys_lines[phys_line_count].line_idx = i;
                    phys_lines[phys_line_count].char_idx = start_idx;
                    phys_lines[phys_line_count].char_count = j - start_idx;
                    phys_lines[phys_line_count].width = current_width;
                    phys_line_count++;
                    total_phys_lines++;
                    
                    // 开始新行
                    start_idx = j;
                    current_width = 0;
                    continue;
                }
                
                // 检查字符是否超过行宽
                if (current_width + char_width > width) {
                    // 字符超过行宽 - 强制分割
                    phys_lines[phys_line_count].line_idx = i;
                    phys_lines[phys_line_count].char_idx = start_idx;
                    phys_lines[phys_line_count].char_count = j - start_idx;
                    phys_lines[phys_line_count].width = current_width;
                    phys_line_count++;
                    total_phys_lines++;
                    
                    // 开始新行
                    start_idx = j;
                    current_width = 0;
                    continue;
                }
                
                current_width += char_width;
                j++;
            }
        }
        
        // 添加剩余部分作为最后一行
        if (j > start_idx) {
            phys_lines[phys_line_count].line_idx = i;
            phys_lines[phys_line_count].char_idx = start_idx;
            phys_lines[phys_line_count].char_count = j - start_idx;
            phys_lines[phys_line_count].width = current_width;
            phys_line_count++;
            total_phys_lines++;
        } else if (j == start_idx && current_width == 0) {
            // 处理空行情况
            phys_lines[phys_line_count].line_idx = i;
            phys_lines[phys_line_count].char_idx = start_idx;
            phys_lines[phys_line_count].char_count = 0;
            phys_lines[phys_line_count].width = 0;
            phys_line_count++;
            total_phys_lines++;
        }
    }
    
    // 滚动边界检查
    int max_scroll = (total_phys_lines > height) ? total_phys_lines - height : 0;
    if (*scroll_offset > max_scroll) *scroll_offset = max_scroll;
    if (*scroll_offset < 0) *scroll_offset = 0;
    
    // 绘制可见内容
    int current_y = start_y;
    int skip_count = *scroll_offset;
    int phys_index = 0;
    
    // 跳过不可见的物理行
    while (phys_index < phys_line_count && skip_count > 0) {
        skip_count--;
        phys_index++;
    }
    
    // 清除内容区域
    for (int y = start_y; y < start_y + height; y++) {
        for (int x = start_x; x < start_x + width; x++) {
            if (y >= 0 && y < getmaxy(win) && x >= 0 && x < getmaxx(win)) {
                mvwaddch(win, y, x, ' ');
            }
        }
    }
    
    // 绘制可见物理行
    for (; phys_index < phys_line_count && current_y < start_y + height; phys_index++) {
        PhysicalLine *pl = &phys_lines[phys_index];
        
        // 处理空行
        if (pl->char_count == 0) {
            current_y++;
            continue;
        }
        
        char *logical_line = lines[pl->line_idx];
        
        wchar_t wline[1024];
        size_t wlen = mbstowcs(wline, logical_line, 1023);
        if (wlen == (size_t)-1) {
            // UTF-8转换失败时的回退处理
            wlen = 0;
            wline[0] = L'\0';
        } else {
            wline[wlen] = L'\0';
        }
        
        int current_x = start_x;
        
        // 处理当前物理行中的字符
        int j = pl->char_idx;
        int end_idx = pl->char_idx + pl->char_count;
        
        while (j < end_idx && current_x < start_x + width) {
            // 查找当前位置开始的最长匹配
            int match_len = find_longest_match(trie_root, wline + j, end_idx - j);
            
            if (match_len > 0) {
                // 获取匹配词
                wchar_t word_buf[MAX_WORD_LEN];
                wcsncpy(word_buf, wline + j, match_len);
                word_buf[match_len] = L'\0';
                
                // 计算显示宽度
                int word_width = 0;
                for (int k = 0; k < match_len; k++) {
                    int cw = wcwidth(wline[j + k]);
                    if (cw > 0) word_width += cw;
                }
                
                // 记录单词位置（使用窗口内的绝对坐标）
                if (area->word_pos_count < MAX_WORDS_N) {
                    WordPos *wp = &area->word_positions[area->word_pos_count];
                    wp->start_y = current_y;
                    wp->start_x = current_x;
                    wp->width = word_width;
                    wcsncpy(wp->word, word_buf, match_len);
                    wp->word[match_len] = L'\0';
                    area->word_pos_count++;
                }
                
                // 获取词颜色（考虑悬停状态）
                int color_idx = get_word_color(ures, trie_root, word_buf,
                                              area->hovered_word);
                
                // 检查是否完全在边界内
                if (current_x + word_width <= start_x + width) {
                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
                    mvwaddwstr(win, current_y, current_x, word_buf);
                    wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
                    
                    current_x += word_width;
                    j += match_len;
                }
                else {
                    // 只绘制可见部分
                    int available_width = (start_x + width) - current_x;
                    int chars_to_draw = 0;
                    int drawn_width = 0;
                    
                    for (int k = 0; k < match_len; k++) {
                        int cw = wcwidth(wline[j + k]);
                        if (cw < 0) cw = 1;
                        if (drawn_width + cw > available_width) break;
                        drawn_width += cw;
                        chars_to_draw++;
                    }
                    
                    if (chars_to_draw > 0) {
                        wchar_t partial_word[MAX_WORD_LEN];
                        wcsncpy(partial_word, word_buf, chars_to_draw);
                        partial_word[chars_to_draw] = L'\0';
                        
                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
                        mvwaddwstr(win, current_y, current_x, partial_word);
                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
                    }
                    
                    j += match_len;
                    break; // 移动到下一行
                }
            } else {
                // ========== 处理非单词字符（包括汉字）==========
                wchar_t wch = wline[j];
                int char_width = wcwidth(wch);
                if (char_width < 0) char_width = 1;

                // 检查是否超出边界
                if (current_x + char_width > start_x + width) {
                    // 移动到下一行
                    current_y++;
                    current_x = start_x;
                    if (current_y >= start_y + height) break;
                    
                    // 宽字符保护：确保新行有足够空间
                    if (char_width > width) {
                        // 跳过过宽的字符
                        j++;
                        continue;
                    }
                }

                // 特殊处理行首宽字符
                if (current_x == start_x && char_width > 1 && char_width > (start_x + width - current_x)) {
                    // 跳过无法完整显示的宽字符
                    j++;
                    continue;
                }

                // 直接使用宽字符输出
                wattron(win, COLOR_PAIR(default_color));

                // 确保字符不会绘制到边框位置
                if (current_x + char_width <= start_x + width) {
                    mvwaddnwstr(win, current_y, current_x, &wch, 1);  // 输出一个宽字符
                }

                wattroff(win, COLOR_PAIR(default_color));
                
                current_x += char_width;
                j++;
            }
        }
        
        // 移动到下一行
        current_y++;
        if (current_y >= start_y + height) break;
    }
    
    wattroff(win, COLOR_PAIR(default_color));
    free(text_copy);
    free(phys_lines);
    
    // 绘制滚动条
    if (total_phys_lines > height) {
        float ratio = max_scroll > 0 ? (float)*scroll_offset / max_scroll : 0;
        int scrollbar_height = height > 4 ? height - 2 : height;
        int scrollbar_pos = start_y + 1 + (int)(ratio * (scrollbar_height - 1));
        
        if (scrollbar_pos < start_y + 1) scrollbar_pos = start_y + 1;
        if (scrollbar_pos >= start_y + scrollbar_height) scrollbar_pos = start_y + scrollbar_height - 1;
        
        // 绘制滚动条背景
        wattron(win, COLOR_PAIR(1));
        for (int i = start_y + 1; i < start_y + scrollbar_height; i++) {
            if (start_x + width < getmaxx(win)) {
                mvwaddch(win, i, start_x + width, ACS_VLINE);
            }
        }
        wattroff(win, COLOR_PAIR(1));
        
        // 绘制滚动块
        if (start_x + width < getmaxx(win)) {
            wattron(win, COLOR_PAIR(4) | A_REVERSE);
            mvwaddch(win, scrollbar_pos, start_x + width, ACS_CKBOARD);
            wattroff(win, COLOR_PAIR(4) | A_REVERSE);
        }
        
        // 绘制滚动条上下指示
        if (*scroll_offset > 0 && start_x + width < getmaxx(win)) {
            wattron(win, COLOR_PAIR(4));
            mvwaddch(win, start_y, start_x + width, ACS_UARROW);
            wattroff(win, COLOR_PAIR(4));
        }
        if (*scroll_offset < max_scroll && start_x + width < getmaxx(win)) {
            wattron(win, COLOR_PAIR(4));
            mvwaddch(win, start_y + height - 1, start_x + width, ACS_DARROW);
            wattroff(win, COLOR_PAIR(4));
        }
    }
    
    // 清理边界区域
    for (int y = start_y; y < start_y + height; y++) {
        if (y >= 0 && y < getmaxy(win) && start_x + width + 1 < getmaxx(win)) {
            mvwaddch(win, y, start_x + width + 1, ' ');
        }
    }
}
int clicked_count;
//int Testing;
//int Testing2;
// 自定义函数实现
int on_word_clicked(URes *ures, wchar_t *word) {
    char w[MAX_WORD_LEN];
    wcstombs(w, word, sizeof(w));
//    Testing++;
    cmph_uint32 n = cmph_search(ures->ud.hash, w, (cmph_uint32) strlen(w));
    Uen *en = ures->ud.Ur + n;
    if(en->fingerprint == compute_fingerprint(w, strlen(w))){
        if(en->flag<6){
            if(en->flag==0){
//                int i=0;
//                while (i<history_num) {
//                    
//                    i++;
//                }
                ures->ud._2bLearn[clicked_count] = n;
                en->flag = -2;
            }else if(en->flag==-1){
                en->flag = 0;
            }else if(en->flag>0){
//                en->next_review-=31536000;
//                updateReviewQ(&ures->ud,en);
                manualEnqueue(ures->ud.review, en);
            }
            clicked_count++;
            en->flag+=8;
        }
        else if(en->flag>=6){
            if(en->flag==6){
                int i=0;
                while (i<history_num) {
                    if(ures->ud._2bLearn[i]==n){
                        ures->ud._2bLearn[i]=-1;
                        break;
                    }
                    i++;
                }
            }else if(en->flag==8){
                en->flag=0;
            }else if(en->flag>8){
//                en->next_review+=31536000;
//                updateReviewQ(&ures->ud, NULL);
                removeElement(ures->ud.review, en);
            }
            clicked_count--;
            en->flag-=8;
        }
//        Testing = n;
        return n;
    }
    return -1;
}

void click_reset(URes *ures, ContentArea *area){
//    for (int i=0; i<area->word_pos_count; i++) {
//        if(area->word_positions[i].clicked){
//            char w[MAX_WORD_LEN];
//            wcstombs(w, area->word_positions[i].word, sizeof(w));
//            Testing++;
//            cmph_uint32 n = cmph_search(ures->ud.hash, w, (cmph_uint32) strlen(w));
//            Uen *en = ures->ud.Ur + n;
//            if(en->fingerprint == compute_fingerprint(w, strlen(w))){
//                if(en->flag>=7){
//                    en->next_review+=31536000;
//                    en->flag-=8;
//                }
//            }
//        }
//    }
    int i=0;
    while (area->clicked_word[i]!=-1&&i<MAX_WORDS_N) {
        Uen *en = ures->ud.Ur + area->clicked_word[i];
        if(en->flag>=6){
//            en->next_review+=31536000;
            en->flag-=8;
//            Testing = i;
        }
        if(en->flag>0){
            en->next_review = time(NULL);
        }
        i++;
    }
    clicked_count=0;
}

// 初始化内容区域
void init_content_area(ContentArea *area, const char *content) {
    area->content = content;
    area->scroll_offset = 0;
    area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
    area->word_pos_count = 0;
    area->hovered_word[0] = L'\0';
    area->active = false;
    memset(area->clicked_word, -1, sizeof(area->clicked_word));
}

// 清理内容区域资源
void cleanup_content_area(ContentArea *area) {
    free(area->word_positions);
}

// 处理内容区域的鼠标事件
void handle_content_mouse_event(URes *ures, ContentArea *area, MEVENT *event, int win_y, int win_x,
                              int win_height, int win_width,
                              TrieNode *trie_root, WINDOW *win) {
    // 转换坐标到内容窗口
    int y = event->y - win_y;
    int x = event->x - win_x;
    
    // 忽略边框点击
    if (y <= 0 || y >= win_height - 1 || x <= 0 || x >= win_width - 1) {
        return;
    }
    
    // 设置当前区域为活动区域
    area->active = true;
    
    // 查找鼠标下的单词（使用窗口内的绝对坐标）
    wchar_t current_word[MAX_WORD_LEN] = L"";
    for (int i = 0; i < area->word_pos_count; i++) {
        WordPos *wp = &area->word_positions[i];
        
        // 检查是否在单词区域内
        if (y == wp->start_y &&
            x >= wp->start_x &&
            x < wp->start_x + wp->width) {
            wcscpy(current_word, wp->word);
            break;
        }
    }
    
    // 更新悬停状态
    if (wcscmp(current_word, area->hovered_word) != 0) {
        wcscpy(area->hovered_word, current_word);
    }
    
    // 处理左键点击事件
    if ((event->bstate & BUTTON1_CLICKED) || (event->bstate & BUTTON1_PRESSED)) {
        if (current_word[0] != L'\0') {
            // 处理单词点击
            int n = on_word_clicked(ures, current_word);
//            Testing = n;
            if(n!=-1){
                int i=0;
                while (area->clicked_word[i]!=-1&&i<MAX_WORDS_N) {
                    if(area->clicked_word[i]==n)break;
                    i++;
                }
                if(area->clicked_word[i]==-1){
                    area->clicked_word[i]=n;
                }
            }
        }
    }
}

//// 刷新所有内容区域
//void refresh_all_areas(URes *ures, WINDOW *top_content_win, WINDOW *main_content_win,
//                      WINDOW *bottom1_win, WINDOW *bottom2_win,
//                      WINDOW *right_content_win,
//                      ContentArea *top_area, ContentArea *main_area,
//                      ContentArea *bottom1_area, ContentArea *bottom2_area,
//                      ContentArea *right_area,
//                      int top_content_height, int main_content_height,
//                      int bottom_content_height, int right_content_width,
//                      int left_width, int max_y, int title_height,
//                      TrieNode *trie_root) {
//    // 绘制顶部内容区
//    werase(top_content_win);
//    box(top_content_win, 0, 0);
//    draw_scrollable_text(ures, top_content_win,
//                      1, 1,
//                      top_content_height - 2,
//                      left_width - 2,
//                      top_area->content,
//                      1,
//                      &top_area->scroll_offset,
//                      trie_root,
//                      top_area);
//    wrefresh(top_content_win);
//    
//    // 绘制主内容区
//    werase(main_content_win);
//    box(main_content_win, 0, 0);
//    draw_scrollable_text(ures, main_content_win,
//                      1, 1,
//                      main_content_height - 2,
//                      left_width - 2,
//                      main_area->content,
//                      1,
//                      &main_area->scroll_offset,
//                      trie_root,
//                      main_area);
//    wrefresh(main_content_win);
//    
//    // 绘制底部内容区1
//    werase(bottom1_win);
//    box(bottom1_win, 0, 0);
//    draw_scrollable_text(ures, bottom1_win,
//                      1, 1,
//                      bottom_content_height - 2,
//                      left_width - 2,
//                      bottom1_area->content,
//                      1,
//                      &bottom1_area->scroll_offset,
//                      trie_root,
//                      bottom1_area);
//    wrefresh(bottom1_win);
//    
//    // 绘制底部内容区2
//    werase(bottom2_win);
//    box(bottom2_win, 0, 0);
//    draw_scrollable_text(ures, bottom2_win,
//                      1, 1,
//                      bottom_content_height - 2,
//                      left_width - 2,
//                      bottom2_area->content,
//                      1,
//                      &bottom2_area->scroll_offset,
//                      trie_root,
//                      bottom2_area);
//    wrefresh(bottom2_win);
//    
//    // 绘制右侧内容区
//    werase(right_content_win);
//    box(right_content_win, 0, 0);
//    draw_scrollable_text(ures, right_content_win,
//                      1, 1,
//                      max_y - title_height - 2,
//                      right_content_width - 2,
//                      right_area->content,
//                      1,
//                      &right_area->scroll_offset,
//                      trie_root,
//                      right_area);
//    wrefresh(right_content_win);
//}
// 修改refresh_all_areas函数签名
void refresh_all_areas(URes *ures, WINDOW *top_content_win, WINDOW *main_content_win,
                      WINDOW *bottom1_win, WINDOW *bottom2_win,
                      WINDOW *right_content_win, WINDOW *input_box_win, WINDOW *result_area_win,
                      ContentArea *top_area, ContentArea *main_area,
                      ContentArea *bottom1_area, ContentArea *bottom2_area,
                      ContentArea *right_area, ContentArea *result_area,
                      int top_content_height, int main_content_height,
                      int bottom_content_height, int right_content_width,
                      int left_width, int max_y, int title_height,
                      TrieNode *trie_root,
                      wchar_t *input_buffer) {
    // 绘制顶部内容区
    werase(top_content_win);
    box(top_content_win, 0, 0);
    draw_scrollable_text(ures, top_content_win,
                      1, 1,
                      top_content_height - 2,
                      left_width - 2,
                      top_area->content,
                      1,
                      &top_area->scroll_offset,
                      trie_root,
                      top_area);
    wrefresh(top_content_win);
    
    // 绘制主内容区
    werase(main_content_win);
    box(main_content_win, 0, 0);
    draw_scrollable_text(ures, main_content_win,
                      1, 1,
                      main_content_height - 2,
                      left_width - 2,
                      main_area->content,
                      1,
                      &main_area->scroll_offset,
                      trie_root,
                      main_area);
    wrefresh(main_content_win);
    
    // 绘制底部内容区1
    werase(bottom1_win);
    box(bottom1_win, 0, 0);
    draw_scrollable_text(ures, bottom1_win,
                      1, 1,
                      bottom_content_height - 2,
                      left_width - 2,
                      bottom1_area->content,
                      1,
                      &bottom1_area->scroll_offset,
                      trie_root,
                      bottom1_area);
    wrefresh(bottom1_win);
    
    // 绘制底部内容区2
    werase(bottom2_win);
    box(bottom2_win, 0, 0);
    draw_scrollable_text(ures, bottom2_win,
                      1, 1,
                      bottom_content_height - 2,
                      left_width - 2,
                      bottom2_area->content,
                      1,
                      &bottom2_area->scroll_offset,
                      trie_root,
                      bottom2_area);
    wrefresh(bottom2_win);
    
    // 绘制右侧内容区（上半部分）
    werase(right_content_win);
    box(right_content_win, 0, 0);
    draw_scrollable_text(ures, right_content_win,
                      1, 1,
                      getmaxy(right_content_win) - 2,
                      right_content_width - 2,
                      right_area->content,
                      1,
                      &right_area->scroll_offset,
                      trie_root,
                      right_area);
    wrefresh(right_content_win);
    
    // 绘制输入框 - 不显示边框，增加显示空间
    werase(input_box_win);
    // 在输入框中间显示输入内容
    mvwaddwstr(input_box_win, 0, 1, input_buffer);
    wrefresh(input_box_win);
    
    // 绘制结果显示区
    werase(result_area_win);
    box(result_area_win, 0, 0);
    draw_scrollable_text(ures, result_area_win,
                      1, 1,
                      getmaxy(result_area_win) - 2,
                      right_content_width - 2,
                      result_area->content,
                      1,
                      &result_area->scroll_offset,
                      trie_root,
                      result_area);
    wrefresh(result_area_win);
}
//v3


//void display_template_with_content(
//    URes *ures,
//    WINDOW *parent,
//    const char *title,
//    const char *subtitle,
//    Tab *tabs,
//    int tab_count,
//    int active_tab,
//    SRes *sres,
//    const char *top_content,
//    const char *bottom1_content,
//    const char *bottom2_content,
//    const char *right_content
//) {
//    WINDOW *main_win = parent;
//    bool created_window = false;
//    
//    // 创建主窗口（如果未提供）
//    if (!parent) {
//        main_win = newwin(LINES, COLS, 0, 0);
////        box(main_win, 0, 0);
//        wrefresh(main_win);
//        created_window = true;
//    }
//    
//    // 初始化内容区域
//    ContentArea top_area, bottom1_area, bottom2_area, right_area;
//    
//    init_content_area(&top_area, top_content);
//    init_content_area(&bottom1_area, bottom1_content);
//    init_content_area(&bottom2_area, bottom2_content);
//    init_content_area(&right_area, right_content);
//    
//    // 设置初始活动标签
//    if (active_tab >= 0 && active_tab < tab_count) {
//        tabs[active_tab].content_area.active = true;
//    }
//    
//    // 计算窗口尺寸 - 调整各区域比例
//    int max_y = getmaxy(main_win);
//    int max_x = getmaxx(main_win);
//    
//    // 确保最小尺寸
//    if (max_x < MIN_TERM_WIDTH) max_x = MIN_TERM_WIDTH;
//    if (max_y < MIN_TERM_HEIGHT) max_y = MIN_TERM_HEIGHT;
//    
//    int title_height = 3;  // 增加标题高度
//    int top_content_height = 6; // 增大顶部内容区
//    int tab_height = 1;
//    int main_content_height = (max_y - title_height - top_content_height - tab_height - 2) * 3 / 5;
//    
//    // 计算剩余空间用于底部区域
//    int remaining_height = max_y - title_height - top_content_height - tab_height - main_content_height;
//    int bottom_content_height = remaining_height / 2;
//    
//    // 确保底部区域覆盖到最底部
//    int bottom1_win_height = bottom_content_height;
//    int bottom2_win_height = remaining_height - bottom_content_height;
//    
//    int right_content_width = max_x / 3;
//    int left_width = max_x - right_content_width;
//    
//    // 添加最小高度保护
//    if (main_content_height < 10) main_content_height = 10;
//    if (bottom_content_height < 5) {
//        bottom1_win_height = 5;
//        bottom2_win_height = 5;
//    }
//    
//    // 创建子窗口 - 修改底部窗口高度
//    WINDOW *title_win = derwin(main_win, title_height, max_x, 0, 0);
//    WINDOW *top_content_win = derwin(main_win, top_content_height, left_width, title_height, 0);
//    WINDOW *tab_win = derwin(main_win, tab_height, left_width, title_height + top_content_height, 0);
//    WINDOW *main_content_win = derwin(main_win, main_content_height, left_width,
//                                    title_height + top_content_height + tab_height, 0);
//    WINDOW *bottom1_win = derwin(main_win, bottom1_win_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height, 0);
//    WINDOW *bottom2_win = derwin(main_win, bottom2_win_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height + bottom1_win_height, 0);
//    WINDOW *right_content_win = derwin(main_win, max_y - title_height, right_content_width, title_height, left_width);
//    
//    // 初始化颜色和输入
////    init_adaptive_colors();
//    keypad(main_content_win, TRUE);
//    curs_set(0);
//    
//    TrieNode *trie_root = sres->trie_root;
//    
//    // 主事件循环
//    int ch;
//    int active = active_tab;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(10)); // 边框使用新颜色
//        box(title_win, 0, 0);
//        wattroff(title_win, COLOR_PAIR(10));
//
//        wattron(title_win, COLOR_PAIR(8) | A_BOLD); // 标题使用新颜色
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//        mvwprintw(title_win, 1, title_x, "%s", title); // 居中显示
//        wattroff(title_win, COLOR_PAIR(8) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(9)); // 副标题使用新颜色
//        mvwprintw(title_win, 2, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(9));
//        wrefresh(title_win);
//
//        // 修改标签栏绘制，增加视觉区分
//        // 绘制标签栏
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE); // 活动标签更突出
//                wprintw(tab_win, " [%s] ", tabs[i].label);
//                wattroff(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE);
//            } else {
//                wattron(tab_win, COLOR_PAIR(1) | A_DIM);
//                wprintw(tab_win, " %s ", tabs[i].label);
//                wattroff(tab_win, COLOR_PAIR(1) | A_DIM);
//            }
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//        
//        // 刷新所有内容区域
//        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                         &top_area, &tabs[active].content_area,
//                         &bottom1_area, &bottom2_area, &right_area,
//                         top_content_height, main_content_height,
//                         bottom_content_height, right_content_width,
//                         left_width, max_y, title_height, trie_root);
//        
//        // 状态栏
//        wattron(main_content_win, COLOR_PAIR(6) | A_BOLD);
//        char status[100];
//        snprintf(status, sizeof(status),
//                "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//        mvwprintw(main_content_win, main_content_height - 1, 1, "%s", status);
//        wattroff(main_content_win, COLOR_PAIR(6) | A_BOLD);
//        wrefresh(main_content_win);
//        
//        // 获取输入
//        ch = wgetch(main_content_win);
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//        
//        // 处理鼠标事件
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                // 获取各窗口位置和尺寸
//                int top_win_y = getbegy(top_content_win);
//                int top_win_x = getbegx(top_content_win);
//                int top_win_height = getmaxy(top_content_win);
//                int top_win_width = getmaxx(top_content_win);
//                
//                int main_win_y = getbegy(main_content_win);
//                int main_win_x = getbegx(main_content_win);
//                int main_win_height = getmaxy(main_content_win);
//                int main_win_width = getmaxx(main_content_win);
//                
//                int bottom1_win_y = getbegy(bottom1_win);
//                int bottom1_win_x = getbegx(bottom1_win);
//                int bottom1_win_height = getmaxy(bottom1_win);
//                int bottom1_win_width = getmaxx(bottom1_win);
//                
//                int bottom2_win_y = getbegy(bottom2_win);
//                int bottom2_win_x = getbegx(bottom2_win);
//                int bottom2_win_height = getmaxy(bottom2_win);
//                int bottom2_win_width = getmaxx(bottom2_win);
//                
//                int right_win_y = getbegy(right_content_win);
//                int right_win_x = getbegx(right_content_win);
//                int right_win_height = getmaxy(right_content_win);
//                int right_win_width = getmaxx(right_content_win);
//                
//                // 清除所有区域的活动状态
//                top_area.active = false;
//                bottom1_area.active = false;
//                bottom2_area.active = false;
//                right_area.active = false;
//                for (int i = 0; i < tab_count; i++) {
//                    tabs[i].content_area.active = false;
//                }
//                
//                // 确定鼠标在哪个区域
//                if (event.y >= top_win_y && event.y < top_win_y + top_win_height &&
//                    event.x >= top_win_x && event.x < top_win_x + top_win_width) {
//                    top_area.active = true;
//                    handle_content_mouse_event(ures, &top_area, &event, top_win_y, top_win_x,
//                                             top_win_height, top_win_width,
//                                             trie_root, top_content_win);
//                }
//                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
//                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
//                    tabs[active].content_area.active = true;
//                    handle_content_mouse_event(ures, &tabs[active].content_area, &event, main_win_y, main_win_x,
//                                             main_win_height, main_win_width,
//                                             trie_root, main_content_win);
//                }
//                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
//                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
//                    bottom1_area.active = true;
//                    handle_content_mouse_event(ures, &bottom1_area, &event, bottom1_win_y, bottom1_win_x,
//                                             bottom1_win_height, bottom1_win_width,
//                                             trie_root, bottom1_win);
//                }
//                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
//                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
//                    bottom2_area.active = true;
//                    handle_content_mouse_event(ures, &bottom2_area, &event, bottom2_win_y, bottom2_win_x,
//                                             bottom2_win_height, bottom2_win_width,
//                                             trie_root, bottom2_win);
//                }
//                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
//                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
//                    right_area.active = true;
//                    handle_content_mouse_event(ures, &right_area, &event, right_win_y, right_win_x,
//                                             right_win_height, right_win_width,
//                                             trie_root, right_content_win);
//                }
//                
//                // 如果有单词被点击，刷新所有区域
//                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
//                    refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                                    &top_area, &tabs[active].content_area,
//                                    &bottom1_area, &bottom2_area, &right_area,
//                                    top_content_height, main_content_height,
//                                    bottom_content_height, right_content_width,
//                                    left_width, max_y, title_height, trie_root);
//                }
//            }
//            continue;
//        }
//        
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].content_area.scroll_offset = 0;
//            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
//            
//            // 清除所有区域的活动状态
//            top_area.active = false;
//            bottom1_area.active = false;
//            bottom2_area.active = false;
//            right_area.active = false;
//            for (int i = 0; i < tab_count; i++) {
//                tabs[i].content_area.active = false;
//            }
//            
//            // 设置新标签为活动区域
//            tabs[active].content_area.active = true;
//            continue;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].content_area.scroll_offset = 0;
//            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
//            
//            // 清除所有区域的活动状态
//            top_area.active = false;
//            bottom1_area.active = false;
//            bottom2_area.active = false;
//            right_area.active = false;
//            for (int i = 0; i < tab_count; i++) {
//                tabs[i].content_area.active = false;
//            }
//            
//            // 设置新标签为活动区域
//            tabs[active].content_area.active = true;
//            continue;
//        }
//        
//        // 确定当前活动区域
//        ContentArea *active_area = NULL;
//        
//        if (tabs[active].content_area.active) {
//            active_area = &tabs[active].content_area;
//        } else if (top_area.active) {
//            active_area = &top_area;
//        } else if (bottom1_area.active) {
//            active_area = &bottom1_area;
//        } else if (bottom2_area.active) {
//            active_area = &bottom2_area;
//        } else if (right_area.active) {
//            active_area = &right_area;
//        }
//        
//        // 如果没有活动区域，默认使用主内容区
//        if (!active_area) {
//            active_area = &tabs[active].content_area;
//            active_area->active = true;
//        }
//        
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (active_area->scroll_offset > 0) {
//                active_area->scroll_offset--;
//            }
//        }
//        else if (ch == KEY_DOWN || ch == 'j') {
//            active_area->scroll_offset++;
//        }
//        else if (ch == KEY_PPAGE) {
//            int page_size = 0;
//            if (active_area == &tabs[active].content_area) {
//                page_size = main_content_height - 2;
//            } else if (active_area == &top_area) {
//                page_size = top_content_height - 2;
//            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
//                page_size = bottom_content_height - 2;
//            } else if (active_area == &right_area) {
//                page_size = (max_y - title_height) - 2;
//            }
//            
//            active_area->scroll_offset -= page_size;
//            if (active_area->scroll_offset < 0) active_area->scroll_offset = 0;
//        }
//        else if (ch == KEY_NPAGE) {
//            int page_size = 0;
//            if (active_area == &tabs[active].content_area) {
//                page_size = main_content_height - 2;
//            } else if (active_area == &top_area) {
//                page_size = top_content_height - 2;
//            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
//                page_size = bottom_content_height - 2;
//            } else if (active_area == &right_area) {
//                page_size = (max_y - title_height) - 2;
//            }
//            
//            active_area->scroll_offset += page_size;
//        }
//        
//        // 重绘所有内容区以显示滚动变化
//        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                         &top_area, &tabs[active].content_area,
//                         &bottom1_area, &bottom2_area, &right_area,
//                         top_content_height, main_content_height,
//                         bottom_content_height, right_content_width,
//                         left_width, max_y, title_height, trie_root);
//    }
//    
//    // 清理资源
//    delwin(title_win);
//    delwin(top_content_win);
//    delwin(tab_win);
//    delwin(main_content_win);
//    delwin(bottom1_win);
//    delwin(bottom2_win);
//    delwin(right_content_win);
//    
//    click_reset(ures, &top_area);
//    click_reset(ures, &bottom1_area);
//    click_reset(ures, &bottom2_area);
//    click_reset(ures, &right_area);
//    
//    cleanup_content_area(&top_area);
//    cleanup_content_area(&bottom1_area);
//    cleanup_content_area(&bottom2_area);
//    cleanup_content_area(&right_area);
//    
//    if (created_window) {
//        delwin(main_win);
//    }
//}
//V2
// skip return 1
//int display_template_with_content(
//    URes *ures,
//    WINDOW *parent,
//    const char *title,
//    const char *subtitle,
//    Tab *tabs,
//    int tab_count,
//    int active_tab,
//    SRes *sres,
//    const char *top_content,
//    const char *bottom1_content,
//    const char *bottom2_content,
//    const char *right_content
//) {
//    clicked_count=0;
//    WINDOW *main_win = parent;
//    bool created_window = false;
//    
//    // 创建主窗口（如果未提供）
//    if (!parent) {
//        main_win = newwin(LINES, COLS, 0, 0);
//        wrefresh(main_win);
//        created_window = true;
//    }
//    
//    // 初始化内容区域
//    ContentArea top_area, bottom1_area, bottom2_area, right_area;
//    
//    init_content_area(&top_area, top_content);
//    init_content_area(&bottom1_area, bottom1_content);
//    init_content_area(&bottom2_area, bottom2_content);
//    init_content_area(&right_area, right_content);
//    
//    // 设置初始活动标签
//    if (active_tab >= 0 && active_tab < tab_count) {
//        tabs[active_tab].content_area.active = true;
//    }
//    
//    // 计算窗口尺寸 - 调整各区域比例
//    int max_y = getmaxy(main_win);
//    int max_x = getmaxx(main_win);
//    
//    // 确保最小尺寸
//    if (max_x < MIN_TERM_WIDTH) max_x = MIN_TERM_WIDTH;
//    if (max_y < MIN_TERM_HEIGHT) max_y = MIN_TERM_HEIGHT;
//    
//    int title_height = 3;  // 增加标题高度
//    int top_content_height = 6; // 增大顶部内容区
//    int tab_height = 1;
//    int main_content_height = (max_y - title_height - top_content_height - tab_height - 2) * 3 / 5;
//    
//    // 计算剩余空间用于底部区域
//    int remaining_height = max_y - title_height - top_content_height - tab_height - main_content_height;
//    int bottom_content_height = remaining_height / 2;
//    
//    // 确保底部区域覆盖到最底部
//    int bottom1_win_height = bottom_content_height;
//    int bottom2_win_height = remaining_height - bottom_content_height;
//    
//    int right_content_width = max_x / 3;
//    int left_width = max_x - right_content_width;
//    
//    // 添加最小高度保护
//    if (main_content_height < 10) main_content_height = 10;
//    if (bottom_content_height < 5) {
//        bottom1_win_height = 5;
//        bottom2_win_height = 5;
//    }
//    
//    // 创建子窗口 - 修改底部窗口高度
//    WINDOW *title_win = derwin(main_win, title_height, max_x, 0, 0);
//    WINDOW *top_content_win = derwin(main_win, top_content_height, left_width, title_height, 0);
//    WINDOW *tab_win = derwin(main_win, tab_height, left_width, title_height + top_content_height, 0);
//    WINDOW *main_content_win = derwin(main_win, main_content_height, left_width,
//                                    title_height + top_content_height + tab_height, 0);
//    WINDOW *bottom1_win = derwin(main_win, bottom1_win_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height, 0);
//    WINDOW *bottom2_win = derwin(main_win, bottom2_win_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height + bottom1_win_height, 0);
//    WINDOW *right_content_win = derwin(main_win, max_y - title_height, right_content_width, title_height, left_width);
//    
//    // 初始化颜色和输入
//    keypad(main_content_win, TRUE);
//    curs_set(0);
//    
//    TrieNode *trie_root = sres->trie_root;
//    
//    // 添加标签栏水平滚动支持
//    int tab_scroll_offset = 0;
//    int max_tab_width = 0;
//    
//    // 主事件循环
//    int ch;
//    int active = active_tab;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(10)); // 边框使用新颜色
//        box(title_win, 0, 0);
//        wattroff(title_win, COLOR_PAIR(10));
//
//        wattron(title_win, COLOR_PAIR(8) | A_BOLD); // 标题使用新颜色
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//        mvwprintw(title_win, 1, title_x, "%s", title); // 居中显示
//        wattroff(title_win, COLOR_PAIR(8) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(9)); // 副标题使用新颜色
//        mvwprintw(title_win, 2, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(9));
//        wrefresh(title_win);
//
//        // 计算所有标签的总宽度
//        int total_tab_width = 0;
//        for (int i = 0; i < tab_count; i++) {
//            int tab_width = display_width(tabs[i].label) + 4; // 4 for padding and brackets
//            total_tab_width += tab_width;
//            if (tab_width > max_tab_width) max_tab_width = tab_width;
//        }
//        
//        // 绘制标签栏 - 支持水平滚动
//        werase(tab_win);
//        int x = 2 - tab_scroll_offset; // 应用水平滚动偏移
//        
//        // 如果标签总宽度超过可用空间，显示滚动指示器
//        if (total_tab_width > left_width - 4) {
//            if (tab_scroll_offset > 0) {
//                mvwaddch(tab_win, 0, 0, '<' | A_BOLD | COLOR_PAIR(6));
//            }
//            if (tab_scroll_offset + left_width - 4 < total_tab_width) {
//                mvwaddch(tab_win, 0, left_width - 1, '>' | A_BOLD | COLOR_PAIR(6));
//            }
//        }
//        
//        for (int i = 0; i < tab_count; i++) {
//            int tab_width = display_width(tabs[i].label) + 4;
//            
//            // 只绘制在可见区域内的标签
//            if (x + tab_width > 0 && x < left_width) {
//                if (i == active) {
//                    wattron(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE); // 活动标签更突出
//                    mvwprintw(tab_win, 0, x, " [%s] ", tabs[i].label);
//                    wattroff(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE);
//                } else {
//                    wattron(tab_win, COLOR_PAIR(1) | A_DIM);
//                    mvwprintw(tab_win, 0, x, " %s ", tabs[i].label);
//                    wattroff(tab_win, COLOR_PAIR(1) | A_DIM);
//                }
//            }
//            x += tab_width;
//        }
//        wrefresh(tab_win);
//        
//        // 刷新所有内容区域
//        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                         &top_area, &tabs[active].content_area,
//                         &bottom1_area, &bottom2_area, &right_area,
//                         top_content_height, main_content_height,
//                         bottom_content_height, right_content_width,
//                         left_width, max_y, title_height, trie_root);
//        
//        // 状态栏 - 更新提示信息
//        wattron(main_content_win, COLOR_PAIR(6) | A_BOLD);
//        char status[100];
//        snprintf(status, sizeof(status),
//                "←/→: Scroll Tabs | ↑/↓: Scroll Content | Tab %d/%d | N: Next | ESC",
//                active + 1, tab_count);
//        mvwprintw(main_content_win, main_content_height - 1, 1, "%s", status);
//        wattroff(main_content_win, COLOR_PAIR(6) | A_BOLD);
//        wrefresh(main_content_win);
//        
//        // 获取输入
//        ch = wgetch(main_content_win);
//        if (ch == 27){
//            finish=1;
//            break;
//        }
//        if(ch == 'n' || ch == 'N'){
//            break;
//        }
//        if(ch == 's'){
//            // 清理资源
//            delwin(title_win);
//            delwin(top_content_win);
//            delwin(tab_win);
//            delwin(main_content_win);
//            delwin(bottom1_win);
//            delwin(bottom2_win);
//            delwin(right_content_win);
//            
//            click_reset(ures, &top_area);
//            click_reset(ures, &bottom1_area);
//            click_reset(ures, &bottom2_area);
//            click_reset(ures, &right_area);
//            
//            cleanup_content_area(&top_area);
//            cleanup_content_area(&bottom1_area);
//            cleanup_content_area(&bottom2_area);
//            cleanup_content_area(&right_area);
//            
//            if (created_window) {
//                delwin(main_win);
//            }
//
//            return 1;
//        }
//        
//        // 处理鼠标事件
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                // 获取各窗口位置和尺寸
//                int top_win_y = getbegy(top_content_win);
//                int top_win_x = getbegx(top_content_win);
//                int top_win_height = getmaxy(top_content_win);
//                int top_win_width = getmaxx(top_content_win);
//                
//                int main_win_y = getbegy(main_content_win);
//                int main_win_x = getbegx(main_content_win);
//                int main_win_height = getmaxy(main_content_win);
//                int main_win_width = getmaxx(main_content_win);
//                
//                int bottom1_win_y = getbegy(bottom1_win);
//                int bottom1_win_x = getbegx(bottom1_win);
//                int bottom1_win_height = getmaxy(bottom1_win);
//                int bottom1_win_width = getmaxx(bottom1_win);
//                
//                int bottom2_win_y = getbegy(bottom2_win);
//                int bottom2_win_x = getbegx(bottom2_win);
//                int bottom2_win_height = getmaxy(bottom2_win);
//                int bottom2_win_width = getmaxx(bottom2_win);
//                
//                int right_win_y = getbegy(right_content_win);
//                int right_win_x = getbegx(right_content_win);
//                int right_win_height = getmaxy(right_content_win);
//                int right_win_width = getmaxx(right_content_win);
//                
//                int tab_win_y = getbegy(tab_win);
//                int tab_win_x = getbegx(tab_win);
//                int tab_win_height = getmaxy(tab_win);
//                int tab_win_width = getmaxx(tab_win);
//                
//                // 清除所有区域的活动状态
//                top_area.active = false;
//                bottom1_area.active = false;
//                bottom2_area.active = false;
//                right_area.active = false;
//                for (int i = 0; i < tab_count; i++) {
//                    tabs[i].content_area.active = false;
//                }
//                
//                // 确定鼠标在哪个区域
//                if (event.y >= top_win_y && event.y < top_win_y + top_win_height &&
//                    event.x >= top_win_x && event.x < top_win_x + top_win_width) {
//                    top_area.active = true;
//                    
//                    // 处理鼠标滚轮事件（垂直滚动）
//                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
//                        if (top_area.scroll_offset > 0) {
//                            top_area.scroll_offset--;
//                        }
//                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
//                        top_area.scroll_offset++;
//                    } else {
//                        // 处理点击事件
//                        handle_content_mouse_event(ures, &top_area, &event, top_win_y, top_win_x,
//                                                 top_win_height, top_win_width,
//                                                 trie_root, top_content_win);
//                    }
//                }
//                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
//                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
//                    tabs[active].content_area.active = true;
//                    
//                    // 处理鼠标滚轮事件（垂直滚动）
//                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
//                        if (tabs[active].content_area.scroll_offset > 0) {
//                            tabs[active].content_area.scroll_offset--;
//                        }
//                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
//                        tabs[active].content_area.scroll_offset++;
//                    } else {
//                        // 处理点击事件
//                        handle_content_mouse_event(ures, &tabs[active].content_area, &event, main_win_y, main_win_x,
//                                                 main_win_height, main_win_width,
//                                                 trie_root, main_content_win);
//                    }
//                }
//                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
//                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
//                    bottom1_area.active = true;
//                    
//                    // 处理鼠标滚轮事件（垂直滚动）
//                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
//                        if (bottom1_area.scroll_offset > 0) {
//                            bottom1_area.scroll_offset--;
//                        }
//                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
//                        bottom1_area.scroll_offset++;
//                    } else {
//                        // 处理点击事件
//                        handle_content_mouse_event(ures, &bottom1_area, &event, bottom1_win_y, bottom1_win_x,
//                                                 bottom1_win_height, bottom1_win_width,
//                                                 trie_root, bottom1_win);
//                    }
//                }
//                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
//                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
//                    bottom2_area.active = true;
//                    
//                    // 处理鼠标滚轮事件（垂直滚动）
//                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
//                        if (bottom2_area.scroll_offset > 0) {
//                            bottom2_area.scroll_offset--;
//                        }
//                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
//                        bottom2_area.scroll_offset++;
//                    } else {
//                        // 处理点击事件
//                        handle_content_mouse_event(ures, &bottom2_area, &event, bottom2_win_y, bottom2_win_x,
//                                                 bottom2_win_height, bottom2_win_width,
//                                                 trie_root, bottom2_win);
//                    }
//                }
//                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
//                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
//                    right_area.active = true;
//                    
//                    // 处理鼠标滚轮事件（垂直滚动）
//                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
//                        if (right_area.scroll_offset > 0) {
//                            right_area.scroll_offset--;
//                        }
//                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
//                        right_area.scroll_offset++;
//                    } else {
//                        // 处理点击事件
//                        handle_content_mouse_event(ures, &right_area, &event, right_win_y, right_win_x,
//                                                 right_win_height, right_win_width,
//                                                 trie_root, right_content_win);
//                    }
//                }
//                else if (event.y >= tab_win_y && event.y < tab_win_y + tab_win_height &&
//                         event.x >= tab_win_x && event.x < tab_win_x + tab_win_width) {
//                    // 处理标签栏点击
//                    int click_x = event.x - tab_win_x + tab_scroll_offset;
//                    int current_x = 2;
//                    
//                    for (int i = 0; i < tab_count; i++) {
//                        int tab_width = display_width(tabs[i].label) + 4;
//                        
//                        if (click_x >= current_x && click_x < current_x + tab_width) {
//                            // 点击了此标签
//                            active = i;
//                            tabs[active].content_area.scroll_offset = 0;
//                            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
//                            
//                            // 确保新选中的标签在可视区域内
//                            if (current_x < tab_scroll_offset) {
//                                tab_scroll_offset = current_x - 2;
//                            } else if (current_x + tab_width > tab_scroll_offset + tab_win_width) {
//                                tab_scroll_offset = current_x + tab_width - tab_win_width + 2;
//                            }
//                            
//                            break;
//                        }
//                        current_x += tab_width;
//                    }
//                }
//                
//                // 如果有单词被点击或滚轮事件，刷新所有区域
//                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED | BUTTON4_PRESSED | BUTTON5_PRESSED)) {
//                    refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                                    &top_area, &tabs[active].content_area,
//                                    &bottom1_area, &bottom2_area, &right_area,
//                                    top_content_height, main_content_height,
//                                    bottom_content_height, right_content_width,
//                                    left_width, max_y, title_height, trie_root);
//                }
//            }
//            continue;
//        }
//        
//        // 处理标签栏水平滚动（使用左右箭头键）
//        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
//            int total_tab_width = 0;
//            for (int i = 0; i < tab_count; i++) {
//                total_tab_width += display_width(tabs[i].label) + 4;
//            }
//            
//            if (ch == KEY_LEFT) { // 左箭头
//                tab_scroll_offset = MAX(0, tab_scroll_offset - 5);
//            } else if (ch == KEY_RIGHT) { // 右箭头
//                tab_scroll_offset = MIN(total_tab_width - left_width + 4, tab_scroll_offset + 5);
//            }
//            continue;
//        }
//        
//        // 处理标签切换（使用h和l键）
//        if (ch == 'j') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].content_area.scroll_offset = 0;
//            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
//            
//            // 确保新选中的标签在可视区域内
//            int current_x = 2;
//            for (int i = 0; i < active; i++) {
//                current_x += display_width(tabs[i].label) + 4;
//            }
//            int tab_width = display_width(tabs[active].label) + 4;
//            
//            if (current_x < tab_scroll_offset) {
//                tab_scroll_offset = current_x - 2;
//            } else if (current_x + tab_width > tab_scroll_offset + left_width) {
//                tab_scroll_offset = current_x + tab_width - left_width + 2;
//            }
//            
//            // 清除所有区域的活动状态
//            top_area.active = false;
//            bottom1_area.active = false;
//            bottom2_area.active = false;
//            right_area.active = false;
//            for (int i = 0; i < tab_count; i++) {
//                tabs[i].content_area.active = false;
//            }
//            
//            // 设置新标签为活动区域
//            tabs[active].content_area.active = true;
//            continue;
//        }
//        if (ch == ';') {
//            active = (active + 1) % tab_count;
//            tabs[active].content_area.scroll_offset = 0;
//            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
//            
//            // 确保新选中的标签在可视区域内
//            int current_x = 2;
//            for (int i = 0; i < active; i++) {
//                current_x += display_width(tabs[i].label) + 4;
//            }
//            int tab_width = display_width(tabs[active].label) + 4;
//            
//            if (current_x < tab_scroll_offset) {
//                tab_scroll_offset = current_x - 2;
//            } else if (current_x + tab_width > tab_scroll_offset + left_width) {
//                tab_scroll_offset = current_x + tab_width - left_width + 2;
//            }
//            
//            // 清除所有区域的活动状态
//            top_area.active = false;
//            bottom1_area.active = false;
//            bottom2_area.active = false;
//            right_area.active = false;
//            for (int i = 0; i < tab_count; i++) {
//                tabs[i].content_area.active = false;
//            }
//            
//            // 设置新标签为活动区域
//            tabs[active].content_area.active = true;
//            continue;
//        }
//        
//        // 确定当前活动区域
//        ContentArea *active_area = NULL;
//        
//        if (tabs[active].content_area.active) {
//            active_area = &tabs[active].content_area;
//        } else if (top_area.active) {
//            active_area = &top_area;
//        } else if (bottom1_area.active) {
//            active_area = &bottom1_area;
//        } else if (bottom2_area.active) {
//            active_area = &bottom2_area;
//        } else if (right_area.active) {
//            active_area = &right_area;
//        }
//        
//        // 如果没有活动区域，默认使用主内容区
//        if (!active_area) {
//            active_area = &tabs[active].content_area;
//            active_area->active = true;
//        }
//        
//        // 处理内容滚动（使用上下箭头键）
//        if (ch == KEY_UP || ch == 'j') {
//            if (active_area->scroll_offset > 0) {
//                active_area->scroll_offset--;
//            }
//        }
//        else if (ch == KEY_DOWN || ch == 'k') {
//            active_area->scroll_offset++;
//        }
//        else if (ch == KEY_PPAGE) {
//            int page_size = 0;
//            if (active_area == &tabs[active].content_area) {
//                page_size = main_content_height - 2;
//            } else if (active_area == &top_area) {
//                page_size = top_content_height - 2;
//            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
//                page_size = bottom_content_height - 2;
//            } else if (active_area == &right_area) {
//                page_size = (max_y - title_height) - 2;
//            }
//            
//            active_area->scroll_offset -= page_size;
//            if (active_area->scroll_offset < 0) active_area->scroll_offset = 0;
//        }
//        else if (ch == KEY_NPAGE) {
//            int page_size = 0;
//            if (active_area == &tabs[active].content_area) {
//                page_size = main_content_height - 2;
//            } else if (active_area == &top_area) {
//                page_size = top_content_height - 2;
//            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
//                page_size = bottom_content_height - 2;
//            } else if (active_area == &right_area) {
//                page_size = (max_y - title_height) - 2;
//            }
//            
//            active_area->scroll_offset += page_size;
//        }
//        
//        // 重绘所有内容区以显示滚动变化
//        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
//                         &top_area, &tabs[active].content_area,
//                         &bottom1_area, &bottom2_area, &right_area,
//                         top_content_height, main_content_height,
//                         bottom_content_height, right_content_width,
//                         left_width, max_y, title_height, trie_root);
//    }
//    
//    // 清理资源
//    delwin(title_win);
//    delwin(top_content_win);
//    delwin(tab_win);
//    delwin(main_content_win);
//    delwin(bottom1_win);
//    delwin(bottom2_win);
//    delwin(right_content_win);
//    
//    click_reset(ures, &top_area);
//    click_reset(ures, &bottom1_area);
//    click_reset(ures, &bottom2_area);
//    click_reset(ures, &right_area);
//    
//    cleanup_content_area(&top_area);
//    cleanup_content_area(&bottom1_area);
//    cleanup_content_area(&bottom2_area);
//    cleanup_content_area(&right_area);
//    
//    if (created_window) {
//        delwin(main_win);
//    }
//    return 0;
//}


#define MAX_INPUT_LEN MAX_WORD_LEN
//V3
/*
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
    const char *right_content
) {
    clicked_count = 0;
    WINDOW *main_win = parent;
    bool created_window = false;
    
    // 创建主窗口（如果未提供）
    if (!parent) {
        main_win = newwin(LINES, COLS, 0, 0);
        wrefresh(main_win);
        created_window = true;
    }
    
    // 初始化内容区域
    ContentArea top_area, bottom1_area, bottom2_area, right_area, result_area;
    
    init_content_area(&top_area, top_content);
    init_content_area(&bottom1_area, bottom1_content);
    init_content_area(&bottom2_area, bottom2_content);
    init_content_area(&right_area, right_content);
    init_content_area(&result_area, sres->content);  // 初始化结果显示区
    
    // 设置初始活动标签
    if (active_tab >= 0 && active_tab < tab_count) {
        tabs[active_tab].content_area.active = true;
    }
    
    // 计算窗口尺寸 - 调整各区域比例
    int max_y = getmaxy(main_win);
    int max_x = getmaxx(main_win);
    
    // 确保最小尺寸
    if (max_x < MIN_TERM_WIDTH) max_x = MIN_TERM_WIDTH;
    if (max_y < MIN_TERM_HEIGHT) max_y = MIN_TERM_HEIGHT;
    
    int title_height = 3;  // 增加标题高度
    int top_content_height = 6; // 增大顶部内容区
    int tab_height = 1;
    int main_content_height = (max_y - title_height - top_content_height - tab_height - 2) * 3 / 5;
    
    // 计算剩余空间用于底部区域
    int remaining_height = max_y - title_height - top_content_height - tab_height - main_content_height;
    int bottom_content_height = remaining_height / 2;
    
    // 确保底部区域覆盖到最底部
    int bottom1_win_height = bottom_content_height;
    int bottom2_win_height = remaining_height - bottom_content_height;
    
    int right_content_width = max_x / 3;
    int left_width = max_x - right_content_width;
    
    // 添加最小高度保护
    if (main_content_height < 10) main_content_height = 10;
    if (bottom_content_height < 5) {
        bottom1_win_height = 5;
        bottom2_win_height = 5;
    }
    
    // 计算右侧区域的新布局 - 增加输入框高度
    int right_total_height = max_y - title_height;
    int right_content_height = right_total_height * 5 / 10;  // 上半部分占50%
    int input_box_height = 3;                                // 输入框占3行
    int result_area_height = right_total_height - right_content_height - input_box_height;  // 剩余给结果显示区
    
    // 创建子窗口 - 修改右侧窗口布局
    WINDOW *title_win = derwin(main_win, title_height, max_x, 0, 0);
    WINDOW *top_content_win = derwin(main_win, top_content_height, left_width, title_height, 0);
    WINDOW *tab_win = derwin(main_win, tab_height, left_width, title_height + top_content_height, 0);
    WINDOW *main_content_win = derwin(main_win, main_content_height, left_width,
                                    title_height + top_content_height + tab_height, 0);
    WINDOW *bottom1_win = derwin(main_win, bottom1_win_height, left_width,
                               title_height + top_content_height + tab_height + main_content_height, 0);
    WINDOW *bottom2_win = derwin(main_win, bottom2_win_height, left_width,
                               title_height + top_content_height + tab_height + main_content_height + bottom1_win_height, 0);
    
    // 创建右侧的三个窗口
    WINDOW *right_content_win = derwin(main_win, right_content_height, right_content_width, title_height, left_width);
    WINDOW *input_box_win = derwin(main_win, input_box_height, right_content_width,
                                 title_height + right_content_height, left_width);
    WINDOW *result_area_win = derwin(main_win, result_area_height, right_content_width,
                                   title_height + right_content_height + input_box_height, left_width);
    
    // 初始化颜色和输入
    keypad(main_content_win, TRUE);
    curs_set(0);
    
    TrieNode *trie_root = sres->trie_root;
    
    // 添加标签栏水平滚动支持
    int tab_scroll_offset = 0;
    int max_tab_width = 0;
    
    // 输入框相关变量
    bool input_active = false;
    wchar_t input_buffer[256] = L"";
    int cursor_index = 0;
    
    // 主事件循环
    int ch;
    int active = active_tab;
    while (1) {
        // 如果输入框处于活动状态，直接进入输入处理
        if (input_active) {
            // 保存原始鼠标设置
//            mmask_t orig_mask;
//            mousemask(0, &orig_mask);  // 关闭鼠标事件
            // 输入循环（使用wget_wch支持UTF-8）
            wint_t wch;
            bool input_complete = false;
            
            // 初始光标位置
            werase(input_box_win);
            mvwaddwstr(input_box_win, 1, 1, input_buffer);
            wmove(input_box_win, 1, cursor_display_pos(input_buffer, cursor_index) + 1);
            wrefresh(input_box_win);
            
//            while (!input_complete) {
                int ret = wget_wch(input_box_win, &wch);
                
            if (wch == KEY_MOUSE) {
                MEVENT event;
                if (getmouse(&event) == OK) {
                    
                    int input_win_y = getbegy(input_box_win);
                    int input_win_x = getbegx(input_box_win);
                    int input_win_height = getmaxy(input_box_win);
                    int input_win_width = getmaxx(input_box_win);

                    if (event.y < input_win_y || event.y > input_win_y + input_win_height ||
                             event.x < input_win_x || event.x > input_win_x + input_win_width) {
                        // 点击输入框，激活输入模式
                        input_active = false;
                        curs_set(0);  // 显示光标
                        continue;
                    }
                    
                }
            }
            
                switch (wch) {
                    case KEY_ENTER:  // 处理回车键
                    case '\n':
                        input_complete = true;
                        break;
                        
                    case KEY_BACKSPACE:  // 处理退格键
                    case 127:
                        wclear(input_box_win);
                        if (cursor_index > 0) {
                            cursor_index--;
                            wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                     wcslen(input_buffer) - cursor_index);
                            
                            // 重新显示并移动光标
    //                        wclear(input_box);
                            mvwaddwstr(input_box_win, 0, 0, input_buffer);
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_DC:  // 删除键
                        if (cursor_index < wcslen(input_buffer)) {
                            wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                     wcslen(input_buffer) - cursor_index);
                            
                            // 重新显示并移动光标
                            wclear(input_box_win);
                            mvwaddwstr(input_box_win, 0, 0, input_buffer);
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_LEFT:  // 左箭头
                        if (cursor_index > 0) {
                            cursor_index--;
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_RIGHT:  // 右箭头
                        if (cursor_index < wcslen(input_buffer)) {
                            cursor_index++;
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_HOME:  // Home键
                        cursor_index = 0;
                        wmove(input_box_win, 0, 0);
                        break;
                        
                    case KEY_END:  // End键
                        cursor_index = wcslen(input_buffer);
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box_win, 0, cursor_pos);
                        break;
                        
                    case 27:  // ESC键退出
                        input_buffer[0] = L'\0';
                        input_complete = true;
                        break;
                    default:
    //            }
    //        }
    //        // 处理普通字符输入（包括UTF-8）
    //        else if (iswprint(wch) && wcslen(input_buffer) < 255) {
                // 获取字符宽度
                int char_width = wcwidth(wch);
                if (char_width > 0) {
                    // 在光标位置插入字符
                    if (cursor_index < wcslen(input_buffer)) {
                        wmemmove(&input_buffer[cursor_index+1], &input_buffer[cursor_index],
                                wcslen(input_buffer) - cursor_index + 1);
                    }
                    input_buffer[cursor_index] = (wchar_t)wch;
                    cursor_index++;
                    
                    // 重新显示字符串
                    wclear(input_box_win);
                    mvwaddwstr(input_box_win, 0, 0, input_buffer);
                    
                    // 计算新光标位置
                    int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                    wmove(input_box_win, 0, cursor_pos);
                }
            }
            
                
                // 重新显示输入内容
                werase(input_box_win);
                mvwaddwstr(input_box_win, 1, 1, input_buffer);
                wmove(input_box_win, 1, cursor_display_pos(input_buffer, cursor_index) + 1);
                wrefresh(input_box_win);
                
                // 实时自动完成
                if (wcslen(input_buffer) > 0) {
                    FuzzyMatch results[MAX_RESULTS];
                    int count = autocomplete(input_buffer, sres, MAX_RESULTS, results);
                    
                    // 更新结果显示区
                    cleanup_content_area(&result_area);
                    init_content_area(&result_area, sres->content);
                    
                    // 刷新结果显示区
                    werase(result_area_win);
                    box(result_area_win, 0, 0);
                    draw_scrollable_text(ures, result_area_win,
                                      1, 1,
                                      result_area_height - 2,
                                      right_content_width - 2,
                                      result_area.content,
                                      1,
                                      &result_area.scroll_offset,
                                      trie_root,
                                      &result_area);
                    wrefresh(result_area_win);
                }
//            }
            
//            input_active = false;
            curs_set(0);  // 隐藏光标
//            // 恢复原始鼠标设置
//            mousemask(orig_mask, NULL);
//            ch = wgetch(main_content_win);
//            if (ch == KEY_MOUSE) {
//                MEVENT event;
//                if (getmouse(&event) == OK) {
//
//                    int input_win_y = getbegy(input_box_win);
//                    int input_win_x = getbegx(input_box_win);
//                    int input_win_height = getmaxy(input_box_win);
//                    int input_win_width = getmaxx(input_box_win);
//
//                    if (event.y < input_win_y || event.y > input_win_y + input_win_height ||
//                             event.x < input_win_x || event.x > input_win_x + input_win_width) {
//                        // 点击输入框，激活输入模式
//                        input_active = false;
//                        curs_set(1);  // 显示光标
//                    }
//
//                }
//            }
            if(input_complete)input_active=false;
            
            // 刷新所有区域以恢复正常显示
            refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                             right_content_win, input_box_win, result_area_win,
                             &top_area, &tabs[active].content_area,
                             &bottom1_area, &bottom2_area, &right_area, &result_area,
                             top_content_height, main_content_height,
                             bottom_content_height, right_content_width,
                             left_width, max_y, title_height, trie_root,
                             input_buffer);
            continue;  // 跳过后续事件处理
        }
        
        // 绘制标题区
        werase(title_win);
        wattron(title_win, COLOR_PAIR(10)); // 边框使用新颜色
        box(title_win, 0, 0);
        wattroff(title_win, COLOR_PAIR(10));

        wattron(title_win, COLOR_PAIR(8) | A_BOLD); // 标题使用新颜色
        int title_len = display_width(title);
        int title_x = (max_x - title_len) / 2;
        if (title_x < 1) title_x = 1;
        mvwprintw(title_win, 1, title_x, "%s", title); // 居中显示
        wattroff(title_win, COLOR_PAIR(8) | A_BOLD);

        wattron(title_win, A_DIM | COLOR_PAIR(9)); // 副标题使用新颜色
        mvwprintw(title_win, 2, 1, "%s", subtitle);
        wattroff(title_win, A_DIM | COLOR_PAIR(9));
        wrefresh(title_win);

        // 计算所有标签的总宽度
        int total_tab_width = 0;
        for (int i = 0; i < tab_count; i++) {
            int tab_width = display_width(tabs[i].label) + 4; // 4 for padding and brackets
            total_tab_width += tab_width;
            if (tab_width > max_tab_width) max_tab_width = tab_width;
        }
        
        // 绘制标签栏 - 支持水平滚动
        werase(tab_win);
        int x = 2 - tab_scroll_offset; // 应用水平滚动偏移
        
        // 如果标签总宽度超过可用空间，显示滚动指示器
        if (total_tab_width > left_width - 4) {
            if (tab_scroll_offset > 0) {
                mvwaddch(tab_win, 0, 0, '<' | A_BOLD | COLOR_PAIR(6));
            }
            if (tab_scroll_offset + left_width - 4 < total_tab_width) {
                mvwaddch(tab_win, 0, left_width - 1, '>' | A_BOLD | COLOR_PAIR(6));
            }
        }
        
        for (int i = 0; i < tab_count; i++) {
            int tab_width = display_width(tabs[i].label) + 4;
            
            // 只绘制在可见区域内的标签
            if (x + tab_width > 0 && x < left_width) {
                if (i == active) {
                    wattron(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE); // 活动标签更突出
                    mvwprintw(tab_win, 0, x, " [%s] ", tabs[i].label);
                    wattroff(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE);
                } else {
                    wattron(tab_win, COLOR_PAIR(1) | A_DIM);
                    mvwprintw(tab_win, 0, x, " %s ", tabs[i].label);
                    wattroff(tab_win, COLOR_PAIR(1) | A_DIM);
                }
            }
            x += tab_width;
        }
        wrefresh(tab_win);
        
        // 刷新所有内容区域
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                         right_content_win, input_box_win, result_area_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area, &result_area,
                         top_content_height, main_content_height,
                         bottom_content_height, right_content_width,
                         left_width, max_y, title_height, trie_root,
                         input_buffer);
        
        // 状态栏 - 更新提示信息
        wattron(main_content_win, COLOR_PAIR(6) | A_BOLD);
        char status[100];
        snprintf(status, sizeof(status),
                "←/→: Scroll Tabs | ↑/↓: Scroll Content | Tab %d/%d | N: Next | H: Input | ESC",
                active + 1, tab_count);
        mvwprintw(main_content_win, main_content_height - 1, 1, "%s", status);
        wattroff(main_content_win, COLOR_PAIR(6) | A_BOLD);
        wrefresh(main_content_win);
        
        // 获取输入
        ch = wgetch(main_content_win);
        if (ch == 27){
            finish = 1;
            break;
        }
        if(ch == 'n' || ch == 'N'){
            break;
        }
        if(ch == 's'){
            // 清理资源
            delwin(title_win);
            delwin(top_content_win);
            delwin(tab_win);
            delwin(main_content_win);
            delwin(bottom1_win);
            delwin(bottom2_win);
            delwin(right_content_win);
            delwin(input_box_win);
            delwin(result_area_win);
            
            click_reset(ures, &top_area);
            click_reset(ures, &bottom1_area);
            click_reset(ures, &bottom2_area);
            click_reset(ures, &right_area);
            click_reset(ures, &result_area);
            
            cleanup_content_area(&top_area);
            cleanup_content_area(&bottom1_area);
            cleanup_content_area(&bottom2_area);
            cleanup_content_area(&right_area);
            cleanup_content_area(&result_area);
            
            if (created_window) {
                delwin(main_win);
            }

            return 1;
        }
        
        // 处理输入框激活
        if (ch == 'h' || ch == 'H') {
            input_active = true;
            curs_set(1);  // 显示光标
            continue;
        }
        
        // 处理鼠标事件
        if (ch == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) == OK) {
                // 获取各窗口位置和尺寸
                int top_win_y = getbegy(top_content_win);
                int top_win_x = getbegx(top_content_win);
                int top_win_height = getmaxy(top_content_win);
                int top_win_width = getmaxx(top_content_win);
                
                int main_win_y = getbegy(main_content_win);
                int main_win_x = getbegx(main_content_win);
                int main_win_height = getmaxy(main_content_win);
                int main_win_width = getmaxx(main_content_win);
                
                int bottom1_win_y = getbegy(bottom1_win);
                int bottom1_win_x = getbegx(bottom1_win);
                int bottom1_win_height = getmaxy(bottom1_win);
                int bottom1_win_width = getmaxx(bottom1_win);
                
                int bottom2_win_y = getbegy(bottom2_win);
                int bottom2_win_x = getbegx(bottom2_win);
                int bottom2_win_height = getmaxy(bottom2_win);
                int bottom2_win_width = getmaxx(bottom2_win);
                
                int right_win_y = getbegy(right_content_win);
                int right_win_x = getbegx(right_content_win);
                int right_win_height = getmaxy(right_content_win);
                int right_win_width = getmaxx(right_content_win);
                
                int input_win_y = getbegy(input_box_win);
                int input_win_x = getbegx(input_box_win);
                int input_win_height = getmaxy(input_box_win);
                int input_win_width = getmaxx(input_box_win);
                
                int result_win_y = getbegy(result_area_win);
                int result_win_x = getbegx(result_area_win);
                int result_win_height = getmaxy(result_area_win);
                int result_win_width = getmaxx(result_area_win);
                
                int tab_win_y = getbegy(tab_win);
                int tab_win_x = getbegx(tab_win);
                int tab_win_height = getmaxy(tab_win);
                int tab_win_width = getmaxx(tab_win);
                
                // 清除所有区域的活动状态
                top_area.active = false;
                bottom1_area.active = false;
                bottom2_area.active = false;
                right_area.active = false;
                result_area.active = false;
                for (int i = 0; i < tab_count; i++) {
                    tabs[i].content_area.active = false;
                }
                
                // 确定鼠标在哪个区域
                if (event.y >= top_win_y && event.y < top_win_y + top_win_height &&
                    event.x >= top_win_x && event.x < top_win_x + top_win_width) {
                    top_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (top_area.scroll_offset > 0) {
                            top_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        top_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &top_area, &event, top_win_y, top_win_x,
                                                 top_win_height, top_win_width,
                                                 trie_root, top_content_win);
                    }
                }
                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
                    tabs[active].content_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (tabs[active].content_area.scroll_offset > 0) {
                            tabs[active].content_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        tabs[active].content_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &tabs[active].content_area, &event, main_win_y, main_win_x,
                                                 main_win_height, main_win_width,
                                                 trie_root, main_content_win);
                    }
                }
                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
                    bottom1_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (bottom1_area.scroll_offset > 0) {
                            bottom1_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        bottom1_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &bottom1_area, &event, bottom1_win_y, bottom1_win_x,
                                                 bottom1_win_height, bottom1_win_width,
                                                 trie_root, bottom1_win);
                    }
                }
                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
                    bottom2_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (bottom2_area.scroll_offset > 0) {
                            bottom2_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        bottom2_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &bottom2_area, &event, bottom2_win_y, bottom2_win_x,
                                                 bottom2_win_height, bottom2_win_width,
                                                 trie_root, bottom2_win);
                    }
                }
                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
                    right_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (right_area.scroll_offset > 0) {
                            right_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        right_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &right_area, &event, right_win_y, right_win_x,
                                                 right_win_height, right_win_width,
                                                 trie_root, right_content_win);
                    }
                }
                else if (event.y >= input_win_y && event.y < input_win_y + input_win_height &&
                         event.x >= input_win_x && event.x < input_win_x + input_win_width) {
                    // 点击输入框，激活输入模式
                    input_active = true;
                    curs_set(1);  // 显示光标
                }
                else if (event.y >= result_win_y && event.y < result_win_y + result_win_height &&
                         event.x >= result_win_x && event.x < result_win_x + result_win_width) {
                    result_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (result_area.scroll_offset > 0) {
                            result_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        result_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &result_area, &event, result_win_y, result_win_x,
                                                 result_win_height, result_win_width,
                                                 trie_root, result_area_win);
                    }
                }
                else if (event.y >= tab_win_y && event.y < tab_win_y + tab_win_height &&
                         event.x >= tab_win_x && event.x < tab_win_x + tab_win_width) {
                    // 处理标签栏点击
                    int click_x = event.x - tab_win_x + tab_scroll_offset;
                    int current_x = 2;
                    
                    for (int i = 0; i < tab_count; i++) {
                        int tab_width = display_width(tabs[i].label) + 4;
                        
                        if (click_x >= current_x && click_x < current_x + tab_width) {
                            // 点击了此标签
                            active = i;
                            tabs[active].content_area.scroll_offset = 0;
                            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
                            
                            // 确保新选中的标签在可视区域内
                            if (current_x < tab_scroll_offset) {
                                tab_scroll_offset = current_x - 2;
                            } else if (current_x + tab_width > tab_scroll_offset + tab_win_width) {
                                tab_scroll_offset = current_x + tab_width - tab_win_width + 2;
                            }
                            
                            break;
                        }
                        current_x += tab_width;
                    }
                }
                
                // 如果有单词被点击或滚轮事件，刷新所有区域
                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED | BUTTON4_PRESSED | BUTTON5_PRESSED)) {
                    refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                                    right_content_win, input_box_win, result_area_win,
                                    &top_area, &tabs[active].content_area,
                                    &bottom1_area, &bottom2_area, &right_area, &result_area,
                                    top_content_height, main_content_height,
                                    bottom_content_height, right_content_width,
                                    left_width, max_y, title_height, trie_root,
                                    input_buffer);
                }
            }
            continue;
        }
        
        // 处理标签栏水平滚动（使用左右箭头键）
        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
            int total_tab_width = 0;
            for (int i = 0; i < tab_count; i++) {
                total_tab_width += display_width(tabs[i].label) + 4;
            }
            
            if (ch == KEY_LEFT) { // 左箭头
                tab_scroll_offset = MAX(0, tab_scroll_offset - 5);
            } else if (ch == KEY_RIGHT) { // 右箭头
                tab_scroll_offset = MIN(total_tab_width - left_width + 4, tab_scroll_offset + 5);
            }
            continue;
        }
        
        // 处理标签切换（使用j和;键）
        if (ch == 'j') {
            active = (active - 1 + tab_count) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 确保新选中的标签在可视区域内
            int current_x = 2;
            for (int i = 0; i < active; i++) {
                current_x += display_width(tabs[i].label) + 4;
            }
            int tab_width = display_width(tabs[active].label) + 4;
            
            if (current_x < tab_scroll_offset) {
                tab_scroll_offset = current_x - 2;
            } else if (current_x + tab_width > tab_scroll_offset + left_width) {
                tab_scroll_offset = current_x + tab_width - left_width + 2;
            }
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
            result_area.active = false;
            for (int i = 0; i < tab_count; i++) {
                tabs[i].content_area.active = false;
            }
            
            // 设置新标签为活动区域
            tabs[active].content_area.active = true;
            continue;
        }
        if (ch == ';') {
            active = (active + 1) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 确保新选中的标签在可视区域内
            int current_x = 2;
            for (int i = 0; i < active; i++) {
                current_x += display_width(tabs[i].label) + 4;
            }
            int tab_width = display_width(tabs[active].label) + 4;
            
            if (current_x < tab_scroll_offset) {
                tab_scroll_offset = current_x - 2;
            } else if (current_x + tab_width > tab_scroll_offset + left_width) {
                tab_scroll_offset = current_x + tab_width - left_width + 2;
            }
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
            result_area.active = false;
            for (int i = 0; i < tab_count; i++) {
                tabs[i].content_area.active = false;
            }
            
            // 设置新标签为活动区域
            tabs[active].content_area.active = true;
            continue;
        }
        
        // 确定当前活动区域
        ContentArea *active_area = NULL;
        
        if (tabs[active].content_area.active) {
            active_area = &tabs[active].content_area;
        } else if (top_area.active) {
            active_area = &top_area;
        } else if (bottom1_area.active) {
            active_area = &bottom1_area;
        } else if (bottom2_area.active) {
            active_area = &bottom2_area;
        } else if (right_area.active) {
            active_area = &right_area;
        } else if (result_area.active) {
            active_area = &result_area;
        }
        
        // 如果没有活动区域，默认使用主内容区
        if (!active_area) {
            active_area = &tabs[active].content_area;
            active_area->active = true;
        }
        
        // 处理内容滚动（使用上下箭头键）
        if (ch == KEY_UP || ch == 'j') {
            if (active_area->scroll_offset > 0) {
                active_area->scroll_offset--;
            }
        }
        else if (ch == KEY_DOWN || ch == 'k') {
            active_area->scroll_offset++;
        }
        else if (ch == KEY_PPAGE) {
            int page_size = 0;
            if (active_area == &tabs[active].content_area) {
                page_size = main_content_height - 2;
            } else if (active_area == &top_area) {
                page_size = top_content_height - 2;
            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
                page_size = bottom_content_height - 2;
            } else if (active_area == &right_area) {
                page_size = right_content_height - 2;
            } else if (active_area == &result_area) {
                page_size = result_area_height - 2;
            }
            
            active_area->scroll_offset -= page_size;
            if (active_area->scroll_offset < 0) active_area->scroll_offset = 0;
        }
        else if (ch == KEY_NPAGE) {
            int page_size = 0;
            if (active_area == &tabs[active].content_area) {
                page_size = main_content_height - 2;
            } else if (active_area == &top_area) {
                page_size = top_content_height - 2;
            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
                page_size = bottom_content_height - 2;
            } else if (active_area == &right_area) {
                page_size = right_content_height - 2;
            } else if (active_area == &result_area) {
                page_size = result_area_height - 2;
            }
            
            active_area->scroll_offset += page_size;
        }
        
        // 重绘所有内容区以显示滚动变化
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                         right_content_win, input_box_win, result_area_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area, &result_area,
                         top_content_height, main_content_height,
                         bottom_content_height, right_content_width,
                         left_width, max_y, title_height, trie_root,
                         input_buffer);
    }
    
    // 清理资源
    delwin(title_win);
    delwin(top_content_win);
    delwin(tab_win);
    delwin(main_content_win);
    delwin(bottom1_win);
    delwin(bottom2_win);
    delwin(right_content_win);
    delwin(input_box_win);
    delwin(result_area_win);
    
    click_reset(ures, &top_area);
    click_reset(ures, &bottom1_area);
    click_reset(ures, &bottom2_area);
    click_reset(ures, &right_area);
    click_reset(ures, &result_area);
    
    cleanup_content_area(&top_area);
    cleanup_content_area(&bottom1_area);
    cleanup_content_area(&bottom2_area);
    cleanup_content_area(&right_area);
    cleanup_content_area(&result_area);
    
    if (created_window) {
        delwin(main_win);
    }
    return 0;
}
*/

//V4
// 定义布局管理结构体
typedef struct {
    int title_height;
    int top_content_height;
    int tab_height;
    int main_content_height;
    int bottom1_height;
    int bottom2_height;
    int right_content_width;
    int right_content_height;
    int input_box_height;
    int result_area_height;
    int left_width;
    int max_x;
    int max_y;
} LayoutManager;

// 初始化布局管理器
void init_layout_manager(LayoutManager *layout, int max_y, int max_x) {
    // 确保最小尺寸
    if (max_x < MIN_TERM_WIDTH) max_x = MIN_TERM_WIDTH;
    if (max_y < MIN_TERM_HEIGHT) max_y = MIN_TERM_HEIGHT;
    
    layout->max_x = max_x;
    layout->max_y = max_y;
    
    layout->title_height = 3;  // 增加标题高度
    layout->top_content_height = 8; // 增大顶部内容区
    layout->tab_height = 1;
    layout->main_content_height = (max_y - layout->title_height - layout->top_content_height - layout->tab_height - 2) * 4 / 5;
    
    // 计算剩余空间用于底部区域
    int remaining_height = max_y - layout->title_height - layout->top_content_height - layout->tab_height - layout->main_content_height;
    int bottom_content_height = remaining_height / 3;
    
    // 确保底部区域覆盖到最底部
    layout->bottom1_height = bottom_content_height;
    layout->bottom2_height = remaining_height - bottom_content_height;
    
    layout->right_content_width = max_x / 8;
    layout->left_width = max_x - layout->right_content_width;
    
    // 添加最小高度保护
    if (layout->main_content_height < 10) layout->main_content_height = 10;
    if (bottom_content_height < 3) {
        layout->bottom1_height = 3;
        layout->bottom2_height = 3;
    }
    
    // 计算右侧区域的新布局 - 增加输入框高度
    int right_total_height = max_y - layout->title_height;
    layout->right_content_height = right_total_height * 4 / 7;  // 上半部分占50%
    layout->input_box_height = 1;                                // 输入框占3行
    layout->result_area_height = right_total_height - layout->right_content_height - layout->input_box_height;  // 剩余给结果显示区
}

long seconds_to_minutes(long seconds) {
    // 四舍五入到最接近的整数
    return (long)round(seconds / 60.0);
}

// 函数：将秒数转换为分钟数（向下取整）
long seconds_to_minutes_floor(long seconds) {
    return seconds / 60;
}

// 函数：将秒数转换为分钟数（向上取整）
long seconds_to_minutes_ceil(long seconds) {
    return (seconds + 59) / 60;
}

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
) {
    
    time_t learning_time = time(NULL)-START_LEARNING_TIME;
    if(learning_time > LEARNING_TIME){
        resting = 1;
    }
        
    clicked_count = 0;
    WINDOW *main_win = parent;
    bool created_window = false;
    
    // 创建主窗口（如果未提供）
    if (!parent) {
        main_win = newwin(LINES, COLS, 0, 0);
        wrefresh(main_win);
        created_window = true;
    }
    
    // 初始化内容区域
    ContentArea top_area, bottom1_area, bottom2_area, right_area, result_area;
    
    init_content_area(&top_area, top_content);
    init_content_area(&bottom1_area, bottom1_content);
    init_content_area(&bottom2_area, bottom2_content);
    init_content_area(&right_area, right_content);
    init_content_area(&result_area, sres->content);  // 初始化结果显示区
    
    // 设置初始活动标签
    if (active_tab >= 0 && active_tab < tab_count) {
        tabs[active_tab].content_area.active = true;
    }
    
    // 初始化布局管理器
    LayoutManager layout;
    init_layout_manager(&layout, getmaxy(main_win), getmaxx(main_win));
    
    // 创建子窗口 - 使用布局管理器
    WINDOW *title_win = derwin(main_win, layout.title_height, layout.max_x, 0, 0);
    WINDOW *top_content_win = derwin(main_win, layout.top_content_height, layout.left_width, layout.title_height, 0);
    WINDOW *tab_win = derwin(main_win, layout.tab_height, layout.left_width, layout.title_height + layout.top_content_height, 0);
    WINDOW *main_content_win = derwin(main_win, layout.main_content_height, layout.left_width,
                                    layout.title_height + layout.top_content_height + layout.tab_height, 0);
    WINDOW *bottom1_win = derwin(main_win, layout.bottom1_height, layout.left_width,
                               layout.title_height + layout.top_content_height + layout.tab_height + layout.main_content_height, 0);
    WINDOW *bottom2_win = derwin(main_win, layout.bottom2_height, layout.left_width,
                               layout.title_height + layout.top_content_height + layout.tab_height + layout.main_content_height + layout.bottom1_height, 0);
    
    // 创建右侧的三个窗口
    WINDOW *right_content_win = derwin(main_win, layout.right_content_height, layout.right_content_width,
                                     layout.title_height, layout.left_width);
    WINDOW *input_box_win = derwin(main_win, layout.input_box_height, layout.right_content_width,
                                 layout.title_height + layout.right_content_height, layout.left_width);
    WINDOW *result_area_win = derwin(main_win, layout.result_area_height, layout.right_content_width,
                                   layout.title_height + layout.right_content_height + layout.input_box_height, layout.left_width);
    
    // 初始化颜色和输入
    keypad(main_content_win, TRUE);
    
    TrieNode *trie_root = sres->trie_root;
    
    // 添加标签栏水平滚动支持
    int tab_scroll_offset = 0;
    int max_tab_width = 0;
    
    // 输入框相关变量
    bool input_active = false;
    wchar_t input_buffer[256] = L"";
    int cursor_index = 0;
    
    // 主事件循环
    int ch;
    int active = active_tab;
    while (1) {
        learning_time = time(NULL)-START_LEARNING_TIME;
        
        // 如果输入框处于活动状态，直接进入输入处理
        if (input_active) {
            // 保存原始鼠标设置
//            mmask_t orig_mask;
//            mousemask(0, &orig_mask);  // 关闭鼠标事件
            // 输入循环（使用wget_wch支持UTF-8）
            wint_t wch;
            bool input_complete = false;
            
            // 初始光标位置
            werase(input_box_win);
            mvwaddwstr(input_box_win, 0, 1, input_buffer);
            wmove(input_box_win, 1, cursor_display_pos(input_buffer, cursor_index) + 1);
            wrefresh(input_box_win);
            
//            while (!input_complete) {
                int ret = wget_wch(input_box_win, &wch);
                
            if (wch == KEY_MOUSE) {
                MEVENT event;
                if (getmouse(&event) == OK) {
                    
                    int input_win_y = getbegy(input_box_win);
                    int input_win_x = getbegx(input_box_win);
                    int input_win_height = getmaxy(input_box_win);
                    int input_win_width = getmaxx(input_box_win);

                    if (event.y < input_win_y || event.y > input_win_y + input_win_height ||
                             event.x < input_win_x || event.x > input_win_x + input_win_width) {
                        // 点击输入框，激活输入模式
                        input_active = false;
                        curs_set(0);  // 显示光标
                        continue;
                    }
                    
                }
            }
            
                switch (wch) {
                    case KEY_ENTER:  // 处理回车键
                    case '\n':
                        input_complete = true;
                        break;
                        
                    case KEY_BACKSPACE:  // 处理退格键
                    case 127:
                        wclear(input_box_win);
                        if (cursor_index > 0) {
                            cursor_index--;
                            wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                     wcslen(input_buffer) - cursor_index);
                            
                            // 重新显示并移动光标
    //                        wclear(input_box);
                            mvwaddwstr(input_box_win, 0, 1, input_buffer);
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_DC:  // 删除键
                        if (cursor_index < wcslen(input_buffer)) {
                            wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                     wcslen(input_buffer) - cursor_index);
                            
                            // 重新显示并移动光标
                            wclear(input_box_win);
                            mvwaddwstr(input_box_win, 0, 1, input_buffer);
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_LEFT:  // 左箭头
                        if (cursor_index > 0) {
                            cursor_index--;
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_RIGHT:  // 右箭头
                        if (cursor_index < wcslen(input_buffer)) {
                            cursor_index++;
                            int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                            wmove(input_box_win, 0, cursor_pos);
                        }
                        break;
                        
                    case KEY_HOME:  // Home键
                        cursor_index = 0;
                        wmove(input_box_win, 0, 0);
                        break;
                        
                    case KEY_END:  // End键
                        cursor_index = (int) wcslen(input_buffer);
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box_win, 0, cursor_pos);
                        break;
                        
                    case 27:  // ESC键退出
                        input_buffer[0] = L'\0';
                        input_complete = true;
                        break;
                    default:
    //            }
    //        }
    //        // 处理普通字符输入（包括UTF-8）
    //        else if (iswprint(wch) && wcslen(input_buffer) < 255) {
                // 获取字符宽度
                int char_width = wcwidth(wch);
                if (char_width > 0) {
                    // 在光标位置插入字符
                    if (cursor_index < wcslen(input_buffer)) {
                        wmemmove(&input_buffer[cursor_index+1], &input_buffer[cursor_index],
                                wcslen(input_buffer) - cursor_index + 1);
                    }
                    input_buffer[cursor_index] = (wchar_t)wch;
                    cursor_index++;
                    
                    // 重新显示字符串
                    wclear(input_box_win);
                    mvwaddwstr(input_box_win, 0, 1, input_buffer);
                    
                    // 计算新光标位置
                    int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                    wmove(input_box_win, 0, cursor_pos);
                }
            }
            
                
                // 重新显示输入内容
                werase(input_box_win);
                mvwaddwstr(input_box_win, 0, 1, input_buffer);
                wmove(input_box_win, 0, cursor_display_pos(input_buffer, cursor_index) + 1);
                wrefresh(input_box_win);
                
                // 实时自动完成
                if (wcslen(input_buffer) > 0) {
                    FuzzyMatch results[MAX_RESULTS];
                    int count = autocomplete(input_buffer, sres, MAX_RESULTS, results);
                    
                    // 更新结果显示区
                    cleanup_content_area(&result_area);
                    init_content_area(&result_area, sres->content);
                    
                    // 刷新结果显示区
                    werase(result_area_win);
                    box(result_area_win, 0, 0);
                    
                    draw_scrollable_text(ures, result_area_win,
                                      1, 1,
                                      getmaxy(result_area_win) - 2,
                                         layout.right_content_width - 2,
                                         result_area.content,
                                      1,
                                         &result_area.scroll_offset,
                                      trie_root,
                                         &result_area);
                    wrefresh(result_area_win);
                }
//            }
            
//            input_active = false;
            curs_set(0);  // 隐藏光标
//            // 恢复原始鼠标设置
//            mousemask(orig_mask, NULL);
//            ch = wgetch(main_content_win);
//            if (ch == KEY_MOUSE) {
//                MEVENT event;
//                if (getmouse(&event) == OK) {
//
//                    int input_win_y = getbegy(input_box_win);
//                    int input_win_x = getbegx(input_box_win);
//                    int input_win_height = getmaxy(input_box_win);
//                    int input_win_width = getmaxx(input_box_win);
//
//                    if (event.y < input_win_y || event.y > input_win_y + input_win_height ||
//                             event.x < input_win_x || event.x > input_win_x + input_win_width) {
//                        // 点击输入框，激活输入模式
//                        input_active = false;
//                        curs_set(1);  // 显示光标
//                    }
//
//                }
//            }
            if(input_complete)input_active=false;
            
            // 刷新所有区域以恢复正常显示
            refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                             right_content_win, input_box_win, result_area_win,
                             &top_area, &tabs[active].content_area,
                             &bottom1_area, &bottom2_area, &right_area, &result_area,
                             layout.top_content_height, layout.main_content_height,
                             layout.bottom1_height, layout.right_content_width,
                             layout.left_width, layout.max_y, layout.title_height, trie_root,
                             input_buffer);
            continue;  // 跳过后续事件处理
        }
        
        // 绘制标题区
        werase(title_win);
        wattron(title_win, COLOR_PAIR(10)); // 边框使用新颜色
        box(title_win, 0, 0);
        wattroff(title_win, COLOR_PAIR(10));

        wattron(title_win, COLOR_PAIR(8) | A_BOLD); // 标题使用新颜色
        int title_len = display_width(title);
        int title_x = (layout.max_x - title_len) / 2;
        if (title_x < 1) title_x = 1;
        mvwprintw(title_win, 1, title_x, "%s", title); // 居中显示
        wattroff(title_win, COLOR_PAIR(8) | A_BOLD);

        wattron(title_win, A_DIM | COLOR_PAIR(9)); // 副标题使用新颜色
        mvwprintw(title_win, 2, 1, "%s", subtitle);
        wattroff(title_win, A_DIM | COLOR_PAIR(9));
        wrefresh(title_win);

        // 计算所有标签的总宽度
        int total_tab_width = 0;
        for (int i = 0; i < tab_count; i++) {
            int tab_width = display_width(tabs[i].label) + 4; // 4 for padding and brackets
            total_tab_width += tab_width;
            if (tab_width > max_tab_width) max_tab_width = tab_width;
        }
        
        // 绘制标签栏 - 支持水平滚动
        werase(tab_win);
        int x = 2 - tab_scroll_offset; // 应用水平滚动偏移
        
        // 如果标签总宽度超过可用空间，显示滚动指示器
        if (total_tab_width > layout.left_width - 4) {
            if (tab_scroll_offset > 0) {
                mvwaddch(tab_win, 0, 0, '<' | A_BOLD | COLOR_PAIR(6));
            }
            if (tab_scroll_offset + layout.left_width - 4 < total_tab_width) {
                mvwaddch(tab_win, 0, layout.left_width - 1, '>' | A_BOLD | COLOR_PAIR(6));
            }
        }
        
        for (int i = 0; i < tab_count; i++) {
            int tab_width = display_width(tabs[i].label) + 4;
            
            // 只绘制在可见区域内的标签
            if (x + tab_width > 0 && x < layout.left_width) {
                if (i == active) {
                    wattron(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE); // 活动标签更突出
                    mvwprintw(tab_win, 0, x, " [%s] ", tabs[i].label);
                    wattroff(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE);
                } else {
                    wattron(tab_win, COLOR_PAIR(1) | A_DIM);
                    mvwprintw(tab_win, 0, x, " %s ", tabs[i].label);
                    wattroff(tab_win, COLOR_PAIR(1) | A_DIM);
                }
            }
            x += tab_width;
        }
        wrefresh(tab_win);
        
        // 刷新所有内容区域
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                         right_content_win, input_box_win, result_area_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area, &result_area,
                         layout.top_content_height, layout.main_content_height,
                         layout.bottom1_height, layout.right_content_width,
                         layout.left_width, layout.max_y, layout.title_height, trie_root,
                         input_buffer);
        
        // 状态栏 - 更新提示信息
        wattron(main_content_win, COLOR_PAIR(6) | A_BOLD);
        char status[100];
        snprintf(status, sizeof(status),
                "J/;: Scroll Tabs | L/K: Scroll Content | Tab %d/%d | N: Next | P: Pass | H: Input | D | S | ESC | %ld ｜%s",
                 active + 1, tab_count, (learning_time + 59) / 60, (finish?"ending...":""));
        mvwprintw(main_content_win, layout.main_content_height - 1, 1, "%s", status);
        wattroff(main_content_win, COLOR_PAIR(6) | A_BOLD);
        wrefresh(main_content_win);
        
        // 获取输入
        ch = wgetch(main_content_win);
        if (ch == 27){
            finish = 1;
            break;
        }
        if(ch == 'n' || ch == 'N'){
            break;
        }
        
        if(ch == 's' || ch == 'S'){
            if(sound)playSound(sound);
        }
        if(ch == 'd' || ch == 'D'){
            display_words_grid_fullscreen(ures, NULL, "", trie_root, 1);
        }
        
        if(ch == 'p' || ch == 'P'){
            // 清理资源
            delwin(title_win);
            delwin(top_content_win);
            delwin(tab_win);
            delwin(main_content_win);
            delwin(bottom1_win);
            delwin(bottom2_win);
            delwin(right_content_win);
            delwin(input_box_win);
            delwin(result_area_win);
            
            click_reset(ures, &top_area);
            click_reset(ures, &bottom1_area);
            click_reset(ures, &bottom2_area);
            click_reset(ures, &right_area);
            click_reset(ures, &result_area);
            
            cleanup_content_area(&top_area);
            cleanup_content_area(&bottom1_area);
            cleanup_content_area(&bottom2_area);
            cleanup_content_area(&right_area);
            cleanup_content_area(&result_area);
            
            if (created_window) {
                delwin(main_win);
            }

            return 1;
        }
        
        // 处理输入框激活
        if (ch == 'h' || ch == 'H') {
            input_active = true;
            curs_set(1);  // 显示光标
            continue;
        }
        
        // 处理鼠标事件
        if (ch == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) == OK) {
                // 获取各窗口位置和尺寸
                int top_win_y = getbegy(top_content_win);
                int top_win_x = getbegx(top_content_win);
                int top_win_height = getmaxy(top_content_win);
                int top_win_width = getmaxx(top_content_win);
                
                int main_win_y = getbegy(main_content_win);
                int main_win_x = getbegx(main_content_win);
                int main_win_height = getmaxy(main_content_win);
                int main_win_width = getmaxx(main_content_win);
                
                int bottom1_win_y = getbegy(bottom1_win);
                int bottom1_win_x = getbegx(bottom1_win);
                int bottom1_win_height = getmaxy(bottom1_win);
                int bottom1_win_width = getmaxx(bottom1_win);
                
                int bottom2_win_y = getbegy(bottom2_win);
                int bottom2_win_x = getbegx(bottom2_win);
                int bottom2_win_height = getmaxy(bottom2_win);
                int bottom2_win_width = getmaxx(bottom2_win);
                
                int right_win_y = getbegy(right_content_win);
                int right_win_x = getbegx(right_content_win);
                int right_win_height = getmaxy(right_content_win);
                int right_win_width = getmaxx(right_content_win);
                
                int input_win_y = getbegy(input_box_win);
                int input_win_x = getbegx(input_box_win);
                int input_win_height = getmaxy(input_box_win);
                int input_win_width = getmaxx(input_box_win);
                
                int result_win_y = getbegy(result_area_win);
                int result_win_x = getbegx(result_area_win);
                int result_win_height = getmaxy(result_area_win);
                int result_win_width = getmaxx(result_area_win);
                
                int tab_win_y = getbegy(tab_win);
                int tab_win_x = getbegx(tab_win);
                int tab_win_height = getmaxy(tab_win);
                int tab_win_width = getmaxx(tab_win);
                
                // 清除所有区域的活动状态
                top_area.active = false;
                bottom1_area.active = false;
                bottom2_area.active = false;
                right_area.active = false;
                result_area.active = false;
                for (int i = 0; i < tab_count; i++) {
                    tabs[i].content_area.active = false;
                }
                
                // 确定鼠标在哪个区域
                // 确定鼠标在哪个区域
                if (event.y >= top_win_y && event.y < top_win_y + top_win_height &&
                    event.x >= top_win_x && event.x < top_win_x + top_win_width) {
                    top_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (top_area.scroll_offset > 0) {
                            top_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        top_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &top_area, &event, top_win_y, top_win_x,
                                                 top_win_height, top_win_width,
                                                 trie_root, top_content_win);
                    }
                }
                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
                    tabs[active].content_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (tabs[active].content_area.scroll_offset > 0) {
                            tabs[active].content_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        tabs[active].content_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &tabs[active].content_area, &event, main_win_y, main_win_x,
                                                 main_win_height, main_win_width,
                                                 trie_root, main_content_win);
                    }
                }
                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
                    bottom1_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (bottom1_area.scroll_offset > 0) {
                            bottom1_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        bottom1_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &bottom1_area, &event, bottom1_win_y, bottom1_win_x,
                                                 bottom1_win_height, bottom1_win_width,
                                                 trie_root, bottom1_win);
                    }
                }
                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
                    bottom2_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (bottom2_area.scroll_offset > 0) {
                            bottom2_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        bottom2_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &bottom2_area, &event, bottom2_win_y, bottom2_win_x,
                                                 bottom2_win_height, bottom2_win_width,
                                                 trie_root, bottom2_win);
                    }
                }
                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
                    right_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (right_area.scroll_offset > 0) {
                            right_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        right_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &right_area, &event, right_win_y, right_win_x,
                                                 right_win_height, right_win_width,
                                                 trie_root, right_content_win);
                    }
                }
                else if (event.y >= input_win_y && event.y < input_win_y + input_win_height &&
                         event.x >= input_win_x && event.x < input_win_x + input_win_width) {
                    // 点击输入框，激活输入模式
                    input_active = true;
                    curs_set(1);  // 显示光标
                }
                else if (event.y >= result_win_y && event.y < result_win_y + result_win_height &&
                         event.x >= result_win_x && event.x < result_win_x + result_win_width) {
                    result_area.active = true;
                    
                    // 处理鼠标滚轮事件（垂直滚动）
                    if (event.bstate & BUTTON4_PRESSED) { // 向上滚轮
                        if (result_area.scroll_offset > 0) {
                            result_area.scroll_offset--;
                        }
                    } else if (event.bstate & BUTTON5_PRESSED) { // 向下滚轮
                        result_area.scroll_offset++;
                    } else {
                        // 处理点击事件
                        handle_content_mouse_event(ures, &result_area, &event, result_win_y, result_win_x,
                                                 result_win_height, result_win_width,
                                                 trie_root, result_area_win);
                    }
                }
                else if (event.y >= tab_win_y && event.y < tab_win_y + tab_win_height &&
                         event.x >= tab_win_x && event.x < tab_win_x + tab_win_width) {
                    // 处理标签栏点击
                    int click_x = event.x - tab_win_x + tab_scroll_offset;
                    int current_x = 2;
                    
                    for (int i = 0; i < tab_count; i++) {
                        int tab_width = display_width(tabs[i].label) + 4;
                        
                        if (click_x >= current_x && click_x < current_x + tab_width) {
                            // 点击了此标签
                            active = i;
                            tabs[active].content_area.scroll_offset = 0;
                            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
                            
                            // 确保新选中的标签在可视区域内
                            if (current_x < tab_scroll_offset) {
                                tab_scroll_offset = current_x - 2;
                            } else if (current_x + tab_width > tab_scroll_offset + tab_win_width) {
                                tab_scroll_offset = current_x + tab_width - tab_win_width + 2;
                            }
                            
                            break;
                        }
                        current_x += tab_width;
                    }
                }
                
                // 如果有单词被点击或滚轮事件，刷新所有区域
                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED | BUTTON4_PRESSED | BUTTON5_PRESSED)) {
                    refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                                    right_content_win, input_box_win, result_area_win,
                                    &top_area, &tabs[active].content_area,
                                    &bottom1_area, &bottom2_area, &right_area, &result_area,
                                    layout.top_content_height, layout.main_content_height,
                                    layout.bottom1_height, layout.right_content_width,
                                    layout.left_width, layout.max_y, layout.title_height, trie_root,
                                    input_buffer);
                }
            }
            continue;
        }
        
        // 处理标签栏水平滚动（使用左右箭头键）
        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
            int total_tab_width = 0;
            for (int i = 0; i < tab_count; i++) {
                total_tab_width += display_width(tabs[i].label) + 4;
            }
            
            if (ch == KEY_LEFT) { // 左箭头
                tab_scroll_offset = MAX(0, tab_scroll_offset - 5);
            } else if (ch == KEY_RIGHT) { // 右箭头
                tab_scroll_offset = MIN(total_tab_width - layout.left_width + 4, tab_scroll_offset + 5);
            }
            continue;
        }
        
        // 处理标签切换（使用j和;键）
        if (ch == 'j') {
            active = (active - 1 + tab_count) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 确保新选中的标签在可视区域内
            int current_x = 2;
            for (int i = 0; i < active; i++) {
                current_x += display_width(tabs[i].label) + 4;
            }
            int tab_width = display_width(tabs[active].label) + 4;
            
            if (current_x < tab_scroll_offset) {
                tab_scroll_offset = current_x - 2;
            } else if (current_x + tab_width > tab_scroll_offset + layout.left_width) {
                tab_scroll_offset = current_x + tab_width - layout.left_width + 2;
            }
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
            result_area.active = false;
            for (int i = 0; i < tab_count; i++) {
                tabs[i].content_area.active = false;
            }
            
            // 设置新标签为活动区域
            tabs[active].content_area.active = true;
            continue;
        }
        if (ch == ';') {
            active = (active + 1) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 确保新选中的标签在可视区域内
            int current_x = 2;
            for (int i = 0; i < active; i++) {
                current_x += display_width(tabs[i].label) + 4;
            }
            int tab_width = display_width(tabs[active].label) + 4;
            
            if (current_x < tab_scroll_offset) {
                tab_scroll_offset = current_x - 2;
            } else if (current_x + tab_width > tab_scroll_offset + layout.left_width) {
                tab_scroll_offset = current_x + tab_width - layout.left_width + 2;
            }
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
            result_area.active = false;
            for (int i = 0; i < tab_count; i++) {
                tabs[i].content_area.active = false;
            }
            
            // 设置新标签为活动区域
            tabs[active].content_area.active = true;
            continue;
        }
        
        // 确定当前活动区域
        ContentArea *active_area = NULL;
        
        if (tabs[active].content_area.active) {
            active_area = &tabs[active].content_area;
        } else if (top_area.active) {
            active_area = &top_area;
        } else if (bottom1_area.active) {
            active_area = &bottom1_area;
        } else if (bottom2_area.active) {
            active_area = &bottom2_area;
        } else if (right_area.active) {
            active_area = &right_area;
        } else if (result_area.active) {
            active_area = &result_area;
        }
        
        // 如果没有活动区域，默认使用主内容区
        if (!active_area) {
            active_area = &tabs[active].content_area;
            active_area->active = true;
        }
        
        // 处理内容滚动（使用上下箭头键）
        if (ch == KEY_UP || ch == 'j') {
            if (active_area->scroll_offset > 0) {
                active_area->scroll_offset--;
            }
        }
        else if (ch == KEY_DOWN || ch == 'k') {
            active_area->scroll_offset++;
        }
        else if (ch == KEY_PPAGE) {
            int page_size = 0;
            if (active_area == &tabs[active].content_area) {
                page_size = layout.main_content_height - 2;
            } else if (active_area == &top_area) {
                page_size = layout.top_content_height - 2;
            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
                page_size = layout.bottom1_height - 2;
            } else if (active_area == &right_area) {
                page_size = layout.right_content_height - 2;
            } else if (active_area == &result_area) {
                page_size = layout.result_area_height - 2;
            }
            
            active_area->scroll_offset -= page_size;
            if (active_area->scroll_offset < 0) active_area->scroll_offset = 0;
        }
        else if (ch == KEY_NPAGE) {
            int page_size = 0;
            if (active_area == &tabs[active].content_area) {
                page_size = layout.main_content_height - 2;
            } else if (active_area == &top_area) {
                page_size = layout.top_content_height - 2;
            } else if (active_area == &bottom1_area || active_area == &bottom2_area) {
                page_size = layout.bottom1_height - 2;
            } else if (active_area == &right_area) {
                page_size = layout.right_content_height - 2;
            } else if (active_area == &result_area) {
                page_size = layout.result_area_height - 2;
            }
            
            active_area->scroll_offset += page_size;
        }
        
        // 重绘所有内容区以显示滚动变化
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win,
                         right_content_win, input_box_win, result_area_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area, &result_area,
                         layout.top_content_height, layout.main_content_height,
                         layout.bottom1_height, layout.right_content_width,
                         layout.left_width, layout.max_y, layout.title_height, trie_root,
                         input_buffer);
    }
    
    // 清理资源
    delwin(title_win);
    delwin(top_content_win);
    delwin(tab_win);
    delwin(main_content_win);
    delwin(bottom1_win);
    delwin(bottom2_win);
    delwin(right_content_win);
    delwin(input_box_win);
    delwin(result_area_win);
    
    click_reset(ures, &top_area);
    click_reset(ures, &bottom1_area);
    click_reset(ures, &bottom2_area);
    click_reset(ures, &right_area);
    click_reset(ures, &result_area);
    
    cleanup_content_area(&top_area);
    cleanup_content_area(&bottom1_area);
    cleanup_content_area(&bottom2_area);
    cleanup_content_area(&right_area);
    cleanup_content_area(&result_area);
    
    if (created_window) {
        delwin(main_win);
    }
    return 0;
}

int N_test(URes *ures, SRes *sres) {
//    init_utf8();
    
    // 准备标签数据
    Tab tabs[3];
    
    // 初始化标签
    for (int i = 0; i < 3; i++) {
        init_content_area(&tabs[i].content_area, ""); // 初始化内容区域
        tabs[i].label = "";
    }
    
    // 标签1
    tabs[0].label = "1";
    tabs[0].content_area.content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
    
    // 标签2
    tabs[1].label = "2";
    tabs[1].content_area.content =
    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
    
    // 标签3
    tabs[2].label = "3";
    tabs[2].content_area.content =
    "I once broke the oath to be silent and never will do so again!";
    
    // 显示模板
    display_template_with_content(ures, NULL, "测试", "Hover to preview words", tabs, 3, 0, sres, "asfhdhdfhjadfhasjdfhjadshjfjhas", "ahsdfhsfdhjfadshjlafshj", "测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试", "ahsdfhsafsd\nfgjfshjsadasfhj\ndfasjdsfj", NULL);
    
    // 清理资源
    for (int i = 0; i < 3; i++) {
        cleanup_content_area(&tabs[i].content_area);
    }

//    endwin();
    return 0;
}

// 计算字符串显示宽度（考虑宽字符）
int display_width_w(const wchar_t *str) {
    int width = 0;
    for (int i = 0; str[i]; i++) {
        int w = wcwidth(str[i]);
        width += (w > 0) ? w : 1;  // 处理零宽度字符
    }
    return width;
}

// 计算字符串中指定位置前的显示宽度
int cursor_display_pos(const wchar_t *str, int cursor_index) {
    int width = 0;
    for (int i = 0; i < cursor_index && str[i]; i++) {
        int w = wcwidth(str[i]);
        width += (w > 0) ? w : 1;
    }
    return width;
}

// 输入框模板函数（封装版本）
// 参数:
//   prompt: 提示文本
//   default_input: 默认输入内容

int input_box_template(const char *Prompt, const char *Default_input, const char *Answer) {
    wchar_t prompt[MAX_WORD_LEN];
    wchar_t default_input[MAX_WORD_LEN];
    mbstowcs(prompt, Prompt, MAX_WORD_LEN);
    mbstowcs(default_input, Default_input, MAX_WORD_LEN);
    
    wchar_t answer[MAX_WORD_LEN];
    mbstowcs(answer, Answer, MAX_WORD_LEN);
    
    int cc=0;
    
//    // 保存原始鼠标设置
//    mmask_t orig_mask;
//    mousemask(0, &orig_mask);  // 关闭鼠标事件
    
    // 计算主窗口尺寸
    int center_y = LINES / 2;
    int center_x = COLS / 2;
    
    // 创建主窗口
    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
    wbkgd(main_win, COLOR_PAIR(CP_DEFAULT));
    
    // 绘制边框 (使用边框颜色对)
    wattron(main_win, COLOR_PAIR(CP_BORDER));
    box(main_win, 0, 0);
    wattroff(main_win, COLOR_PAIR(CP_BORDER));
    
    // 显示提示信息（居中，使用标题颜色对）
    int prompt_x = center_x - display_width_w(prompt) / 2;
    wattron(main_win, COLOR_PAIR(CP_TITLE));
    mvwaddwstr(main_win, center_y - 3, MAX(1, prompt_x), prompt);
    wattroff(main_win, COLOR_PAIR(CP_TITLE));
    
    // 创建输入框（带边框）
    int input_width = MIN(COLS - 10, 60);
    int input_height = 3;
    int input_y = center_y;
    int input_x = center_x - input_width / 2;
    
    WINDOW *input_win = newwin(input_height, input_width, input_y, input_x);
    wbkgd(input_win, COLOR_PAIR(CP_DEFAULT));
    
    // 绘制输入框边框
    wattron(input_win, COLOR_PAIR(CP_BORDER));
    box(input_win, 0, 0);
    wattroff(input_win, COLOR_PAIR(CP_BORDER));
    
    // 创建内部输入窗口
    WINDOW *input_box = derwin(input_win, 1, input_width - 4, 1, 2);
    wbkgd(input_box, COLOR_PAIR(CP_DEFAULT));
    
    // 显示默认输入内容（如有）
    wchar_t input_buffer[256] = {0};
    int cursor_index = 0;
    if (default_input[0]) {
        wcsncpy(input_buffer, default_input, 255);
        cursor_index = (int) wcslen(input_buffer);
        mvwaddwstr(input_box, 0, 0, input_buffer);
    }
    
    // 刷新窗口
    wrefresh(main_win);
    wrefresh(input_win);
    
    // 设置输入模式
    keypad(input_box, TRUE);
    curs_set(1);  // 显示光标
    echo();       // 显示输入字符
    
    // 输入循环（使用wget_wch支持UTF-8）
    wint_t wch;
    bool input_complete = false;
    
    // 初始光标位置
    wmove(input_box, 0, cursor_display_pos(input_buffer, cursor_index));
    wrefresh(input_box);
    
    while (!input_complete) {
        if(wcscmp(answer, input_buffer)==0){
            cc = 1;
            break;
        }else if(wcscmp(L"skdl", input_buffer)==0){
            cc = 0;
            break;
        }
        int ret = wget_wch(input_box, &wch);
        if (wch == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) == OK) {
            }
        }else{
            // 处理特殊键值
            //        if (ret == KEY_CODE_YES) {
            switch (wch) {
                case KEY_ENTER:  // 处理回车键
                case '\n':
                    input_complete = true;
                    break;
                    
                case KEY_BACKSPACE:  // 处理退格键
                case 127:
                    wclear(input_box);
                    if (cursor_index > 0) {
                        cursor_index--;
                        wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                 wcslen(input_buffer) - cursor_index);
                        
                        // 重新显示并移动光标
                        //                        wclear(input_box);
                        mvwaddwstr(input_box, 0, 0, input_buffer);
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box, 0, cursor_pos);
                    }
                    break;
                    
                case KEY_DC:  // 删除键
                    if (cursor_index < wcslen(input_buffer)) {
                        wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
                                 wcslen(input_buffer) - cursor_index);
                        
                        // 重新显示并移动光标
                        wclear(input_box);
                        mvwaddwstr(input_box, 0, 0, input_buffer);
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box, 0, cursor_pos);
                    }
                    break;
                    
                case KEY_LEFT:  // 左箭头
                    if (cursor_index > 0) {
                        cursor_index--;
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box, 0, cursor_pos);
                    }
                    break;
                    
                case KEY_RIGHT:  // 右箭头
                    if (cursor_index < wcslen(input_buffer)) {
                        cursor_index++;
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box, 0, cursor_pos);
                    }
                    break;
                    
                case KEY_HOME:  // Home键
                    cursor_index = 0;
                    wmove(input_box, 0, 0);
                    break;
                    
                case KEY_END:  // End键
                    cursor_index = (int) wcslen(input_buffer);
                    int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                    wmove(input_box, 0, cursor_pos);
                    break;
                    
                case 27:  // ESC键退出
                    input_buffer[0] = L'\0';
                    input_complete = true;
                    break;
                default:
                    //            }
                    //        }
                    //        // 处理普通字符输入（包括UTF-8）
                    //        else if (iswprint(wch) && wcslen(input_buffer) < 255) {
                    // 获取字符宽度
                    int char_width = wcwidth(wch);
                    if (char_width > 0) {
                        // 在光标位置插入字符
                        if (cursor_index < wcslen(input_buffer)) {
                            wmemmove(&input_buffer[cursor_index+1], &input_buffer[cursor_index],
                                     wcslen(input_buffer) - cursor_index + 1);
                        }
                        input_buffer[cursor_index] = (wchar_t)wch;
                        cursor_index++;
                        
                        // 重新显示字符串
                        wclear(input_box);
                        mvwaddwstr(input_box, 0, 0, input_buffer);
                        
                        // 计算新光标位置
                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
                        wmove(input_box, 0, cursor_pos);
                    }
            }
            
        }
        wrefresh(input_box);
        
    }
    wclear(input_box);
    wrefresh(main_win);
    wrefresh(input_win);
    // 隐藏光标并关闭回显
    curs_set(0);
    noecho();
    
//    // 处理用户输入的分支逻辑
//    WINDOW *result_win = derwin(main_win, 3, input_width, center_y + 4, input_x);
//    wbkgd(result_win, COLOR_PAIR(CP_DEFAULT));
//    
//    // 绘制结果框边框
//    wattron(result_win, COLOR_PAIR(CP_BORDER));
//    box(result_win, 0, 0);
//    wattroff(result_win, COLOR_PAIR(CP_BORDER));
//    
//    // 根据结果类型使用不同颜色
//    if (wcslen(input_buffer) == 0) {
//        wattron(result_win, COLOR_PAIR(CP_ERROR));
//        mvwaddwstr(result_win, 1, 2, L"❌ 输入为空，操作已取消");
//        wattroff(result_win, COLOR_PAIR(CP_ERROR));
//    }
//    else if (wcscmp(input_buffer, L"quit") == 0 || wcscmp(input_buffer, L"exit") == 0) {
//        wattron(result_win, COLOR_PAIR(CP_ERROR));
//        mvwaddwstr(result_win, 1, 2, L"⏹️ 程序将退出...");
//        wattroff(result_win, COLOR_PAIR(CP_ERROR));
//    }
//    else if (wcscmp(input_buffer, L"help") == 0) {
//        wattron(result_win, COLOR_PAIR(CP_NORMAL_WORD));
//        mvwaddwstr(result_win, 1, 2, L"ℹ️ 帮助信息：输入 'quit' 退出，'clear' 清屏");
//        wattroff(result_win, COLOR_PAIR(CP_NORMAL_WORD));
//    }
//    else if (wcscmp(input_buffer, L"clear") == 0) {
//        werase(main_win);
//        wattron(main_win, COLOR_PAIR(CP_BORDER));
//        box(main_win, 0, 0);
//        wattroff(main_win, COLOR_PAIR(CP_BORDER));
//        wattron(main_win, COLOR_PAIR(CP_TITLE));
//        mvwaddwstr(main_win, center_y - 3, MAX(1, prompt_x), prompt);
//        wattroff(main_win, COLOR_PAIR(CP_TITLE));
//    }
//    else {
//        wattron(result_win, COLOR_PAIR(CP_SUBTITLE));
//        wchar_t result_msg[256];
//        swprintf(result_msg, 255, L"✅ 已接受输入: %ls", input_buffer);
//        mvwaddwstr(result_win, 1, 2, result_msg);
//        wattroff(result_win, COLOR_PAIR(CP_SUBTITLE));
//    }
//    
//    // 刷新结果窗口
//    wrefresh(result_win);
//    
//    // 添加提示信息（使用副标题颜色）
//    wattron(main_win, COLOR_PAIR(CP_SUBTITLE));
//    mvwaddwstr(main_win, LINES - 2, 2, L"按任意键继续...");
//    wattroff(main_win, COLOR_PAIR(CP_SUBTITLE));
//    wrefresh(main_win);
//    
//    // 等待用户按键
//    wgetch(main_win);
//    
//    // 复制输入结果
//    wchar_t *result = malloc((wcslen(input_buffer) + 1) * sizeof(wchar_t));
//    wcscpy(result, input_buffer);
    
    // 清理窗口
    delwin(input_box);
    delwin(input_win);
//    delwin(result_win);
    delwin(main_win);
    
//    // 恢复原始鼠标设置
//    mousemask(orig_mask, NULL);
    
//    return result;
    return cc;
}

// 智能文本布局结构
typedef struct {
    char **lines;
    int *line_widths;
    int line_count;
} TextLayout;

// 新的按钮绘制函数 - 无边框无背景，悬停时字体变亮
void draw_button(Button *btn) {
    if (btn->is_hovered || btn->is_focused) {
        attron(COLOR_PAIR(7) | A_BOLD); // 悬停/焦点时使用高亮颜色
    } else {
        attron(COLOR_PAIR(3)); // 普通状态使用默认按钮颜色
    }

    // 居中显示按钮文本
    int text_x = btn->x + (btn->width - (int) strlen(btn->text)) / 2;
    int text_y = btn->y + btn->height / 2;

    mvaddstr(text_y, text_x, btn->text);

    if (btn->is_hovered || btn->is_focused) {
        attroff(COLOR_PAIR(7) | A_BOLD);
    } else {
        attroff(COLOR_PAIR(3));
    }
}

// 改进的文本显示函数 - 每行都居中
void display_centered_text(const char *text, int start_y, int max_width) {
    char *copy = strdup(text);
    char *line = strtok(copy, "\n"); // 支持手动换行符

    int y = start_y;

    while (line != NULL) {
        // 去除行首尾空白
        char *start = line;
        char *end = line + strlen(line) - 1;
        while (isspace(*start)) start++;
        while (end > start && isspace(*end)) end--;
        *(end + 1) = '\0';

        int line_len = (int) strlen(start);

        // 如果行长度超过最大宽度，需要自动换行
        if (line_len > max_width) {
            char buffer[max_width + 1];
            int pos = 0;

            while (line_len > 0) {
                int chunk_size = line_len > max_width ? max_width : line_len;
                strncpy(buffer, start + pos, chunk_size);
                buffer[chunk_size] = '\0';

                // 尝试在最后一个空格处断开
                if (chunk_size == max_width && !isspace(start[pos + chunk_size])) {
                    char *last_space = strrchr(buffer, ' ');
                    if (last_space) {
                        *last_space = '\0';
                        chunk_size =(int) (last_space - buffer);
                    }
                }

                // 居中显示这一行
                int text_x = (COLS - chunk_size) / 2;
                mvaddstr(y, text_x, buffer);

                y++;
                pos += chunk_size;
                line_len -= chunk_size;

                // 跳过空格
                while (isspace(start[pos])) pos++;
            }
        } else {
            // 居中显示整行
            int text_x = (COLS - line_len) / 2;
            mvaddstr(y, text_x, start);
            y++;
        }

        line = strtok(NULL, "\n");
    }

    free(copy);
}

// 创建菱形文本布局
TextLayout create_diamond_text_layout(const char *text, int max_width, int min_width) {
    // 复制文本以便处理
    char *text_copy = strdup(text);
    char *text_ptr = text_copy;

    // 估计最大行数
    int text_length = (int) strlen(text);
    int estimated_lines = text_length / (min_width / 2) + 5;
    if (estimated_lines < 3) estimated_lines = 3;

    // 分配内存
    char **lines = malloc(estimated_lines * sizeof(char *));
    int *line_widths = malloc(estimated_lines * sizeof(int));
    int actual_lines = 0;

    // 第一遍：分割文本为单词
    char *words[text_length / 2 + 1];  // 最多每两个字符一个单词
    int word_count = 0;

    char *word = strtok(text_copy, " \n\t");
    while (word != NULL && word_count < text_length / 2 + 1) {
        words[word_count++] = word;
        word = strtok(NULL, " \n\t");
    }

    // 第二遍：创建菱形布局
    if (word_count > 0) {
        // 计算每行目标宽度（菱形分布）
        int current_word = 0;
        int line_index = 0;
        int max_line_width = 0;

        while (current_word < word_count) {
            // 计算当前行的目标宽度（使用正弦曲线）
            float position = (float)line_index / (estimated_lines - 1);
            int target_width;

            if (estimated_lines <= 1) {
                target_width = (min_width + max_width) / 2;
            } else {
                // 使用正弦函数创建平滑宽度变化
                float width_factor = sin(M_PI * position);
                target_width = min_width + (int)((max_width - min_width) * width_factor);
            }

            // 确保目标宽度在合理范围内
            if (target_width < min_width) target_width = min_width;
            if (target_width > max_width) target_width = max_width;

            // 构建当前行
            int current_width = 0;
            char line_buffer[target_width + 1];
            line_buffer[0] = '\0';
            int words_in_line = 0;

            // 添加单词直到达到目标宽度
            while (current_word < word_count) {
                char *next_word = words[current_word];
                int word_len = (int) strlen(next_word);
                int space_needed = (words_in_line > 0) ? word_len + 1 : word_len;

                // 检查是否还能添加这个单词
                if (current_width + space_needed <= target_width) {
                    if (words_in_line > 0) {
                        strcat(line_buffer, " ");
                        current_width++;
                    }
                    strcat(line_buffer, next_word);
                    current_width += word_len;
                    words_in_line++;
                    current_word++;
                } else {
                    // 无法添加更多单词
                    break;
                }
            }

            // 保存这一行
            if (current_width > 0) {
                lines[actual_lines] = strdup(line_buffer);
                line_widths[actual_lines] = current_width;

                // 更新最大行宽
                if (current_width > max_line_width) {
                    max_line_width = current_width;
                }

                actual_lines++;
                line_index++;

                // 检查是否超出估计行数
                if (actual_lines >= estimated_lines) {
                    break;
                }
            }
        }
    }

    free(text_copy);

    // 返回布局结构
    TextLayout layout = {
        .lines = lines,
        .line_widths = line_widths,
        .line_count = actual_lines
    };
    return layout;
}

// 释放文本布局内存
void free_text_layout(TextLayout layout) {
    for (int i = 0; i < layout.line_count; i++) {
        free(layout.lines[i]);
    }
    free(layout.lines);
    free(layout.line_widths);
}

// 显示菱形文本布局并返回实际高度
int display_diamond_text(const char *text, int start_y, int max_width, int min_width) {
    // 创建文本布局
    TextLayout layout = create_diamond_text_layout(text, max_width, min_width);

    // 计算垂直位置
    int screen_height = LINES;
    int screen_width = COLS;

    // 计算起始行（垂直居中）
    int start_row = start_y + (screen_height - start_y - layout.line_count) / 3;  // 1/3位置

    // 显示每一行（水平居中）
    for (int i = 0; i < layout.line_count; i++) {
        int line_len = (int) strlen(layout.lines[i]);
        int col_pos = (screen_width - line_len) / 2;
        mvaddstr(start_row + i, col_pos, layout.lines[i]);
    }

    // 释放内存
    free_text_layout(layout);

    // 返回文本区域结束行
    return start_row + layout.line_count;
}

// 计算按钮起始位置
int calculate_button_position(int text_end_row, int button_height, int button_spacing, int button_count) {
    int screen_height = LINES;
    int total_button_height = button_count * button_height + (button_count - 1) * button_spacing;

    // 方案1：文本下方有足够空间
    if (text_end_row + 3 + total_button_height < screen_height - 2) {
        return text_end_row + 3;  // 文本下方留3行空白
    }

    // 方案2：空间紧张但可容纳
    if (text_end_row + 1 + total_button_height < screen_height - 2) {
        return text_end_row + 1;  // 文本下方留1行空白
    }

    // 方案3：空间不足，在屏幕底部显示
    return screen_height - 2 - total_button_height;
}

// 在template_ui函数中使用改进的布局
int template_ui(const char *title, const char *content, const char *button_texts[4], ButtonCallback callbacks[4]) {
    const int min_width = MIN_TERM_WIDTH;
    const int min_height = MIN_TERM_HEIGHT;

    // 检查终端尺寸
    if (COLS < min_width || LINES < min_height) {
        endwin();
        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
                min_width, min_height);
        exit(1);
    }

    // 清屏
    clear();

    // 绘制标题栏
    attron(COLOR_PAIR(8) | A_BOLD);
    mvhline(0, 0, ' ', COLS); // 标题背景

    // 居中显示主标题
    int title_x = (COLS - (int) strlen(title)) / 2;
    mvaddstr(0, title_x, title);
    attroff(COLOR_PAIR(8) | A_BOLD);

    // 计算内容区域参数
    int content_top = 2;  // 从第2行开始
    int max_content_width = COLS * 0.75;  // 最大宽度为75%
    int min_content_width = COLS * 0.35;  // 最小宽度为35%

    // 显示内容文本（使用菱形布局）并获取结束行
    attron(COLOR_PAIR(1)); // 使用默认文本颜色
    int text_end_row = display_diamond_text(content, content_top, max_content_width, min_content_width);
    attroff(COLOR_PAIR(1));

    // 按钮参数
    const int button_count = 4;
    int button_height = 2;
    int button_spacing = 1;
    int button_width = 20; // 固定按钮宽度

    // 计算按钮起始位置
    int button_area_top = calculate_button_position(text_end_row, button_height, button_spacing, button_count);

    // 创建垂直排列的按钮
    Button buttons[button_count];
    int current_y = button_area_top;

    for (int i = 0; i < button_count; i++) {
        buttons[i] = (Button){
            .text = button_texts[i],
            .callback = callbacks[i],
            .x = (COLS - button_width) / 2, // 水平居中
            .y = current_y,
            .width = button_width,
            .height = button_height,
            .is_focused = false,
            .is_hovered = false
        };
        current_y += button_height + button_spacing;
    }

    // 初始渲染按钮
    for (int i = 0; i < button_count; i++) {
        draw_button(&buttons[i]);
    }

    refresh();

    // 主事件循环
    MEVENT event;
    int ch;
    int result = -1;
    bool running = true;
    // 添加变量跟踪是否有焦点按钮
    int focused_button = -1;

    while (running && (ch = getch()) != KEY_F(1)) { // F1退出
        int prev_focused = -1;
        int prev_hovered = -1;

        // 保存之前的状态
        for (int i = 0; i < button_count; i++) {
            if (buttons[i].is_focused) prev_focused = i;
            if (buttons[i].is_hovered) prev_hovered = i;
            buttons[i].is_hovered = false; // 重置悬停状态
        }

        switch (ch) {
            case KEY_MOUSE:
                if (getmouse(&event) == OK) {
                    // 检查鼠标是否在按钮上
                    for (int i = 0; i < button_count; i++) {
                        if (event.x >= buttons[i].x && event.x < buttons[i].x + buttons[i].width &&
                            event.y >= buttons[i].y && event.y < buttons[i].y + buttons[i].height) {
                            buttons[i].is_hovered = true;

                            // 处理点击事件
                            if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
                                if (buttons[i].callback) buttons[i].callback();
                                result = i;
                                running = false;
                            }
                        }
                    }
                }
                break;

            case KEY_UP:
                if (focused_button < 0) {
                    buttons[0].is_focused = true;
                    focused_button = 0;
                    prev_focused = 0;
                }else{
                    //                if (prev_focused > 0) {
                    buttons[prev_focused].is_focused = false;
//                    prev_focused = ;
                    buttons[(prev_focused-1<0)?(button_count-1):(prev_focused-1)].is_focused = true;
                    //                }
                }
                break;

            case KEY_DOWN:
                if (focused_button < 0) {
                    buttons[0].is_focused = true;
                    focused_button = 0;
                    prev_focused = 0;
                }else{
                    //                if (prev_focused < button_count - 1) {
                    buttons[prev_focused].is_focused = false;
//                    prev_focused = ;
                    buttons[(prev_focused+1>=button_count)?0:(prev_focused+1)].is_focused = true;
                    //                }
                }
                break;

            case '\n': // Enter键
            case KEY_ENTER:
                if (focused_button < 0) {
                    buttons[0].is_focused = true;
                    focused_button = 0;
                }
                if (prev_focused >= 0) {
                    if(buttons[prev_focused].callback)
                    buttons[prev_focused].callback();
                    result = prev_focused;
                    running = false;
                }
                break;

            case '\t': // Tab键
                if (focused_button < 0) {
                    buttons[0].is_focused = true;
                    focused_button = 0;
                    prev_focused = 0;
                }
                if (prev_focused >= 0) {
                    buttons[prev_focused].is_focused = false;
                    buttons[(prev_focused + 1) % button_count].is_focused = true;
                }
                break;

            case 27: // ESC键
                result = -1;
                running = false;
                break;
        }

        // 检查是否需要重绘按钮
        bool need_redraw = false;
        for (int i = 0; i < button_count; i++) {
            if (buttons[i].is_focused != (i == prev_focused) ||
                buttons[i].is_hovered != (i == prev_hovered)) {
                need_redraw = true;
                break;
            }
        }

        // 重新绘制按钮
        if (need_redraw) {
            for (int i = 0; i < button_count; i++) {
                draw_button(&buttons[i]);
            }
            refresh();
        }
    }

    return result;
}

int N2_test(void) {
    init_utf8();
    init_adaptive_colors();

    const char *title = "简洁居中布局";

    // 多行内容文本（包含短行和长行）
    const char *content =
    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";

    const char *buttons[] = {
        "anbdbds", "ansdnkd", "shdjj", "jsjsjs"
    };

    ButtonCallback callbacks[] = {
        NULL, NULL, NULL, NULL
    };

    int result = template_ui(title, content, buttons, callbacks);

    endwin();
    return 0;
}
// 使用示例
int N1_test(void) {
    init_utf8();
    init_adaptive_colors();
    start_color();
    
    // 使用模板函数
//    wchar_t *input1 = input_box_template("📝 请输入您的姓名:", "张三", "");
//    wprintf(L"您输入的姓名: %ls\n", input1);
//    free(input1);
    
//    wchar_t *input2 = input_box_template("📝 请输入您的邮箱:", "example@domain.com", "");
//    wprintf(L"您输入的邮箱: %ls\n", input2);
//    free(input2);
    
    endwin();
    return 0;
}

void ncurses_ini(void){
    init_utf8();
    init_adaptive_colors();
    start_color();
}

void ncurses_close(void){
    endwin();
}

#endif
