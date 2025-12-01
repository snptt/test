//
//  N_backup.h
//  test
//
//  Created by BoBo W on 2025/8/19.
//

//
//  N.h
//  test
//
//  Created by BoBo W on 2025/8/14.
//

#ifndef N_H
#define N_H

//#include <ncurses.h>
//#include <stdlib.h>
//#include <time.h>
//#include <unistd.h>
//#include <math.h>
//#include <locale.h>
//#include <string.h>
//#include <form.h>
//#include <menu.h>
//#include <signal.h>
//#include <sys/time.h>
//
//// 定义颜色对
//#define TITLE_COLOR 1
//#define MENU_COLOR 2
//#define HIGHLIGHT_COLOR 3
//#define STATUS_COLOR 4
//#define ERROR_COLOR 5
//#define PROGRESS_COLOR 6
//#define BUTTON_COLOR 7
//#define CLOCK_COLOR 8
//#define MOUSE_COLOR 9
//#define SCROLL_BG_COLOR 20
//#define SCROLL_THUMB_COLOR 21
//#define WINDOW_BG_COLOR 22
//#define WINDOW_BORDER_COLOR 23
//#define FORM_COLOR 24
//#define FORM_HIGHLIGHT_COLOR 25
//
//// 弹跳球结构体
//typedef struct {
//    float x, y;     // 当前位置
//    float dx, dy;   // 移动方向
//    int color;      // 颜色对
//    int size;       // 球的大小
//    char symbol;    // 球的符号
//} Ball;
//
//// 按钮结构体
//typedef struct {
//    int y, x;
//    int width;
//    char text[30];
//    int id;
//    int visible;
//} Button;
//
//// 滚动文本结构体
//typedef struct {
//    char **lines;
//    int line_count;
//    int top_line;
//    int max_lines;
//} ScrollText;
//
//// 多窗口结构体
//typedef struct {
//    int id;
//    int visible;
//    int y, x, height, width;
//    char title[50];
//    int content_lines;
//    char **content;
//    int scroll_pos;
//} DemoWindow;
//
//// 表单字段结构体
//typedef struct {
//    char label[30];
//    char value[50];
//    int max_len;
//    int type; // 0:文本, 1:密码
//} FormField;
//
//// 全局变量
//Button buttons[50];
//int button_count = 0;
//int demo_running = 0;
//int max_y, max_x;
//int need_resize = 0;
//int last_mouse_x = 0, last_mouse_y = 0;
//
//// 信号处理函数
//void handle_resize(int sig) {
//    if (sig == SIGWINCH) {
//        need_resize = 1;
//    }
//}
//
//// 初始化颜色
//void init_colors() {
//    start_color();
//    use_default_colors();
//
//    // 基本颜色对
//    init_pair(TITLE_COLOR, COLOR_YELLOW, -1);
//    init_pair(MENU_COLOR, COLOR_CYAN, -1);
//    init_pair(HIGHLIGHT_COLOR, COLOR_BLACK, COLOR_CYAN);
//    init_pair(STATUS_COLOR, COLOR_WHITE, COLOR_BLUE);
//    init_pair(ERROR_COLOR, COLOR_WHITE, COLOR_RED);
//    init_pair(PROGRESS_COLOR, COLOR_BLACK, COLOR_GREEN);
//    init_pair(BUTTON_COLOR, COLOR_BLACK, COLOR_YELLOW);
//    init_pair(CLOCK_COLOR, COLOR_GREEN, -1);
//    init_pair(MOUSE_COLOR, COLOR_RED, -1);
//    init_pair(SCROLL_BG_COLOR, COLOR_WHITE, COLOR_BLUE);
//    init_pair(SCROLL_THUMB_COLOR, COLOR_BLUE, COLOR_WHITE);
//    init_pair(WINDOW_BG_COLOR, COLOR_WHITE, COLOR_BLUE);
//    init_pair(WINDOW_BORDER_COLOR, COLOR_YELLOW, -1);
//    init_pair(FORM_COLOR, COLOR_WHITE, COLOR_BLUE);
//    init_pair(FORM_HIGHLIGHT_COLOR, COLOR_BLACK, COLOR_CYAN);
//
//    // 额外的颜色组合
//    for (int i = 10; i <= 16; i++) {
//        init_pair(i, i - 9, -1);
//    }
//}
//
//// 添加按钮
//void add_button(int y, int x, int width, const char* text, int id, int visible) {
//    if (button_count < 50) {
//        buttons[button_count].y = y;
//        buttons[button_count].x = x;
//        buttons[button_count].width = width;
//        strncpy(buttons[button_count].text, text, 29);
//        buttons[button_count].id = id;
//        buttons[button_count].visible = visible;
//        button_count++;
//    }
//}
//
//// 清除所有按钮
//void clear_buttons() {
//    button_count = 0;
//}
//
//// 检查鼠标是否在按钮上
//int check_button_click(MEVENT *event) {
//    for (int i = 0; i < button_count; i++) {
//        if (buttons[i].visible &&
//            event->y == buttons[i].y &&
//            event->x >= buttons[i].x &&
//            event->x <= buttons[i].x + buttons[i].width) {
//            return buttons[i].id;
//        }
//    }
//    return -1;
//}
//
//// 绘制带阴影的窗口
//void draw_window(int y, int x, int height, int width, const char* title) {
//    // 绘制阴影
//    attron(COLOR_PAIR(16) | A_BOLD);
//    for (int i = y + 1; i < y + height + 1; i++) {
//        mvaddch(i, x + width, ACS_BLOCK);
//    }
//    for (int j = x + 1; j < x + width + 1; j++) {
//        mvaddch(y + height, j, ACS_BLOCK);
//    }
//    attroff(COLOR_PAIR(16) | A_BOLD);
//
//    // 绘制窗口边框
//    attron(COLOR_PAIR(WINDOW_BORDER_COLOR) | A_BOLD);
//    for (int i = x; i < x + width; i++) {
//        mvaddch(y, i, ACS_HLINE);
//        mvaddch(y + height - 1, i, ACS_HLINE);
//    }
//    for (int i = y; i < y + height; i++) {
//        mvaddch(i, x, ACS_VLINE);
//        mvaddch(i, x + width - 1, ACS_VLINE);
//    }
//
//    // 绘制角落
//    mvaddch(y, x, ACS_ULCORNER);
//    mvaddch(y, x + width - 1, ACS_URCORNER);
//    mvaddch(y + height - 1, x, ACS_LLCORNER);
//    mvaddch(y + height - 1, x + width - 1, ACS_LRCORNER);
//
//    // 绘制标题
//    if (title) {
//        int title_len = strlen(title);
//        int title_x = x + (width - title_len) / 2;
//        attron(COLOR_PAIR(TITLE_COLOR) | A_BOLD);
//        mvprintw(y, title_x, "%s", title);
//        attroff(COLOR_PAIR(TITLE_COLOR) | A_BOLD);
//    }
//}
//
//// 绘制按钮
//void draw_button(int y, int x, int width, const char* text, int selected, int id, int visible) {
//    if (!visible) return;
//
//    if (selected) {
//        attron(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//    } else {
//        attron(COLOR_PAIR(BUTTON_COLOR) | A_BOLD);
//    }
//
//    mvaddch(y, x, '[');
//    mvaddch(y, x + width - 1, ']');
//
//    // 居中文本
//    int text_len = strlen(text);
//    int text_x = x + (width - text_len) / 2;
//    mvprintw(y, text_x, "%s", text);
//
//    if (selected) {
//        attroff(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//    } else {
//        attroff(COLOR_PAIR(BUTTON_COLOR) | A_BOLD);
//    }
//
//    // 添加到按钮列表
//    add_button(y, x, width, text, id, visible);
//}
//
//// 绘制进度条
//void draw_progress_bar(int y, int x, int width, int progress, const char* label) {
//    // 确保进度在0-100范围内
//    if (progress < 0) progress = 0;
//    if (progress > 100) progress = 100;
//
//    // 绘制边框
//    attron(COLOR_PAIR(15) | A_BOLD);
//    mvaddch(y, x, ACS_VLINE);
//    mvaddch(y, x + width + 1, ACS_VLINE);
//    attroff(COLOR_PAIR(15) | A_BOLD);
//
//    // 绘制进度
//    int bars = (progress * width) / 100;
//    attron(COLOR_PAIR(PROGRESS_COLOR) | A_BOLD);
//    for (int i = 0; i < bars; i++) {
//        mvaddch(y, x + 1 + i, ACS_BLOCK);
//    }
//    attroff(COLOR_PAIR(PROGRESS_COLOR) | A_BOLD);
//
//    // 绘制剩余部分
//    attron(COLOR_PAIR(16) | A_BOLD);
//    for (int i = bars; i < width; i++) {
//        mvaddch(y, x + 1 + i, ACS_BLOCK);
//    }
//    attroff(COLOR_PAIR(16) | A_BOLD);
//
//    // 绘制标签
//    if (label) {
//        attron(COLOR_PAIR(11));
//        mvprintw(y, x + width + 3, "%s: %d%%", label, progress);
//        attroff(COLOR_PAIR(11));
//    }
//}
//
//// 绘制标题
//void draw_title() {
//    char *title[] = {
//        " _   _   _____   _   _   _____  _______   _____  ",
//        "| \\ | | /  __ \\ | \\ | | /  ___||  _  \\ \\ / / ___| ",
//        "|  \\| | | /  \\/ |  \\| | \\ `--. | | | |\\ V /\\ `--. ",
//        "| . ` | | |     | . ` |  `--. \\| | | | \\ /  `--. \\",
//        "| |\\  | | \\__/\\ | |\\  | /\\__/ /| |/ /  | |  /\\__/ /",
//        "\\_| \\_/  \\____/ \\_| \\_/ \\____/ |___/   \\_/  \\____/ ",
//        "NCURSES 6.4 ADVANCED DEMONSTRATION"
//    };
//
//    int start_y = 2;
//    int title_width = 60;
//    int start_x = (max_x - title_width) / 2;
//
//    attron(COLOR_PAIR(TITLE_COLOR) | A_BOLD);
//    for (int i = 0; i < 7; i++) {
//        mvprintw(start_y + i, start_x, "%s", title[i]);
//    }
//    attroff(COLOR_PAIR(TITLE_COLOR) | A_BOLD);
//}
//
//// 绘制主菜单
//void draw_menu(int selected) {
//    char *items[] = {
//        "1. Text Attributes & Colors",
//        "2. Bouncing Balls Physics",
//        "3. Digital Clock",
//        "4. Progress Bar Animation",
//        "5. Mouse Interaction Demo",
//        "6. Form Input Demo",
//        "7. Multi-Window Demo",
//        "8. Scroll Bar Demo",
//        "9. Exit Program"
//    };
//
//    clear_buttons();
//
//    int num_items = sizeof(items) / sizeof(items[0]);
//    int win_height = num_items + 6;
//    int win_width = 50;
//    int win_y = (max_y - win_height) / 2;
//    int win_x = (max_x - win_width) / 2;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "MAIN MENU");
//
//    int start_y = win_y + 3;
//    int start_x = win_x + 5;
//
//    // 绘制菜单项
//    for (int i = 0; i < num_items; i++) {
//        if (i == selected) {
//            attron(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//        } else {
//            attron(COLOR_PAIR(MENU_COLOR));
//        }
//
//        mvprintw(start_y + i, start_x, "%s", items[i]);
//
//        // 添加菜单项作为可点击区域
//        add_button(start_y + i, start_x, strlen(items[i]), items[i], i + 1, 1);
//
//        if (i == selected) {
//            attroff(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//        } else {
//            attroff(COLOR_PAIR(MENU_COLOR));
//        }
//    }
//
//    // 绘制底部按钮
//    draw_button(win_y + win_height - 2, win_x + 10, 10, "Select", selected == num_items - 1, 100, 1);
//    draw_button(win_y + win_height - 2, win_x + win_width - 20, 10, "Exit", selected == num_items - 1, 200, 1);
//}
//
//// 演示1: 文本属性和颜色
//void demo_text_attributes() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = max_y - 8;
//    int win_width = max_x - 10;
//    int win_y = 4;
//    int win_x = 5;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "TEXT ATTRIBUTES AND COLORS");
//
//    int y = win_y + 2;
//    int x = win_x + 5;
//
//    // 文本属性
//    attron(COLOR_PAIR(10));
//    mvprintw(y, x, "Text Attributes:");
//    attroff(COLOR_PAIR(10));
//    y += 2;
//
//    // 正常文本
//    mvprintw(y, x, "Normal text");
//    y++;
//
//    // 粗体
//    attron(A_BOLD);
//    mvprintw(y, x, "Bold text");
//    attroff(A_BOLD);
//    y++;
//
//    // 下划线
//    attron(A_UNDERLINE);
//    mvprintw(y, x, "Underlined text");
//    attroff(A_UNDERLINE);
//    y++;
//
//    // 闪烁
//    attron(A_BLINK);
//    mvprintw(y, x, "Blinking text");
//    attroff(A_BLINK);
//    y++;
//
//    // 反色
//    attron(A_REVERSE);
//    mvprintw(y, x, "Reverse video text");
//    attroff(A_REVERSE);
//    y += 2;
//
//    // 颜色演示
//    attron(COLOR_PAIR(10));
//    mvprintw(y, x, "Available Colors:");
//    attroff(COLOR_PAIR(10));
//    y++;
//
//    // 显示所有颜色
//    for (int i = 0; i < 8; i++) {
//        attron(COLOR_PAIR(i + 10));
//        mvprintw(y, x, "Color %d: This is sample text in color pair %d", i + 1, i + 1);
//        attroff(COLOR_PAIR(i + 10));
//        y++;
//    }
//
//    y++;
//
//    // 组合效果
//    attron(COLOR_PAIR(10));
//    mvprintw(y, x, "Combined Effects:");
//    attroff(COLOR_PAIR(10));
//    y++;
//
//    attron(COLOR_PAIR(14) | A_BOLD | A_UNDERLINE);
//    mvprintw(y, x, "Bold, Underlined and Colored text");
//    attroff(COLOR_PAIR(14) | A_BOLD | A_UNDERLINE);
//    y += 2;
//
//    // 添加返回按钮
//    draw_button(max_y - 3, (max_x - 20) / 2, 20, "Back to Menu", 0, 300, 1);
//
//    refresh();
//
//    // 等待按钮点击或按键
//    while (demo_running) {
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    if (check_button_click(&event) == 300) {
//                        demo_running = 0;
//                        break;
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        }
//    }
//}
//
//// 演示2: 弹跳球物理模拟
//void demo_bouncing_balls() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = max_y - 8;
//    int win_width = max_x - 10;
//    int win_y = 4;
//    int win_x = 5;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "BOUNCING BALLS PHYSICS SIMULATION");
//
//    // 添加返回按钮
//    draw_button(1, max_x - 20, 18, "Back to Menu", 0, 300, 1);
//
//    // 初始化球
//    Ball balls[8];
//    srand(time(NULL));
//    const char symbols[] = "@Oo*#+$";
//
//    for (int i = 0; i < 8; i++) {
//        balls[i].x = (rand() % (win_width - 10)) + win_x + 5;
//        balls[i].y = (rand() % (win_height - 10)) + win_y + 5;
//        balls[i].dx = (rand() % 100) / 100.0 * 1.0 - 0.5;
//        balls[i].dy = (rand() % 100) / 100.0 * 1.0 - 0.5;
//        balls[i].color = 10 + rand() % 7;
//        balls[i].size = 1 + rand() % 3;
//        balls[i].symbol = symbols[rand() % strlen(symbols)];
//    }
//
//    // 动画循环
//    int frame = 0;
//    time_t start_time = time(NULL);
//    int gravity_enabled = 1;
//    int collision_enabled = 1;
//
//    // 添加控制按钮
//    draw_button(1, 2, 20, "Toggle Gravity", 0, 301, 1);
//    draw_button(1, 24, 20, "Toggle Collision", 0, 302, 1);
//
//    while (demo_running) {
//        // 检查输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//                    if (button_id == 300) {
//                        demo_running = 0;
//                        break;
//                    } else if (button_id == 301) {
//                        gravity_enabled = !gravity_enabled;
//                    } else if (button_id == 302) {
//                        collision_enabled = !collision_enabled;
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        } else if (ch == 'g' || ch == 'G') {
//            gravity_enabled = !gravity_enabled;
//        } else if (ch == 'c' || ch == 'C') {
//            collision_enabled = !collision_enabled;
//        }
//
//        // 清除上一帧的球
//        for (int i = 0; i < 8; i++) {
//            mvaddch((int)balls[i].y, (int)balls[i].x, ' ');
//        }
//
//        // 更新球的位置
//        for (int i = 0; i < 8; i++) {
//            // 应用重力
//            if (gravity_enabled) {
//                balls[i].dy += 0.02;
//            }
//
//            balls[i].x += balls[i].dx;
//            balls[i].y += balls[i].dy;
//
//            // 边界碰撞检测
//            if (balls[i].x < win_x + 1 || balls[i].x > win_x + win_width - 2) {
//                balls[i].dx = -balls[i].dx * 0.9; // 能量损失
//                balls[i].x += balls[i].dx;
//            }
//            if (balls[i].y < win_y + 1 || balls[i].y > win_y + win_height - 2) {
//                balls[i].dy = -balls[i].dy * 0.8; // 能量损失
//                balls[i].y += balls[i].dy;
//            }
//
//            // 球之间的碰撞
//            if (collision_enabled) {
//                for (int j = i + 1; j < 8; j++) {
//                    float dx = balls[i].x - balls[j].x;
//                    float dy = balls[i].y - balls[j].y;
//                    float distance = sqrt(dx*dx + dy*dy);
//                    float min_distance = balls[i].size + balls[j].size;
//
//                    if (distance < min_distance) {
//                        // 简单碰撞响应
//                        float angle = atan2(dy, dx);
//                        balls[i].dx = cos(angle) * 0.8;
//                        balls[i].dy = sin(angle) * 0.8;
//                        balls[j].dx = -cos(angle) * 0.8;
//                        balls[j].dy = -sin(angle) * 0.8;
//                    }
//                }
//            }
//        }
//
//        // 绘制球
//        for (int i = 0; i < 8; i++) {
//            attron(COLOR_PAIR(balls[i].color) | A_BOLD);
//            mvaddch((int)balls[i].y, (int)balls[i].x, balls[i].symbol);
//            attroff(COLOR_PAIR(balls[i].color) | A_BOLD);
//        }
//
//        // 显示状态信息
//        time_t current_time = time(NULL);
//        int elapsed = (int)difftime(current_time, start_time);
//        int fps = elapsed > 0 ? frame / elapsed : frame;
//
//        attron(COLOR_PAIR(STATUS_COLOR) | A_BOLD);
//        mvprintw(1, 2, "Frame: %d | FPS: %d | Balls: 8 | G: %s | C: %s",
//                frame, fps,
//                gravity_enabled ? "ON " : "OFF",
//                collision_enabled ? "ON " : "OFF");
//        attroff(COLOR_PAIR(STATUS_COLOR) | A_BOLD);
//
//        // 绘制鼠标位置
//        MEVENT mouse_event;
//        if (getmouse(&mouse_event) == OK) {
//            last_mouse_x = mouse_event.x;
//            last_mouse_y = mouse_event.y;
//        }
//        attron(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
//        mvprintw(max_y - 1, max_x - 15, "Mouse: %d,%d", last_mouse_x, last_mouse_y);
//        attroff(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
//
//        refresh();
//        napms(30); // 约33 FPS
//        frame++;
//    }
//}
//
//// 演示3: 数字时钟
//void demo_digital_clock() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = 10;
//    int win_width = 30;
//    int win_y = (max_y - win_height) / 2;
//    int win_x = (max_x - win_width) / 2;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "DIGITAL CLOCK");
//
//    // 添加返回按钮
//    draw_button(win_y + win_height, win_x, 20, "Back to Menu", 0, 300, 1);
//
//    // 添加控制按钮
//    draw_button(win_y + win_height, win_x + win_width - 20, 15, "Toggle Format", 0, 301, 1);
//
//    int military_time = 0;
//    int show_date = 1;
//
//    // 主循环
//    while (demo_running) {
//        // 检查输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//                    if (button_id == 300) {
//                        demo_running = 0;
//                        break;
//                    } else if (button_id == 301) {
//                        military_time = !military_time;
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        } else if (ch == 'd' || ch == 'D') {
//            show_date = !show_date;
//        } else if (ch == 't' || ch == 'T') {
//            military_time = !military_time;
//        }
//
//        // 获取当前时间
//        time_t rawtime;
//        struct tm *timeinfo;
//        time(&rawtime);
//        timeinfo = localtime(&rawtime);
//
//        // 格式化时间
//        char time_str[20];
//        if (military_time) {
//            strftime(time_str, sizeof(time_str), "%H:%M:%S", timeinfo);
//        } else {
//            strftime(time_str, sizeof(time_str), "%I:%M:%S %p", timeinfo);
//        }
//
//        char date_str[20];
//        strftime(date_str, sizeof(date_str), "%Y-%m-%d", timeinfo);
//
//        // 绘制时间
//        attron(COLOR_PAIR(CLOCK_COLOR) | A_BOLD);
//        mvprintw(win_y + 3, win_x + (win_width - strlen(time_str)) / 2, "%s", time_str);
//
//        if (show_date) {
//            mvprintw(win_y + 5, win_x + (win_width - strlen(date_str)) / 2, "%s", date_str);
//        }
//        attroff(COLOR_PAIR(CLOCK_COLOR) | A_BOLD);
//
//        // 绘制秒针动画
//        static int anim_state = 0;
//        anim_state = (anim_state + 1) % 4;
//        char anim_char[5] = {'.', 'o', 'O', 'o'};
//        mvaddch(win_y + 7, win_x + (win_width - 1) / 2, anim_char[anim_state]);
//
//        // 显示格式信息
//        attron(COLOR_PAIR(11));
//        mvprintw(win_y + win_height + 2, win_x, "Format: %s | Date: %s",
//                military_time ? "24-hour" : "12-hour",
//                show_date ? "ON" : "OFF");
//        attroff(COLOR_PAIR(11));
//
//        refresh();
//        napms(250); // 每250ms更新一次
//    }
//}
//
//// 演示4: 进度条动画
//void demo_progress_bars() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = 15;
//    int win_width = 60;
//    int win_y = (max_y - win_height) / 2;
//    int win_x = (max_x - win_width) / 2;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "PROGRESS BAR ANIMATION");
//
//    // 添加返回按钮
//    draw_button(win_y + win_height, win_x, 20, "Back to Menu", 0, 300, 1);
//
//    // 进度条状态
//    int progress1 = 0;
//    int progress2 = 0;
//    int progress3 = 0;
//    int dir1 = 1, dir2 = 1, dir3 = 1;
//
//    // 主循环
//    while (demo_running) {
//        // 检查输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    if (check_button_click(&event) == 300) {
//                        demo_running = 0;
//                        break;
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        }
//
//        // 更新进度条
//        progress1 += dir1 * 2;
//        if (progress1 >= 100 || progress1 <= 0) dir1 = -dir1;
//
//        progress2 += dir2 * 3;
//        if (progress2 >= 100 || progress2 <= 0) dir2 = -dir2;
//
//        progress3 += dir3 * 1;
//        if (progress3 >= 100 || progress3 <= 0) dir3 = -dir3;
//
//        // 绘制进度条
//        draw_progress_bar(win_y + 3, win_x + 5, 50, progress1, "Progress 1");
//        draw_progress_bar(win_y + 5, win_x + 5, 50, progress2, "Progress 2");
//        draw_progress_bar(win_y + 7, win_x + 5, 50, progress3, "Progress 3");
//
//        // 绘制说明
//        attron(COLOR_PAIR(11));
//        mvprintw(win_y + 10, win_x + 5, "This demo shows animated progress bars with different speeds.");
//        mvprintw(win_y + 11, win_x + 5, "Press ESC or click 'Back to Menu' to exit.");
//        attroff(COLOR_PAIR(11));
//
//        refresh();
//        napms(50);
//    }
//}
//
//// 演示5: 鼠标交互演示
//void demo_mouse_interaction() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = max_y - 8;
//    int win_width = max_x - 10;
//    int win_y = 4;
//    int win_x = 5;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "MOUSE INTERACTION DEMO");
//
//    // 添加按钮
//    draw_button(win_y + 3, win_x + 10, 15, "Button 1", 0, 1, 1);
//    draw_button(win_y + 3, win_x + 30, 15, "Button 2", 0, 2, 1);
//    draw_button(win_y + 3, win_x + 50, 15, "Button 3", 0, 3, 1);
//
//    // 添加返回按钮
//    draw_button(win_y + win_height - 2, win_x + win_width - 20, 20, "Back to Menu", 0, 300, 1);
//
//    // 添加可点击区域
//    for (int i = 0; i < 5; i++) {
//        int y = win_y + 6 + i * 2;
//        int x = win_x + 10;
//        add_button(y, x, 40, "Clickable Area", 100 + i, 1);
//
//        attron(COLOR_PAIR(12 + i));
//        mvprintw(y, x, "Clickable Area %d (ID %d)", i + 1, 100 + i);
//        attroff(COLOR_PAIR(12 + i));
//    }
//
//    int last_click_id = -1;
//    int click_count = 0;
//
//    // 添加鼠标绘图区域
//    int draw_area_y = win_y + win_height - 8;
//    int draw_area_x = win_x + win_width - 30;
//    int draw_area_width = 25;
//    int draw_area_height = 5;
//
//    char drawing[5][25] = {0};
//
//    // 主循环
//    while (demo_running) {
//        // 显示点击信息
//        if (last_click_id != -1) {
//            attron(COLOR_PAIR(10) | A_BOLD);
//            mvprintw(win_y + win_height - 4, win_x + 5, "Last click: ID %d, Total clicks: %d",
//                    last_click_id, click_count);
//            attroff(COLOR_PAIR(10) | A_BOLD);
//        }
//
//        // 绘制鼠标位置
//        MEVENT mouse_event;
//        if (getmouse(&mouse_event) == OK) {
//            last_mouse_x = mouse_event.x;
//            last_mouse_y = mouse_event.y;
//        }
//        attron(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
//        mvprintw(win_y + 1, win_x + 5, "Mouse Position: %d,%d", last_mouse_x, last_mouse_y);
//        attroff(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
//
//        // 绘制绘图区域边框
//        draw_window(draw_area_y - 1, draw_area_x - 1, draw_area_height + 2, draw_area_width + 2, "Drawing Area");
//
//        // 绘制绘图区域内容
//        for (int y = 0; y < draw_area_height; y++) {
//            for (int x = 0; x < draw_area_width; x++) {
//                if (drawing[y][x]) {
//                    attron(COLOR_PAIR(15));
//                    mvaddch(draw_area_y + y, draw_area_x + x, drawing[y][x]);
//                    attroff(COLOR_PAIR(15));
//                } else {
//                    mvaddch(draw_area_y + y, draw_area_x + x, '.');
//                }
//            }
//        }
//
//        refresh();
//
//        // 检查输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//                    if (button_id == 300) {
//                        demo_running = 0;
//                        break;
//                    } else if (button_id != -1) {
//                        last_click_id = button_id;
//                        click_count++;
//
//                        // 高亮点击的按钮
//                        for (int i = 0; i < button_count; i++) {
//                            if (buttons[i].id == button_id) {
//                                attron(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//                                mvprintw(buttons[i].y, buttons[i].x - 1, ">");
//                                mvprintw(buttons[i].y, buttons[i].x + buttons[i].width + 1, "<");
//                                attroff(COLOR_PAIR(HIGHLIGHT_COLOR) | A_BOLD);
//                                refresh();
//                                napms(300); // 短暂高亮
//                                break;
//                            }
//                        }
//                    }
//
//                    // 检查是否在绘图区域内
//                    if (event.y >= draw_area_y && event.y < draw_area_y + draw_area_height &&
//                        event.x >= draw_area_x && event.x < draw_area_x + draw_area_width) {
//                        int y = event.y - draw_area_y;
//                        int x = event.x - draw_area_x;
//                        drawing[y][x] = drawing[y][x] ? 0 : 'X';
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        } else if (ch == 'c' || ch == 'C') {
//            // 清除绘图区域
//            memset(drawing, 0, sizeof(drawing));
//        }
//
//        napms(50); // 减少CPU使用率
//    }
//}
//
//// 绘制滚动条
//void draw_scrollbar(int y, int x, int height, int top, int total, int visible) {
//    if (total <= visible) return; // 不需要滚动条
//
//    // 计算滑块位置和大小
//    int scrollbar_height = height;
//    int slider_height = (visible * height) / total;
//    if (slider_height < 1) slider_height = 1;
//
//    int slider_pos = (top * height) / total;
//    if (slider_pos + slider_height > height)
//        slider_pos = height - slider_height;
//
//    // 绘制滚动条背景
//    attron(COLOR_PAIR(SCROLL_BG_COLOR) | A_BOLD);
//    for (int i = 0; i < height; i++) {
//        mvaddch(y + i, x, ACS_VLINE);
//    }
//    attroff(COLOR_PAIR(SCROLL_BG_COLOR) | A_BOLD);
//
//    // 绘制滑块
//    attron(COLOR_PAIR(SCROLL_THUMB_COLOR) | A_BOLD);
//    for (int i = 0; i < slider_height; i++) {
//        mvaddch(y + slider_pos + i, x, ACS_CKBOARD);
//    }
//    attroff(COLOR_PAIR(SCROLL_THUMB_COLOR) | A_BOLD);
//}
//
//// 演示7: 多窗口演示
//void demo_multi_window() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    // 创建三个窗口
//    DemoWindow windows[3];
//
//    // 窗口1
//    windows[0] = (DemoWindow){1, 1, 4, 5, 12, 40, "Window 1", 0, 0, 0};
//    // 窗口2
//    windows[1] = (DemoWindow){2, 1, 8, 45, 15, 35, "Window 2", 0, 0, 0};
//    // 窗口3
//    windows[2] = (DemoWindow){3, 1, 18, 20, 10, 50, "Window 3", 0, 0, 0};
//
//    // 为每个窗口添加内容
//    for (int i = 0; i < 3; i++) {
//        windows[i].content_lines = 15;
//        windows[i].content = malloc(windows[i].content_lines * sizeof(char*));
//        for (int j = 0; j < windows[i].content_lines; j++) {
//            windows[i].content[j] = malloc(100);
//            snprintf(windows[i].content[j], 100, "Content line %d for window %d", j+1, i+1);
//        }
//    }
//
//    // 添加控制按钮
//    draw_button(1, 2, 15, "Toggle Win1", 0, 101, 1);
//    draw_button(1, 18, 15, "Toggle Win2", 0, 102, 1);
//    draw_button(1, 34, 15, "Toggle Win3", 0, 103, 1);
//    draw_button(1, 50, 15, "Move Win1", 0, 104, 1);
//    draw_button(max_y - 3, (max_x - 20) / 2, 20, "Back to Menu", 0, 300, 1);
//
//    int move_mode = 0;
//    int move_window = 0;
//
//    while (demo_running) {
//        // 绘制所有可见窗口
//        for (int i = 0; i < 3; i++) {
//            if (windows[i].visible) {
//                draw_window(windows[i].y, windows[i].x,
//                            windows[i].height, windows[i].width,
//                            windows[i].title);
//
//                // 窗口内容
//                int content_y = windows[i].y + 2;
//                int content_x = windows[i].x + 2;
//
//                int max_show = (windows[i].content_lines - windows[i].scroll_pos) < windows[i].height - 4 ?
//                              (windows[i].content_lines - windows[i].scroll_pos) : windows[i].height - 4;
//
//                attron(COLOR_PAIR(10 + i));
//                for (int j = 0; j < max_show; j++) {
//                    mvprintw(content_y + j, content_x, "%s", windows[i].content[j + windows[i].scroll_pos]);
//                }
//
//                // 窗口信息
//                mvprintw(content_y + windows[i].height - 3, content_x,
//                         "Position: %d,%d Size: %dx%d",
//                         windows[i].x, windows[i].y, windows[i].width, windows[i].height);
//                attroff(COLOR_PAIR(10 + i));
//
//                // 添加关闭按钮
//                draw_button(windows[i].y + windows[i].height - 2,
//                           windows[i].x + windows[i].width - 12,
//                           10, "Close", 0, 200 + i, 1);
//
//                // 添加滚动条
//                if (windows[i].content_lines > windows[i].height - 4) {
//                    draw_scrollbar(windows[i].y + 1, windows[i].x + windows[i].width - 1,
//                                  windows[i].height - 2, windows[i].scroll_pos,
//                                  windows[i].content_lines, windows[i].height - 4);
//                }
//            }
//        }
//
//        // 显示帮助信息
//        attron(COLOR_PAIR(11) | A_BOLD);
//        mvprintw(max_y - 1, 2, "Click 'Toggle' to show/hide, 'Move' to reposition windows. Click 'Close' to close.");
//        attroff(COLOR_PAIR(11) | A_BOLD);
//
//        refresh();
//
//        // 处理输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//
//                    if (button_id == 300) { // 返回菜单
//                        demo_running = 0;
//                        break;
//                    }
//                    // 切换窗口可见性
//                    else if (button_id == 101) windows[0].visible = !windows[0].visible;
//                    else if (button_id == 102) windows[1].visible = !windows[1].visible;
//                    else if (button_id == 103) windows[2].visible = !windows[2].visible;
//                    // 进入移动模式
//                    else if (button_id == 104) {
//                        move_mode = 1;
//                        move_window = 0;
//                    }
//                    // 关闭窗口
//                    else if (button_id >= 200 && button_id <= 202) {
//                        int win_idx = button_id - 200;
//                        windows[win_idx].visible = 0;
//                    }
//
//                    // 检查窗口标题栏点击
//                    for (int i = 0; i < 3; i++) {
//                        if (windows[i].visible &&
//                            event.y == windows[i].y &&
//                            event.x >= windows[i].x &&
//                            event.x <= windows[i].x + windows[i].width) {
//                            move_mode = 1;
//                            move_window = i;
//                            break;
//                        }
//                    }
//                }
//                // 拖动窗口
//                else if (move_mode && (event.bstate & BUTTON1_PRESSED)) {
//                    windows[move_window].x = event.x - windows[move_window].width / 2;
//                    windows[move_window].y = event.y;
//
//                    // 边界检查
//                    if (windows[move_window].x < 0) windows[move_window].x = 0;
//                    if (windows[move_window].y < 0) windows[move_window].y = 0;
//                    if (windows[move_window].x + windows[move_window].width > max_x)
//                        windows[move_window].x = max_x - windows[move_window].width;
//                    if (windows[move_window].y + windows[move_window].height > max_y)
//                        windows[move_window].y = max_y - windows[move_window].height;
//                }
//                // 结束移动
//                else if (move_mode && (event.bstate & BUTTON1_RELEASED)) {
//                    move_mode = 0;
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        }
//    }
//
//    // 释放内存
//    for (int i = 0; i < 3; i++) {
//        for (int j = 0; j < windows[i].content_lines; j++) {
//            free(windows[i].content[j]);
//        }
//        free(windows[i].content);
//    }
//}
//
//// 演示8: 滚动条演示
//void demo_scroll_bar() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = 20;
//    int win_width = 60;
//    int win_y = (max_y - win_height) / 2 - 3;
//    int win_x = (max_x - win_width) / 2;
//
//    // 绘制主窗口
//    draw_window(win_y, win_x, win_height, win_width, "SCROLL BAR DEMO");
//
//    // 创建滚动文本
//    ScrollText scroll_text;
//    scroll_text.line_count = 100;
//    scroll_text.top_line = 0;
//    scroll_text.max_lines = win_height - 4;
//
//    // 生成示例文本
//    scroll_text.lines = malloc(scroll_text.line_count * sizeof(char*));
//    for (int i = 0; i < scroll_text.line_count; i++) {
//        scroll_text.lines[i] = malloc(100);
//        snprintf(scroll_text.lines[i], 100, "Line %03d: This is a sample text for scrollbar demonstration. Line %d of %d.",
//                i+1, i+1, scroll_text.line_count);
//    }
//
//    // 添加控制按钮
//    draw_button(win_y + win_height, win_x, 15, "Scroll Up", 0, 101, 1);
//    draw_button(win_y + win_height, win_x + 16, 15, "Scroll Down", 0, 102, 1);
//    draw_button(win_y + win_height, win_x + 32, 15, "Page Up", 0, 103, 1);
//    draw_button(win_y + win_height, win_x + 48, 15, "Page Down", 0, 104, 1);
//    draw_button(max_y - 3, (max_x - 20) / 2, 20, "Back to Menu", 0, 300, 1);
//
//    int dragging = 0;
//    int drag_start = 0;
//
//    while (demo_running) {
//        // 绘制文本内容
//        int content_y = win_y + 2;
//        int content_x = win_x + 2;
//        int max_show = (scroll_text.line_count - scroll_text.top_line) < scroll_text.max_lines ?
//                       (scroll_text.line_count - scroll_text.top_line) : scroll_text.max_lines;
//
//        for (int i = 0; i < max_show; i++) {
//            int color_pair = 10 + ((i + scroll_text.top_line) % 7);
//            attron(COLOR_PAIR(color_pair));
//            mvprintw(content_y + i, content_x, "%s", scroll_text.lines[scroll_text.top_line + i]);
//            attroff(COLOR_PAIR(color_pair));
//        }
//
//        // 绘制滚动条
//        int scrollbar_x = win_x + win_width - 1;
//        draw_scrollbar(win_y + 1, scrollbar_x, win_height - 2,
//                      scroll_text.top_line, scroll_text.line_count, scroll_text.max_lines);
//
//        // 显示状态
//        attron(COLOR_PAIR(11) | A_BOLD);
//        mvprintw(win_y + win_height + 2, win_x, "Lines: %d-%d of %d",
//                scroll_text.top_line + 1, scroll_text.top_line + max_show, scroll_text.line_count);
//        attroff(COLOR_PAIR(11) | A_BOLD);
//
//        // 显示帮助
//        attron(COLOR_PAIR(12));
//        mvprintw(max_y - 1, 2, "Use buttons, arrow keys, or drag the scrollbar to navigate. ESC to exit.");
//        attroff(COLOR_PAIR(12));
//
//        refresh();
//
//        // 处理输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//
//                    if (button_id == 300) { // 返回菜单
//                        demo_running = 0;
//                        break;
//                    }
//                    else if (button_id == 101) { // 上滚
//                        if (scroll_text.top_line > 0) scroll_text.top_line--;
//                    }
//                    else if (button_id == 102) { // 下滚
//                        if (scroll_text.top_line < scroll_text.line_count - scroll_text.max_lines)
//                            scroll_text.top_line++;
//                    }
//                    else if (button_id == 103) { // Page Up
//                        scroll_text.top_line -= scroll_text.max_lines;
//                        if (scroll_text.top_line < 0) scroll_text.top_line = 0;
//                    }
//                    else if (button_id == 104) { // Page Down
//                        scroll_text.top_line += scroll_text.max_lines;
//                        if (scroll_text.top_line > scroll_text.line_count - scroll_text.max_lines)
//                            scroll_text.top_line = scroll_text.line_count - scroll_text.max_lines;
//                    }
//                }
//                // 滚动条拖动
//                else if (event.bstate & BUTTON1_PRESSED) {
//                    if (event.x == scrollbar_x &&
//                        event.y >= win_y + 1 &&
//                        event.y < win_y + win_height - 1) {
//                        dragging = 1;
//                        drag_start = event.y;
//                    }
//                }
//                // 拖动滚动条
//                else if (dragging && (event.bstate & REPORT_MOUSE_POSITION)) {
//                    int delta = event.y - drag_start;
//                    if (delta != 0) {
//                        scroll_text.top_line += (delta * scroll_text.line_count) / (win_height - 2);
//                        if (scroll_text.top_line < 0) scroll_text.top_line = 0;
//                        if (scroll_text.top_line > scroll_text.line_count - scroll_text.max_lines)
//                            scroll_text.top_line = scroll_text.line_count - scroll_text.max_lines;
//                        drag_start = event.y;
//                    }
//                }
//                // 结束拖动
//                else if (dragging && (event.bstate & BUTTON1_RELEASED)) {
//                    dragging = 0;
//                }
//            }
//        }
//        // 键盘滚动支持
//        else if (ch == KEY_UP) {
//            if (scroll_text.top_line > 0) scroll_text.top_line--;
//        }
//        else if (ch == KEY_DOWN) {
//            if (scroll_text.top_line < scroll_text.line_count - scroll_text.max_lines)
//                scroll_text.top_line++;
//        }
//        else if (ch == KEY_PPAGE) { // Page Up
//            scroll_text.top_line -= scroll_text.max_lines;
//            if (scroll_text.top_line < 0) scroll_text.top_line = 0;
//        }
//        else if (ch == KEY_NPAGE) { // Page Down
//            scroll_text.top_line += scroll_text.max_lines;
//            if (scroll_text.top_line > scroll_text.line_count - scroll_text.max_lines)
//                scroll_text.top_line = scroll_text.line_count - scroll_text.max_lines;
//        }
//        else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        }
//    }
//
//    // 释放内存
//    for (int i = 0; i < scroll_text.line_count; i++) {
//        free(scroll_text.lines[i]);
//    }
//    free(scroll_text.lines);
//}
//
//// 演示6: 表单输入演示
//void demo_form_input() {
//    demo_running = 1;
//    clear();
//    clear_buttons();
//
//    int win_height = 20;
//    int win_width = 50;
//    int win_y = (max_y - win_height) / 2;
//    int win_x = (max_x - win_width) / 2;
//
//    // 绘制窗口
//    draw_window(win_y, win_x, win_height, win_width, "FORM INPUT DEMO");
//
//    // 添加返回按钮
//    draw_button(win_y + win_height, win_x, 20, "Back to Menu", 0, 300, 1);
//
//    // 创建表单字段
//    FormField fields[] = {
//        {"Name:", "", 20, 0},
//        {"Email:", "", 30, 0},
//        {"Password:", "", 15, 1},
//        {"Address:", "", 40, 0},
//        {"Phone:", "", 15, 0}
//    };
//    int num_fields = sizeof(fields) / sizeof(fields[0]);
//    int current_field = 0;
//
//    // 添加提交按钮
//    draw_button(win_y + win_height - 3, win_x + win_width - 20, 18, "Submit", 0, 301, 1);
//
//    // 主循环
//    while (demo_running) {
//        // 绘制表单
//        int start_y = win_y + 3;
//        int start_x = win_x + 5;
//
//        for (int i = 0; i < num_fields; i++) {
//            // 绘制标签
//            attron(COLOR_PAIR(i == current_field ? FORM_HIGHLIGHT_COLOR : FORM_COLOR) | A_BOLD);
//            mvprintw(start_y + i * 2, start_x, "%s", fields[i].label);
//
//            // 绘制输入框
//            int field_x = start_x + strlen(fields[i].label) + 1;
//            mvprintw(start_y + i * 2, field_x, "[");
//
//            // 绘制字段值
//            int len = strlen(fields[i].value);
//            if (fields[i].type == 1) { // 密码字段
//                for (int j = 0; j < len; j++) {
//                    addch('*');
//                }
//            } else {
//                printw("%s", fields[i].value);
//            }
//
//            // 绘制输入框剩余部分
//            for (int j = len; j < fields[i].max_len; j++) {
//                addch(' ');
//            }
//            addch(']');
//
//            attroff(COLOR_PAIR(i == current_field ? FORM_HIGHLIGHT_COLOR : FORM_COLOR) | A_BOLD);
//        }
//
//        // 显示帮助信息
//        attron(COLOR_PAIR(11) | A_BOLD);
//        mvprintw(win_y + win_height - 5, win_x + 5, "Use TAB to navigate, ENTER to submit, ESC to exit.");
//        attroff(COLOR_PAIR(11) | A_BOLD);
//
//        refresh();
//
//        // 处理输入
//        int ch = getch();
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                if (event.bstate & BUTTON1_CLICKED) {
//                    int button_id = check_button_click(&event);
//                    if (button_id == 300) {
//                        demo_running = 0;
//                        break;
//                    } else if (button_id == 301) {
//                        // 表单提交
//                        demo_running = 0;
//                        break;
//                    }
//
//                    // 检查字段点击
//                    for (int i = 0; i < num_fields; i++) {
//                        int field_y = start_y + i * 2;
//                        int field_x = start_x + strlen(fields[i].label) + 1;
//
//                        if (event.y == field_y &&
//                            event.x >= field_x &&
//                            event.x <= field_x + fields[i].max_len + 2) {
//                            current_field = i;
//                            break;
//                        }
//                    }
//                }
//            }
//        } else if (ch == 27) { // ESC键
//            demo_running = 0;
//            break;
//        } else if (ch == '\t') { // TAB键
//            current_field = (current_field + 1) % num_fields;
//        } else if (ch == KEY_BTAB) { // Shift+TAB
//            current_field = (current_field - 1 + num_fields) % num_fields;
//        } else if (ch == '\n' || ch == KEY_ENTER) { // 提交表单
//            demo_running = 0;
//            break;
//        } else if (ch == KEY_BACKSPACE || ch == 127) { // 退格键
//            int len = strlen(fields[current_field].value);
//            if (len > 0) {
//                fields[current_field].value[len - 1] = '\0';
//            }
//        } else if (isprint(ch) && strlen(fields[current_field].value) < fields[current_field].max_len) {
//            // 添加字符
//            int len = strlen(fields[current_field].value);
//            fields[current_field].value[len] = ch;
//            fields[current_field].value[len + 1] = '\0';
//        }
//    }
//}
//
//
//
//int N_test() {
////    // 设置本地化
////    setlocale(LC_ALL, "");
////
////    // 设置信号处理
////    signal(SIGWINCH, handle_resize);
////
////    // 初始化ncurses
////    initscr();
////    cbreak();
////    noecho();
////    keypad(stdscr, TRUE);
////    curs_set(0);
////    timeout(100); // 非阻塞输入
////
////    // 启用鼠标支持
////    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
////    printf("\033[?1003h\n"); // 使能鼠标移动报告
////
////    // 检查颜色支持
////    if (!has_colors()) {
////        endwin();
////        printf("Your terminal does not support color!\n");
////        return 1;
////    }
////
////    // 初始化颜色
////    init_colors();
////
////    int selected = 0;
////
////    // 主循环
////    while (1) {
////        getmaxyx(stdscr, max_y, max_x);
////
////        // 检查终端尺寸
////        if (max_y < 30 || max_x < 80) {
////            clear();
////            draw_window(max_y / 2 - 2, (max_x - 50) / 2, 5, 50, "TERMINAL SIZE ERROR");
////
////            attron(COLOR_PAIR(ERROR_COLOR) | A_BOLD);
////            mvprintw(max_y / 2, (max_x - 40) / 2, "Minimum size required: 80x30");
////            mvprintw(max_y / 2 + 1, (max_x - 40) / 2, "Current size: %dx%d", max_x, max_y);
////            mvprintw(max_y / 2 + 2, (max_x - 40) / 2, "Resize terminal and press any key...");
////            attroff(COLOR_PAIR(ERROR_COLOR) | A_BOLD);
////
////            refresh();
////            getch();
////            need_resize = 0;
////            continue;
////        }
////
////        // 处理终端大小变化
////        if (need_resize) {
////            endwin();
////            refresh();
////            clear();
////            need_resize = 0;
////        }
////
////        // 绘制界面
////        clear();
////
////        // 绘制背景
////        attron(COLOR_PAIR(16) | A_BOLD);
////        for (int y = 0; y < max_y; y++) {
////            for (int x = 0; x < max_x; x++) {
////                if ((x + y) % 2 == 0) {
////                    mvaddch(y, x, ACS_BULLET);
////                }
////            }
////        }
////        attroff(COLOR_PAIR(16) | A_BOLD);
////
////        // 绘制标题
////        draw_title();
////
////        // 绘制菜单
////        draw_menu(selected);
////
////        // 显示状态信息
////        attron(COLOR_PAIR(STATUS_COLOR) | A_BOLD);
////        mvprintw(max_y - 1, 2, "Terminal: %dx%d | Use Mouse or Arrow Keys | ESC Exit", max_x, max_y);
////        attroff(COLOR_PAIR(STATUS_COLOR) | A_BOLD);
////
////        // 显示鼠标位置
////        attron(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
////        mvprintw(max_y - 1, max_x - 15, "Mouse: %d,%d", last_mouse_x, last_mouse_y);
////        attroff(COLOR_PAIR(MOUSE_COLOR) | A_BOLD);
////
////        refresh();
////
////        // 处理输入
////        int ch = getch();
////        if (ch == KEY_MOUSE) {
////            MEVENT event;
////            if (getmouse(&event) == OK) {
////                if (event.bstate & BUTTON1_CLICKED) {
////                    int button_id = check_button_click(&event);
////                    if (button_id > 0 && button_id <= 9) {
////                        selected = button_id - 1;
////                    } else if (button_id == 100) { // Select按钮
////                        // 直接执行当前选中项
////                    } else if (button_id == 200) { // Exit按钮
////                        endwin();
////                        return 0;
////                    }
////
////                    // 如果点击了菜单项或选择按钮
////                    if (button_id > 0 && button_id <= 100) {
////                        if (selected == 8) { // 退出
////                            endwin();
////                            return 0;
////                        }
////
////                        // 运行选中的演示
////                        switch (selected) {
////                            case 0: demo_text_attributes(); break;
////                            case 1: demo_bouncing_balls(); break;
////                            case 2: demo_digital_clock(); break;
////                            case 3: demo_progress_bars(); break;
////                            case 4: demo_mouse_interaction(); break;
////                            case 5: demo_form_input(); break;
////                            case 6: demo_multi_window(); break;
////                            case 7: demo_scroll_bar(); break;
////                        }
////                    }
////                }
////            }
////        } else {
////            // 键盘处理
////            switch (ch) {
////                case KEY_UP:
////                    selected = (selected - 1 + 9) % 9;
////                    break;
////                case KEY_DOWN:
////                    selected = (selected + 1) % 9;
////                    break;
////                case '\n': // Enter键
////                case KEY_ENTER:
////                    if (selected == 8) { // 退出
////                        endwin();
////                        return 0;
////                    }
////
////                    // 运行选中的演示
////                    switch (selected) {
////                        case 0: demo_text_attributes(); break;
////                        case 1: demo_bouncing_balls(); break;
////                        case 2: demo_digital_clock(); break;
////                        case 3: demo_progress_bars(); break;
////                        case 4: demo_mouse_interaction(); break;
////                        case 5: demo_form_input(); break;
////                        case 6: demo_multi_window(); break;
////                        case 7: demo_scroll_bar(); break;
////                    }
////                    break;
////                case 27: // ESC键
////                    endwin();
////                    return 0;
////            }
////        }
////    }
////
////    endwin();
////    return 0;
//    initscr();
//    cbreak();
//    noecho();
//    keypad(stdscr, TRUE);
//
//    // 创建窗口（高度10，宽度30，起始位置(y=5, x=10)）
//    WINDOW *win = newwin(10, 30, 5, 10);
//    box(win, 0, 0); // 绘制边框
//    mvwprintw(win, 1, 1, "按 ESC 退出");
//    wrefresh(win);
//
//    while (1) {
//       int ch = getch();
//       if (ch == 27) break; // ESC 键
//    }
//
//    endwin();
//    return 0;
//}

//#include <ncurses.h>
//#include <string.h>
//#include <ctype.h>
//#include <stdlib.h>
//#include "S.h"
//
//#define MAX_ITEMS MAX_RESULTS_S
//#define MAX_INPUT_LEN 60
//
//// 搜索框函数
//// 参数：
////   start_y, start_x - 搜索框起始位置
////   width - 搜索框宽度
////   list_height - 候选列表显示高度
////   items - 候选字符串数组
////   count - 数组长度
//// 返回值：用户选择的字符串指针（需调用者释放），取消选择返回NULL
//char *search_box(int start_y, int start_x, int width, int list_height, SRes *S/*,
//                const char **items, int count*/) {
//    // 输入缓冲区
//    char input[MAX_INPUT_LEN] = {0};
//    int input_pos = 0;
//
//    // 选择状态
//    int selected = 0;
//    int start_idx = 0;
//
//    // 过滤结果
//    int filtered_count = 0;
//    const char *filtered_items[MAX_ITEMS];
//
//    // 创建搜索框窗口
//    WINDOW *input_win = newwin(3, width, start_y, start_x);
//    WINDOW *list_win = newwin(list_height + 2, width, start_y + 3, start_x);
//    keypad(input_win, TRUE); // 启用功能键
//
////    // 初始过滤
////    for (int i = 0; i < count; i++) {
////        filtered_items[filtered_count++] = items[i];
////        if (filtered_count >= MAX_ITEMS) break;
////    }
//
//    int ch;
//    while (1) {
//        // 绘制输入框
//        werase(input_win);
//        box(input_win, 0, 0);
//        mvwprintw(input_win, 1, 1, "Search: ");
//        wprintw(input_win, "%.*s", width - 10, input);
//        wmove(input_win, 1, 9 + input_pos); // 光标位置
//        wrefresh(input_win);
//
//        // 绘制候选列表
//        werase(list_win);
//        box(list_win, 0, 0);
//
//        int display_count = (filtered_count < list_height) ? filtered_count : list_height;
//        for (int i = 0; i < display_count; i++) {
//            int idx = start_idx + i;
//
//            // 高亮选中项
//            if (idx == selected) {
//                wattron(list_win, A_REVERSE);
//                mvwprintw(list_win, i + 1, 1, " %-*.*s", width - 2, width - 2, filtered_items[idx]);
//                wattroff(list_win, A_REVERSE);
//            } else {
//                mvwprintw(list_win, i + 1, 1, " %-*.*s", width - 2, width - 2, filtered_items[idx]);
//            }
//        }
//
////        // 显示结果计数
//        mvwprintw(list_win, list_height + 1, 1, " %d ", filtered_count);
//        wrefresh(list_win);
//
//        // 处理输入
//        ch = wgetch(input_win);
//
//        switch(ch) {
//            case KEY_BACKSPACE:
//            case 127: // 退格键
//                if (input_pos > 0) {
//                    input[--input_pos] = '\0';
//                    filtered_count = fuzzy_S(S, input);
//                    for (int i = 0; i < filtered_count; i++) {
//                        filtered_items[i] = S->fuzzy_search[i];
////                        printf("%s\n",filtered_items[i]);
//                        if (i >= MAX_ITEMS) break;
//                    }
//                    selected = 0;
//                    start_idx = 0;
//                }
//                break;
//
//            case KEY_UP:
//                if (selected > 0) selected--;
//                if (selected < start_idx) start_idx = selected;
//                break;
//
//            case KEY_DOWN:
//                if (selected < filtered_count - 1) selected++;
//                if (selected >= start_idx + list_height)
//                    start_idx = selected - list_height + 1;
//                break;
//
//            case KEY_PPAGE: // Page Up
//                selected = (selected > list_height) ? selected - list_height : 0;
//                start_idx = (start_idx > list_height) ? start_idx - list_height : 0;
//                break;
//
//            case KEY_NPAGE: // Page Down
//                if (selected < filtered_count - list_height) {
//                    selected += list_height;
//                    start_idx += list_height;
//                } else {
//                    selected = filtered_count - 1;
//                    start_idx = (filtered_count > list_height) ? filtered_count - list_height : 0;
//                }
//                break;
//
//            case '\n': // 回车确认
//                if (filtered_count > 0) {
//                    // 清理窗口
//                    werase(input_win);
//                    werase(list_win);
//                    wrefresh(input_win);
//                    wrefresh(list_win);
//                    delwin(input_win);
//                    delwin(list_win);
//
//                    return strdup(filtered_items[selected]);
//                }
//                break;
//
//            case 27: // ESC键
//                werase(input_win);
//                werase(list_win);
//                wrefresh(input_win);
//                wrefresh(list_win);
//                delwin(input_win);
//                delwin(list_win);
//                return NULL;
//
//            default:
//                // 可打印字符
//                if (input_pos < MAX_INPUT_LEN - 1 && isprint(ch)) {
//                    input[input_pos++] = ch;
//                    input[input_pos] = '\0';
//                    filtered_count = fuzzy_S(S, input);
//                    for (int i = 0; i < filtered_count; i++) {
//                        filtered_items[i] = S->fuzzy_search[i];
////                        printf("%s\n",filtered_items[i]);
//                        if (i >= MAX_ITEMS) break;
//                    }
//                    selected = 0;
//                    start_idx = 0;
//                }
//        }
//    }
//}
//
//// 使用示例
//int NS_test(SRes *S) {
//    // 初始化 ncurses
//    initscr();
//    cbreak();
//    noecho();
//    keypad(stdscr, TRUE);
//    curs_set(1);
//
//    // 启用颜色（可选）
//    start_color();
//    init_pair(1, COLOR_CYAN, COLOR_BLACK);
//    init_pair(2, COLOR_YELLOW, COLOR_BLACK);
//
////    // 候选数据
////    const char *items[] = {
////        "Apple", "Banana", "Cherry", "Date", "Elderberry",
////        "Fig", "Grape", "Honeydew", "Kiwi", "Lemon",
////        "Mango", "Nectarine", "Orange", "Peach", "Quince",
////        "Raspberry", "Strawberry", "Tangerine", "Watermelon"
////    };
////    int count = sizeof(items) / sizeof(items[0]);
//
//    // 获取屏幕尺寸
//    int max_y, max_x;
//    getmaxyx(stdscr, max_y, max_x);
//
//    // 计算搜索框位置（居中）
//    int width = max_x * 0.6;
//    int start_x = (max_x - width) / 2;
//    int start_y = max_y / 4;
//    int list_height = MAX_RESULTS_S;
//
//    // 调用搜索框
//    char *result = search_box(start_y, start_x, width, list_height, S/*, items, count*/);
//
//    // 清理并显示结果
//    endwin();
//
//    if (result) {
//        printf("You selected: %s\n", result);
//        free(result);
//    } else {
//        printf("Selection canceled.\n");
//    }
//
//    return 0;
//}

//#endif

//#include <ncurses.h>
//#include <string.h>
//
//#define MAX_TABS 8
//#define HIGHLIGHT_PAIR 1
//#define TITLE_PAIR 2
//#define INACTIVE_PAIR 3
//#define CONTENT_PAIR 4
//#define STATUS_PAIR 5
//
//typedef struct {
//    const char *label;    // 标签文本
//    const char **content; // 内容行数组
//    int lines;            // 内容行数
//} Tab;
//
//// 初始化颜色对（考虑终端背景兼容性）
//void init_color_pairs() {
//    start_color();
//
//    // 检测终端背景色并选择合适的颜色方案
//    if (has_colors() && COLORS >= 8) {
//        // 为深色背景终端配置
//        if (use_default_colors() == OK) {
//            init_pair(HIGHLIGHT_PAIR, COLOR_YELLOW, -1);   // 高亮项（黄色）
//            init_pair(TITLE_PAIR, COLOR_CYAN, -1);         // 标题（青色）
//            init_pair(INACTIVE_PAIR, COLOR_WHITE, -1);     // 非激活标签（白色）
//            init_pair(CONTENT_PAIR, COLOR_GREEN, -1);      // 内容（绿色）
//            init_pair(STATUS_PAIR, COLOR_MAGENTA, -1);     // 状态栏（品红）
//        } else {
//            // 标准终端配置
//            init_pair(HIGHLIGHT_PAIR, COLOR_YELLOW, COLOR_BLACK);
//            init_pair(TITLE_PAIR, COLOR_CYAN, COLOR_BLACK);
//            init_pair(INACTIVE_PAIR, COLOR_WHITE, COLOR_BLUE);
//            init_pair(CONTENT_PAIR, COLOR_GREEN, COLOR_BLACK);
//            init_pair(STATUS_PAIR, COLOR_MAGENTA, COLOR_BLACK);
//        }
//    }
//}
//
//// 显示模板函数
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active) {
//    // 获取父窗口尺寸
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    // 初始化颜色
//    init_color_pairs();
//
//    keypad(content_win, TRUE);
//    curs_set(0);  // 隐藏光标
//
//    int ch;
//    while ((ch = wgetch(content_win))) {
//        // ESC 或 'q' 退出
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') active = (active - 1 + tab_count) % tab_count;
//        if (ch == KEY_RIGHT || ch == 'l') active = (active + 1) % tab_count;
//
//        // --- 绘制标题区 ---
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(TITLE_PAIR) | A_BOLD);
//        box(title_win, 0, 0);
//        mvwprintw(title_win, 0, (max_x - strlen(title)) / 2, " %s ", title);
//        wattroff(title_win, COLOR_PAIR(TITLE_PAIR) | A_BOLD);
//
//        // 副标题
//        wattron(title_win, A_DIM);
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM);
//        wrefresh(title_win);
//
//        // --- 绘制标签栏 ---
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(HIGHLIGHT_PAIR) | A_BOLD);
//                waddch(tab_win, ' '); // 左侧空格
//                waddch(tab_win, ACS_RARROW); // 左箭头
//            } else {
//                wattron(tab_win, COLOR_PAIR(INACTIVE_PAIR));
//                waddch(tab_win, ' ');
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                waddch(tab_win, ACS_LARROW); // 右箭头
//                waddch(tab_win, ' '); // 右侧空格
//                wattroff(tab_win, COLOR_PAIR(HIGHLIGHT_PAIR) | A_BOLD);
//            } else {
//                waddch(tab_win, ' ');
//                wattroff(tab_win, COLOR_PAIR(INACTIVE_PAIR));
//            }
//
//            x += strlen(tabs[i].label) + 5; // 标签宽度
//        }
//        wrefresh(tab_win);
//
//        // --- 绘制内容区 ---
//        werase(content_win);
//        wattron(content_win, COLOR_PAIR(CONTENT_PAIR));
//        box(content_win, 0, 0);
//
//        // 显示内容
//        int content_y, content_x;
//        getmaxyx(content_win, content_y, content_x);
//        int y = 1;
//
//        for (int i = 0; i < tabs[active].lines && y < content_y - 1; i++) {
//            const char *line = tabs[active].content[i];
//            int len = strlen(line);
//            int start = 0;
//
//            // 处理长行换行
//            while (start < len && y < content_y - 1) {
//                int chunk = content_x - 2;
//                if (start + chunk > len) chunk = len - start;
//
//                mvwprintw(content_win, y, 1, "%.*s", chunk, line + start);
//                start += chunk;
//                y++;
//            }
//        }
//
//        // 底部状态栏
//        wattron(content_win, COLOR_PAIR(STATUS_PAIR) | A_DIM);
//        mvwprintw(content_win, content_y - 1, 1,
//                 "←/→: Switch | Tab %d/%d | Q: Quit", active + 1, tab_count);
//        wattroff(content_win, COLOR_PAIR(STATUS_PAIR) | A_DIM);
//
//        wattroff(content_win, COLOR_PAIR(CONTENT_PAIR));
//        wrefresh(content_win);
//    }
//
//    // 清理子窗口
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
//int N_test() {
//    // 初始化 ncurses
//    initscr();
//    cbreak();
//    noecho();
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 标签1: 系统信息
//    const char *sys_info[] = {
//        "System Information:",
//        "------------------",
//        "OS: Linux 5.15.0-86-generic",
//        "Host: myserver.local",
//        "Uptime: 15 days, 3:45:21"
//    };
//    tabs[0] = (Tab){"System", sys_info, 5};
//
//    // 标签2: 网络状态
//    const char *net_info[] = {
//        "Network Status:",
//        "--------------",
//        "eth0: 192.168.1.15 (up) [1.2 Gbps]",
//        "Active connections: 12",
//        "Bandwidth: In 45.2 MB/s, Out 12.8 MB/s"
//    };
//    tabs[1] = (Tab){"Network", net_info, 5};
//
//    // 标签3: 用户列表
//    const char *users[] = {
//        "Active Users:",
//        "------------",
//        "1. alice (SSH: 192.168.1.10)",
//        "2. bob   (GUI: local console)",
//        "3. charlie (Web: 10.0.0.5)",
//        "4. diana (API: 172.16.0.8)"
//    };
//    tabs[2] = (Tab){"Users", users, 6};
//
//    // 显示模板
//    display_template(main_win,
//                    "SERVER DASHBOARD",
//                    "Real-time system monitoring",
//                    tabs, 3, 0);
//
//    // 清理
//    delwin(main_win);
//    endwin();
//    return 0;
//}
//

//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//
//// 检测终端是否使用深色背景
//bool is_dark_background() {
//    // 尝试使用默认颜色设置
//    if (use_default_colors() != OK) {
//        return true; // 默认假设深色背景
//    }
//
//    // 检查颜色对对比度
//    init_pair(100, COLOR_BLACK, -1);
//    init_pair(101, COLOR_WHITE, -1);
//
//    // 获取当前终端的背景属性
//    int bg = getbkgd(stdscr) & A_COLOR;
//
//    // 简单启发式：如果黑色文本在默认背景上不可见，可能是深色背景
//    attron(COLOR_PAIR(100));
//    printw(" ");
//    int black_visible = (inch() & A_CHARTEXT) == ' ';
//    attroff(COLOR_PAIR(100));
//
//    return !black_visible;
//}
//
//// 初始化自适应颜色对
//void init_adaptive_colors() {
//    start_color();
//
//    // 尝试使用透明背景
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    // 定义颜色方案
//    if (dark_bg) {
//        // 深色背景方案
//        init_pair(1, COLOR_WHITE, -1);    // 常规文本
//        init_pair(2, COLOR_YELLOW, -1);   // 强调文本
//        init_pair(3, COLOR_CYAN, -1);     // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//    } else {
//        // 浅色背景方案
//        init_pair(1, COLOR_BLACK, -1);    // 常规文本
//        init_pair(2, COLOR_BLUE, -1);     // 强调文本
//        init_pair(3, COLOR_MAGENTA, -1);  // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//    }
//}
//
//// 自适应文本绘制函数
//// 参数:
////   win - 目标窗口
////   y - 起始行
////   x - 起始列
////   height - 最大高度
////   width - 最大宽度
////   text - 要显示的文本（可包含换行符）
////   color_type - 颜色类型 (0=默认, 1=常规, 2=强调, 3=标题, 4=成功, 5=错误)
//void draw_adaptive_text(WINDOW *win, int y, int x,
//                        int height, int width,
//                        const char *text, int color_type) {
//    // 确保颜色类型在有效范围内
//    if (color_type < 0 || color_type > 5) color_type = 1;
//
//    // 应用颜色
//    wattron(win, COLOR_PAIR(color_type));
//
//    // 复制文本以便处理
//    char *text_copy = strdup(text);
//    if (!text_copy) return;
//
//    int current_y = y;
//    char *line = strtok(text_copy, "\n");
//
//    while (line && current_y < y + height) {
//        int line_len = strlen(line);
//        int current_x = x;
//        int start_pos = 0;
//
//        // 处理单行中的长文本
//        while (start_pos < line_len && current_y < y + height) {
//            // 计算当前行可显示的长度
//            int chunk_len = width - (current_x - x);
//            if (chunk_len <= 0) {
//                current_y++;
//                current_x = x;
//                chunk_len = width;
//            }
//
//            // 查找最佳断点位置（空格或标点）
//            int break_pos = chunk_len;
//            bool found_break = false;
//
//            // 避免截断单词
//            if (chunk_len < line_len - start_pos) {
//                for (int i = chunk_len - 1; i > 0; i--) {
//                    char c = line[start_pos + i];
//                    if (c == ' ' || c == ',' || c == '.' || c == ';' || c == ':') {
//                        break_pos = i + 1;
//                        found_break = true;
//                        break;
//                    }
//                }
//
//                // 如果没找到合适的断点且单词太长，强制截断
//                if (!found_break && chunk_len < line_len - start_pos) {
//                    // 向前查找断点
//                    for (int i = chunk_len; i < line_len - start_pos; i++) {
//                        char c = line[start_pos + i];
//                        if (c == ' ' || c == ',' || c == '.' || c == ';' || c == ':') {
//                            break_pos = i;
//                            found_break = true;
//                            break;
//                        }
//                    }
//                }
//            }
//
//            // 防止越界
//            if (start_pos + break_pos > line_len) {
//                break_pos = line_len - start_pos;
//            }
//
//            // 绘制文本块
//            mvwaddnstr(win, current_y, current_x, line + start_pos, break_pos);
//
//            // 更新位置
//            start_pos += break_pos;
//            current_x += break_pos;
//
//            // 处理行尾的空白（避免在行首显示空格）
//            while (line[start_pos] == ' ' && start_pos < line_len) {
//                start_pos++;
//            }
//
//            // 如果还有剩余文本，换到下一行
//            if (start_pos < line_len && current_x >= x + width) {
//                current_y++;
//                current_x = x;
//            }
//        }
//
//        // 获取下一行
//        line = strtok(NULL, "\n");
//        current_y++;
//    }
//
//    // 恢复颜色
//    wattroff(win, COLOR_PAIR(color_type));
//    free(text_copy);
//}
//
//// 使用示例
//int N_test() {
//    // 初始化 ncurses
//    initscr();
//    cbreak();
//    noecho();
//    keypad(stdscr, TRUE);
//
//    // 初始化自适应颜色
//    init_adaptive_colors();
//
//    // 获取终端尺寸
//    int max_y, max_x;
//    getmaxyx(stdscr, max_y, max_x);
//
//    // 创建内容窗口
//    WINDOW *content_win = newwin(max_y - 4, max_x - 4, 2, 2);
//    box(content_win, 0, 0);
//
//    // 长文本示例（包含换行符）
//    const char *long_text =
//        "Adaptive Text Drawing Function\n\n"
//        "This function automatically adapts to terminal background colors:\n"
//        "- On dark backgrounds, uses light text colors\n"
//        "- On light backgrounds, uses dark text colors\n\n"
//        "Features:\n"
//        "1. Smart word wrapping that avoids breaking words\n"
//        "2. Support for multiple color types based on content\n"
//        "3. Automatic handling of newline characters\n"
//        "4. Boundary protection to prevent text overflow\n\n"
//        "Long paragraph test: "
//        "The quick brown fox jumps over the lazy dog. This sentence contains "
//        "all letters of the English alphabet. Repeatedly typing long sentences "
//        "helps verify that the wrapping algorithm works correctly in various "
//        "situations, including edge cases where words are longer than the "
//        "available line width.";
//
//    // 绘制文本
//    draw_adaptive_text(content_win,
//                       1, 1,                         // 起始位置 (y,x)
//                       max_y - 8, max_x - 6,          // 可用高度和宽度
//                       long_text,
//                       3);                            // 标题颜色
//
//    // 添加状态信息
//    mvwprintw(content_win, max_y - 7, 1, "Terminal size: %dx%d", max_x, max_y);
//
//    // 检测背景类型
//    const char *bg_type = is_dark_background() ? "Dark" : "Light";
//    mvwprintw(content_win, max_y - 6, 1, "Background: %s", bg_type);
//
//    // 添加窗口标题
//    mvwprintw(content_win, 0, 2, " Adaptive Text Demo ");
//
//    wrefresh(content_win);
//    getch();
//
//    // 清理
//    delwin(content_win);
//    endwin();
//    return 0;
//}

/*
 V1
 */
//
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//
//#define MAX_TABS 8
//
//// 改进的背景检测函数（兼容 macOS 深色模式）
//bool is_dark_background() {
//    // 尝试使用默认颜色设置
//    if (use_default_colors() != OK) {
//        // 如果失败，使用更可靠的检测方法
//        // macOS 终端通常报告支持 256 色，我们可以利用这一点
//        if (can_change_color() && COLORS >= 256) {
//            // 查询默认背景色
//            short r, g, b;
//            color_content(0, &r, &g, &b); // 查询颜色0（黑色）
//
//            // 计算亮度（0-1000）
//            int brightness = r + g + b;
//
//            // 如果亮度低于阈值，则认为是深色背景
//            return brightness < 500;
//        }
//        return true; // 默认假设深色背景
//    }
//
//    // 更可靠的检测方法：创建测试窗口
//    WINDOW *test_win = newwin(1, 1, LINES - 1, COLS - 1);
//    wbkgd(test_win, COLOR_PAIR(0)); // 使用默认颜色对
//    wrefresh(test_win);
//
//    // 获取背景属性
//    chtype bg = getbkgd(test_win);
//    delwin(test_win);
//
//    // 提取背景颜色
//    int bg_color = (bg & A_COLOR) >> 8;
//
//    // 如果背景颜色是黑色或未设置，则认为是深色背景
//    if (bg_color == 0 || bg_color == -1) {
//        return true;
//    }
//
//    // 查询背景颜色的 RGB 值
//    short r, g, b;
//    color_content(bg_color, &r, &g, &b);
//
//    // 计算亮度（0-1000）
//    int brightness = r + g + b;
//
//    // 如果亮度低于阈值，则认为是深色背景
//    return brightness < 500;
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//
//    // 尝试使用透明背景
//    if (use_default_colors() != OK) {
//        use_default_colors(); // 再次尝试
//    }
//
//    bool dark_bg = is_dark_background();
//
//    // 定义颜色方案
//    if (dark_bg) {
//        // 深色背景方案（macOS 深色模式优化）
//        init_pair(1, COLOR_WHITE, -1);    // 常规文本
//        init_pair(2, COLOR_YELLOW, -1);   // 强调文本
//        init_pair(3, COLOR_CYAN, -1);     // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏反色
//    } else {
//        // 浅色背景方案
//        init_pair(1, COLOR_BLACK, -1);    // 常规文本
//        init_pair(2, COLOR_BLUE, -1);     // 强调文本
//        init_pair(3, COLOR_MAGENTA, -1);  // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_WHITE, COLOR_BLUE); // 状态栏反色
//    }
//}
//
//// 自适应文本绘制函数
//void draw_adaptive_text(WINDOW *win, int y, int x,
//                        int height, int width,
//                        const char *text, int color_type) {
//    // 确保颜色类型在有效范围内
//    if (color_type < 1 || color_type > 5) color_type = 1;
//
//    // 应用颜色
//    wattron(win, COLOR_PAIR(color_type));
//
//    // 复制文本以便处理
//    char *text_copy = strdup(text);
//    if (!text_copy) return;
//
//    int current_y = y;
//    char *line = strtok(text_copy, "\n");
//
//    while (line && current_y < y + height) {
//        int line_len = strlen(line);
//        int current_x = x;
//        int start_pos = 0;
//
//        // 处理单行中的长文本
//        while (start_pos < line_len && current_y < y + height) {
//            // 计算当前行可显示的长度
//            int chunk_len = width - (current_x - x);
//            if (chunk_len <= 0) {
//                current_y++;
//                current_x = x;
//                chunk_len = width;
//            }
//
//            // 查找最佳断点位置
//            int break_pos = chunk_len;
//            bool found_break = false;
//
//            if (chunk_len < line_len - start_pos) {
//                // 向后查找断点
//                for (int i = chunk_len - 1; i > 0; i--) {
//                    char c = line[start_pos + i];
//                    if (c == ' ' || c == ',' || c == '.' || c == ';' || c == ':') {
//                        break_pos = i + 1;
//                        found_break = true;
//                        break;
//                    }
//                }
//
//                // 如果没找到合适的断点，向前查找
//                if (!found_break) {
//                    for (int i = chunk_len; i < line_len - start_pos; i++) {
//                        char c = line[start_pos + i];
//                        if (c == ' ' || c == ',' || c == '.' || c == ';' || c == ':') {
//                            break_pos = i;
//                            found_break = true;
//                            break;
//                        }
//                    }
//                }
//            }
//
//            // 防止越界
//            if (start_pos + break_pos > line_len) {
//                break_pos = line_len - start_pos;
//            }
//
//            // 绘制文本块
//            mvwaddnstr(win, current_y, current_x, line + start_pos, break_pos);
//
//            // 更新位置
//            start_pos += break_pos;
//            current_x += break_pos;
//
//            // 跳过行尾空白
//            while (line[start_pos] == ' ' && start_pos < line_len) {
//                start_pos++;
//            }
//
//            // 换行处理
//            if (start_pos < line_len && current_x >= x + width) {
//                current_y++;
//                current_x = x;
//            }
//        }
//
//        // 获取下一行
//        line = strtok(NULL, "\n");
//        current_y++;
//    }
//
//    // 恢复颜色
//    wattroff(win, COLOR_PAIR(color_type));
//    free(text_copy);
//}
//
//typedef struct {
//    const char *label;    // 标签文本
//    const char *content;  // 内容文本（包含换行符）
//} Tab;
//
//// 显示模板函数（macOS 深色模式优化版）
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active) {
//    // 获取父窗口尺寸
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    // 初始化颜色
//    init_adaptive_colors();
//
//    keypad(content_win, TRUE);
//    curs_set(0);  // 隐藏光标
//
//    int ch;
//    while ((ch = wgetch(content_win))) {
//        // ESC 或 'q' 退出
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') active = (active - 1 + tab_count) % tab_count;
//        if (ch == KEY_RIGHT || ch == 'l') active = (active + 1) % tab_count;
//
//        // --- 绘制标题区 ---
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//        mvwprintw(title_win, 0, (max_x - strlen(title)) / 2, " %s ", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        // 副标题
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // --- 绘制标签栏 ---
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                waddch(tab_win, ' ');
//                waddch(tab_win, ACS_RARROW);
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                waddch(tab_win, ' ');
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                waddch(tab_win, ACS_LARROW);
//                waddch(tab_win, ' ');
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                waddch(tab_win, ' ');
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += strlen(tabs[i].label) + 5;
//        }
//        wrefresh(tab_win);
//
//        // --- 绘制内容区 ---
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        // 获取内容区尺寸
//        int content_y, content_x;
//        getmaxyx(content_win, content_y, content_x);
//
//        // 使用自适应文本绘制函数显示内容
//        draw_adaptive_text(content_win,
//                          1, 1,                     // 起始位置
//                          content_y - 2,             // 可用高度
//                          content_x - 2,             // 可用宽度
//                          tabs[active].content,      // 内容文本
//                          1);                       // 常规文本颜色
//
//        // 底部状态栏（使用反色提高可读性）
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//        mvwprintw(content_win, content_y - 1, 1,
//                 "←/→: Switch tabs | Tab %d/%d | Q: Quit", active + 1, tab_count);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//    }
//
//    // 清理子窗口
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
//// 使用示例
//int N_test() {
//    // 初始化 ncurses
//    initscr();
//    cbreak();
//    noecho();
//    keypad(stdscr, TRUE);
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 标签1: 系统信息
//    tabs[0].label = "System";
//    tabs[0].content =
//        "System Information:\n\n"
//        "OS: macOS 14.0 Sonoma\n"
//        "Host: MacBook-Pro.local\n"
//        "Uptime: 2 days, 5:12:43\n"
//        "CPU: Apple M2 Pro (12 cores)\n"
//        "Memory: 32GB Unified\n"
//        "Disk: 1TB SSD (65% free)\n\n"
//        "Last update: 2023-10-20 09:15:00";
//
//    // 标签2: 网络状态
//    tabs[1].label = "Network";
//    tabs[1].content =
//        "Network Status:\n\n"
//        "en0: 192.168.1.25 (up) [1.0 Gbps]\n"
//        "Wi-Fi: 192.168.1.30 (up) [780 Mbps]\n"
//        "Open ports: 22(SSH), 80(HTTP), 443(HTTPS)\n"
//        "Active connections: 8\n\n"
//        "Bandwidth usage:\n"
//        "  In: 12.5 MB/s\n"
//        "  Out: 4.2 MB/s";
//
//    // 标签3: 用户列表
//    tabs[2].label = "Users";
//    tabs[2].content =
//        "Active Users:\n\n"
//        "1. alice (SSH: 192.168.1.10) - Active now\n"
//        "2. bob   (GUI: local console) - Idle\n"
//        "3. charlie (Web: 10.0.0.5) - Active 5m ago\n\n"
//        "Total sessions: 5";
//
//    // 显示模板
//    display_template(main_win,
//                    "MACOS SYSTEM DASHBOARD",
//                    "Press Q to exit | Dark mode optimized",
//                    tabs, 3, 0);
//
//    // 清理
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V2
 */
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 1000
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    // 直接使用终端默认颜色设置
//    if (use_default_colors() != OK) {
//        return true; // 默认假设深色背景
//    }
//
//    // 简单方法：假设支持默认颜色的终端中深色背景更常见
//    return true;
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//
//    // 尝试使用透明背景
//    if (use_default_colors() != OK) {
//        use_default_colors(); // 再次尝试
//    }
//
//    bool dark_bg = is_dark_background();
//
//    // 定义颜色方案
//    if (dark_bg) {
//        // 深色背景方案
//        init_pair(1, COLOR_WHITE, -1);    // 常规文本
//        init_pair(2, COLOR_YELLOW, -1);   // 强调文本
//        init_pair(3, COLOR_CYAN, -1);     // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏反色
//    } else {
//        // 浅色背景方案
//        init_pair(1, COLOR_BLACK, -1);    // 常规文本
//        init_pair(2, COLOR_BLUE, -1);     // 强调文本
//        init_pair(3, COLOR_MAGENTA, -1);  // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_WHITE, COLOR_BLUE); // 状态栏反色
//    }
//}
//
//// 增强的文本绘制函数，支持滚动
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int color_type,
//                         int *scroll_offset) {
//    // 确保颜色类型在有效范围内
//    if (color_type < 1 || color_type > 5) color_type = 1;
//
//    // 应用颜色
//    wattron(win, COLOR_PAIR(color_type));
//
//    // 复制文本以便处理
//    char *text_copy = strdup(text);
//    if (!text_copy) return;
//
//    // 分割文本为行
//    char *lines[MAX_LINES];
//    int line_count = 0;
//    char *line = strtok(text_copy, "\n");
//
//    while (line && line_count < MAX_LINES) {
//        lines[line_count++] = line;
//        line = strtok(NULL, "\n");
//    }
//
//    // 计算物理行数（考虑自动换行）
//    int physical_lines = 0;
//    int line_physical_counts[MAX_LINES] = {0};
//
//    for (int i = 0; i < line_count; i++) {
//        int len = strlen(lines[i]);
//        int line_phys = 0;
//
//        for (int pos = 0; pos < len; pos += width) {
//            int chunk = len - pos;
//            if (chunk > width) chunk = width;
//            line_phys++;
//        }
//
//        line_physical_counts[i] = line_phys;
//        physical_lines += line_phys;
//    }
//
//    // 确保滚动位置在合理范围内
//    int max_scroll = physical_lines - height;
//    if (max_scroll < 0) max_scroll = 0;
//    if (*scroll_offset > max_scroll) *scroll_offset = max_scroll;
//    if (*scroll_offset < 0) *scroll_offset = 0;
//
//    // 绘制可见内容
//    int current_y = start_y;
//    int current_line = 0;
//    int current_phys = 0;
//    int skip_count = *scroll_offset;
//
//    while (current_line < line_count && current_y < start_y + height) {
//        char *current_text = lines[current_line];
//        int len = strlen(current_text);
//        int line_phys = line_physical_counts[current_line];
//
//        // 跳过当前行之前的物理行
//        if (skip_count >= line_phys) {
//            skip_count -= line_phys;
//            current_line++;
//            continue;
//        }
//
//        // 处理当前行
//        int start_pos = 0;
//        int phys_count = 0;
//
//        while (start_pos < len && current_y < start_y + height) {
//            // 跳过不可见的物理行
//            if (skip_count > 0) {
//                skip_count--;
//                start_pos += width;
//                phys_count++;
//                continue;
//            }
//
//            // 计算当前行可显示的长度
//            int chunk = len - start_pos;
//            if (chunk > width) chunk = width;
//
//            // 绘制文本块
//            mvwaddnstr(win, current_y, start_x, current_text + start_pos, chunk);
//
//            // 更新位置
//            start_pos += chunk;
//            current_y++;
//            phys_count++;
//        }
//
//        current_line++;
//    }
//
//    // 恢复颜色
//    wattroff(win, COLOR_PAIR(color_type));
//    free(text_copy);
//
//    // 添加滚动条指示器（如果内容超过高度）
//    if (physical_lines > height) {
//        float ratio = (float)*scroll_offset / max_scroll;
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        // 确保滚动条位置在可见范围内
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条
//        wattron(win, COLOR_PAIR(2) | A_BOLD);
//        mvwaddch(win, scrollbar_pos, start_x + width - 1, ACS_CKBOARD);
//        wattroff(win, COLOR_PAIR(2) | A_BOLD);
//    }
//}
//
//typedef struct {
//    const char *label;    // 标签文本
//    const char *content;  // 内容文本（包含换行符）
//    int scroll_offset;    // 滚动位置
//} Tab;
//
//// 显示模板函数（支持滚动）
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active) {
//    // 获取父窗口尺寸
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    // 初始化颜色
//    init_adaptive_colors();
//
//    keypad(content_win, TRUE);
//    curs_set(0);  // 隐藏光标
//
//    int ch;
//    while ((ch = wgetch(content_win))) {
//        // ESC 或 'q' 退出
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            // 切换到新标签时重置滚动位置
//            tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            // 切换到新标签时重置滚动位置
//            tabs[active].scroll_offset = 0;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].scroll_offset > 0) {
//                tabs[active].scroll_offset--;
//            }
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].scroll_offset++;
//        }
//        if (ch == KEY_PPAGE) { // Page Up
//            tabs[active].scroll_offset -= 5;
//            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_NPAGE) { // Page Down
//            tabs[active].scroll_offset += 5;
//        }
//
//        // --- 绘制标题区 ---
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//        mvwprintw(title_win, 0, (max_x - strlen(title)) / 2, " %s ", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        // 副标题
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // --- 绘制标签栏 ---
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                waddch(tab_win, ' ');
//                waddch(tab_win, ACS_RARROW);
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                waddch(tab_win, ' ');
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                waddch(tab_win, ACS_LARROW);
//                waddch(tab_win, ' ');
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                waddch(tab_win, ' ');
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += strlen(tabs[i].label) + 5;
//        }
//        wrefresh(tab_win);
//
//        // --- 绘制内容区 ---
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        // 获取内容区尺寸
//        int content_y, content_x;
//        getmaxyx(content_win, content_y, content_x);
//
//        // 使用增强的文本绘制函数显示内容
//        draw_scrollable_text(content_win,
//                           1, 1,                     // 起始位置
//                           content_y - 2,             // 可用高度
//                           content_x - 2,             // 可用宽度
//                           tabs[active].content,      // 内容文本
//                           1,                         // 常规文本颜色
//                           &tabs[active].scroll_offset); // 滚动位置
//
//        // 底部状态栏（使用反色提高可读性）
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//        mvwprintw(content_win, content_y - 1, 1,
//                 "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                 active + 1, tab_count);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//    }
//
//    // 清理子窗口
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
//// 生成长文本示例
//char* generate_long_text() {
//    static char buffer[4096];
//    buffer[0] = '\0';
//
//    strcat(buffer, "Detailed System Information\n\n");
//    strcat(buffer, "Operating System: macOS 14.0 Sonoma\n");
//    strcat(buffer, "Kernel Version: Darwin 23.0.0\n");
//    strcat(buffer, "Boot Volume: Macintosh HD\n");
//    strcat(buffer, "Boot Mode: Normal\n");
//    strcat(buffer, "Secure Virtual Memory: Enabled\n");
//    strcat(buffer, "System Integrity Protection: Enabled\n\n");
//
//    strcat(buffer, "Hardware Overview:\n");
//    strcat(buffer, "  Model Name: MacBook Pro\n");
//    strcat(buffer, "  Model Identifier: Mac14,10\n");
//    strcat(buffer, "  Chip: Apple M2 Pro\n");
//    strcat(buffer, "  Total Number of Cores: 12 (8 performance and 4 efficiency)\n");
//    strcat(buffer, "  Memory: 32 GB\n");
//    strcat(buffer, "  System Firmware Version: 10151.41.9\n");
//    strcat(buffer, "  OS Loader Version: 10151.41.9\n\n");
//
//    strcat(buffer, "Storage:\n");
//    strcat(buffer, "  APPLE SSD AP1024N: 1 TB\n");
//    strcat(buffer, "  Capacity: 1 TB (999.35 GB formatted)\n");
//    strcat(buffer, "  Available: 654.21 GB\n");
//    strcat(buffer, "  Mount Point: /\n");
//    strcat(buffer, "  File System: APFS\n\n");
//
//    strcat(buffer, "Network:\n");
//    strcat(buffer, "  Wi-Fi:\n");
//    strcat(buffer, "    Interface: en0\n");
//    strcat(buffer, "    Hardware: Wi-Fi\n");
//    strcat(buffer, "    MAC Address: ac:de:48:00:11:22\n");
//    strcat(buffer, "    IPv4 Address: 192.168.1.25\n");
//    strcat(buffer, "    IPv6 Address: fe80::aede:48ff:fe00:1122\n");
//    strcat(buffer, "    Connected: Yes\n");
//    strcat(buffer, "    Signal: -52 dBm\n");
//    strcat(buffer, "    Channel: 149\n");
//    strcat(buffer, "    Transmission Rate: 780 Mbps\n\n");
//
//    strcat(buffer, "  Ethernet:\n");
//    strcat(buffer, "    Interface: en3\n");
//    strcat(buffer, "    Hardware: Ethernet\n");
//    strcat(buffer, "    MAC Address: ac:de:48:00:33:44\n");
//    strcat(buffer, "    IPv4 Address: 192.168.1.26\n");
//    strcat(buffer, "    IPv6 Address: fe80::aede:48ff:fe00:3344\n");
//    strcat(buffer, "    Connected: Yes\n");
//    strcat(buffer, "    Link Speed: 1 Gbps\n\n");
//
//    strcat(buffer, "System Software:\n");
//    strcat(buffer, "  System Version: macOS 14.0 (23A344)\n");
//    strcat(buffer, "  Kernel Version: Darwin 23.0.0\n");
//    strcat(buffer, "  Boot Volume: Macintosh HD\n");
//    strcat(buffer, "  Boot Mode: Normal\n");
//    strcat(buffer, "  Secure Virtual Memory: Enabled\n");
//    strcat(buffer, "  System Integrity Protection: Enabled\n\n");
//
//    strcat(buffer, "Time since boot: 2 days, 5 hours, 12 minutes\n");
//
//    return buffer;
//}
//
//// 使用示例
//int N_test() {
//    // 初始化 ncurses
//    initscr();
//    cbreak();
//    noecho();
//    keypad(stdscr, TRUE);
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 标签1: 系统信息
//    tabs[0].label = "System";
//    tabs[0].content = generate_long_text(); // 使用长文本
//    tabs[0].scroll_offset = 0;
//
//    // 标签2: 网络状态
//    tabs[1].label = "Network";
//    tabs[1].content =
//        "Network Status:\n\n"
//        "en0: 192.168.1.25 (up) [1.0 Gbps]\n"
//        "  IPv4: 192.168.1.25\n"
//        "  IPv6: fe80::aede:48ff:fe00:1122\n"
//        "  MAC: ac:de:48:00:11:22\n"
//        "  Signal: -52 dBm\n\n"
//        "en3: 192.168.1.26 (up) [1.0 Gbps]\n"
//        "  IPv4: 192.168.1.26\n"
//        "  IPv6: fe80::aede:48ff:fe00:3344\n"
//        "  MAC: ac:de:48:00:33:44\n\n"
//        "Active Connections:\n"
//        "  192.168.1.25:443 -> 104.16.123.96:443 (HTTPS)\n"
//        "  192.168.1.25:5223 -> 17.57.144.22:5223 (iMessage)\n"
//        "  192.168.1.26:548 -> 192.168.1.100:548 (AFP)\n\n"
//        "Bandwidth Usage (last 5 min):\n"
//        "  en0: In: 1.2 MB/s, Out: 0.4 MB/s\n"
//        "  en3: In: 4.8 MB/s, Out: 0.2 MB/s";
//    tabs[1].scroll_offset = 0;
//
//    // 标签3: 用户列表
//    tabs[2].label = "Users";
//    tabs[2].content =
//        "Active Users:\n\n"
//        "1. alice (SSH: 192.168.1.10)\n"
//        "   Login time: 2023-10-20 09:15:32\n"
//        "   Session ID: 3A7B\n"
//        "   Process: sshd\n"
//        "   Activity: High\n\n"
//        "2. bob (GUI: console)\n"
//        "   Login time: 2023-10-20 08:30:15\n"
//        "   Session ID: Console\n"
//        "   Process: WindowServer\n"
//        "   Activity: Idle\n\n"
//        "3. charlie (VNC: 10.0.0.5)\n"
//        "   Login time: 2023-10-20 10:05:47\n"
//        "   Session ID: 8C2D\n"
//        "   Process: AppleVNCServer\n"
//        "   Activity: Medium\n\n"
//        "4. diana (API: 172.16.0.8)\n"
//        "   Login time: 2023-10-20 07:45:22\n"
//        "   Session ID: API-9F1A\n"
//        "   Process: apid\n"
//        "   Activity: Low\n\n"
//        "Total sessions: 8";
//    tabs[2].scroll_offset = 0;
//
//    // 显示模板
//    display_template(main_win,
//                    "MACOS SYSTEM MONITOR",
//                    "Press ↑/↓ to scroll, ←/→ to switch tabs, Q to quit",
//                    tabs, 3, 0);
//
//    // 清理
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V3 utf-8
 */
//#define _XOPEN_SOURCE_EXTENDED 1 // 启用宽字符支持
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 1000
//
//// 设置 UTF-8 支持
//void init_utf8() {
//    // 设置区域环境以支持 UTF-8
//    setlocale(LC_ALL, "");
//
//    // 初始化 ncurses
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 检查终端是否支持颜色和宽字符
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    // 直接使用终端默认颜色设置
//    if (use_default_colors() != OK) {
//        return true; // 默认假设深色背景
//    }
//    return true;
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//
//    // 尝试使用透明背景
//    if (use_default_colors() != OK) {
//        use_default_colors();
//    }
//
//    bool dark_bg = is_dark_background();
//
//    // 定义颜色方案
//    if (dark_bg) {
//        // 深色背景方案
//        init_pair(1, COLOR_WHITE, -1);    // 常规文本
//        init_pair(2, COLOR_YELLOW, -1);   // 强调文本
//        init_pair(3, COLOR_CYAN, -1);     // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏反色
//    } else {
//        // 浅色背景方案
//        init_pair(1, COLOR_BLACK, -1);    // 常规文本
//        init_pair(2, COLOR_BLUE, -1);     // 强调文本
//        init_pair(3, COLOR_MAGENTA, -1);  // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_WHITE, COLOR_BLUE); // 状态栏反色
//    }
//}
//
//// 计算字符串的显示宽度（兼容窄字符和宽字符）
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    #ifdef NCURSES_WIDECHAR
//    // 宽字符版本
//    wchar_t wbuf[1024];
//    if (mbstowcs(wbuf, str, sizeof(wbuf)/sizeof(wbuf[0]) == (size_t)-1)) {
//        return strlen(str); // 转换失败，回退到字节计数
//    }
//
//    int width = 0;
//    for (wchar_t *p = wbuf; *p; p++) {
//        int w = wcwidth(*p);
//        if (w > 0) width += w;
//        else width += 1; // 控制字符或无效字符
//    }
//    return width;
//    #else
//    // 窄字符版本
//    return strlen(str);
//    #endif
//}
//
//// 增强的文本绘制函数，支持滚动和 UTF-8
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int color_type,
//                         int *scroll_offset) {
//    // 确保颜色类型在有效范围内
//    if (color_type < 1 || color_type > 5) color_type = 1;
//
//    // 应用颜色
//    wattron(win, COLOR_PAIR(color_type));
//
//    // 复制文本以便处理
//    char *text_copy = strdup(text);
//    if (!text_copy) return;
//
//    // 分割文本为行
//    char *lines[MAX_LINES];
//    int line_count = 0;
//    char *line = strtok(text_copy, "\n");
//
//    while (line && line_count < MAX_LINES) {
//        lines[line_count] = line;
//        line_count++;
//        line = strtok(NULL, "\n");
//    }
//
//    // 计算物理行数（考虑自动换行）
//    int physical_lines = 0;
//    int line_physical_counts[MAX_LINES] = {0};
//
//    for (int i = 0; i < line_count; i++) {
//        int len = display_width(lines[i]);
//        int line_phys = (len + width - 1) / width; // 向上取整
//        if (line_phys == 0) line_phys = 1; // 空行
//
//        line_physical_counts[i] = line_phys;
//        physical_lines += line_phys;
//    }
//
//    // 确保滚动位置在合理范围内
//    int max_scroll = physical_lines - height;
//    if (max_scroll < 0) max_scroll = 0;
//    if (*scroll_offset > max_scroll) *scroll_offset = max_scroll;
//    if (*scroll_offset < 0) *scroll_offset = 0;
//
//    // 绘制可见内容
//    int current_y = start_y;
//    int current_line = 0;
//    int skip_count = *scroll_offset;
//
//    while (current_line < line_count && current_y < start_y + height) {
//        char *current_text = lines[current_line];
//        int line_phys = line_physical_counts[current_line];
//
//        // 跳过当前行之前的物理行
//        if (skip_count >= line_phys) {
//            skip_count -= line_phys;
//            current_line++;
//            continue;
//        }
//
//        // 处理当前行
//        int pos = 0;
//        int phys_count = 0;
//        int current_x = start_x;
//
//        while (current_text[pos] && current_y < start_y + height) {
//            // 计算当前块的长度
//            int chunk_len = 0;
//            int display_len = 0;
//            char *p = current_text + pos;
//
//            while (*p && display_len < width) {
//                #ifdef NCURSES_WIDECHAR
//                // 宽字符处理
//                wchar_t wc;
//                int bytes = mbtowc(&wc, p, MB_CUR_MAX);
//                if (bytes <= 0) {
//                    bytes = 1; // 无效序列，跳过一个字节
//                    display_len++;
//                } else {
//                    int w = wcwidth(wc);
//                    if (w > 0 && display_len + w > width) break;
//                    if (w > 0) display_len += w;
//                    else display_len++; // 控制字符
//                }
//                chunk_len += bytes;
//                p += bytes;
//                #else
//                // 窄字符处理
//                chunk_len++;
//                display_len++;
//                p++;
//                #endif
//            }
//
//            // 跳过不可见的物理行
//            if (skip_count > 0) {
//                skip_count--;
//                pos += chunk_len;
//                phys_count++;
//                continue;
//            }
//
//            // 绘制文本块
//            mvwaddnstr(win, current_y, current_x, current_text + pos, chunk_len);
//
//            // 更新位置
//            pos += chunk_len;
//            current_y++;
//            phys_count++;
//            current_x = start_x; // 换行后重置列位置
//        }
//
//        current_line++;
//    }
//
//    // 恢复颜色
//    wattroff(win, COLOR_PAIR(color_type));
//    free(text_copy);
//
//    // 添加滚动条指示器（如果内容超过高度）
//    if (physical_lines > height) {
//        float ratio = (float)*scroll_offset / max_scroll;
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        // 确保滚动条位置在可见范围内
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条
//        wattron(win, COLOR_PAIR(2) | A_BOLD);
//        mvwaddch(win, scrollbar_pos, start_x + width, ACS_CKBOARD);
//        wattroff(win, COLOR_PAIR(2) | A_BOLD);
//    }
//}
//
//typedef struct {
//    const char *label;    // 标签文本
//    const char *content;  // 内容文本
//    int scroll_offset;    // 滚动位置
//} Tab;
//
//// 显示模板函数（兼容窄字符和宽字符）
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active) {
//    // 获取父窗口尺寸
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    // 初始化颜色
//    init_adaptive_colors();
//
//    keypad(content_win, TRUE);
//    curs_set(0);  // 隐藏光标
//
//    int ch;
//    while ((ch = wgetch(content_win))) {
//        // ESC 或 'q' 退出
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].scroll_offset = 0;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].scroll_offset > 0) {
//                tabs[active].scroll_offset--;
//            }
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].scroll_offset++;
//        }
//        if (ch == KEY_PPAGE) { // Page Up
//            tabs[active].scroll_offset -= 5;
//            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_NPAGE) { // Page Down
//            tabs[active].scroll_offset += 5;
//        }
//
//        // --- 绘制标题区 ---
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        // 计算标题居中位置
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        // 副标题
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // --- 绘制标签栏 ---
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // --- 绘制内容区 ---
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        // 获取内容区尺寸
//        int content_y, content_x;
//        getmaxyx(content_win, content_y, content_x);
//
//        // 使用增强的文本绘制函数显示内容
//        draw_scrollable_text(content_win,
//                           1, 1,                     // 起始位置
//                           content_y - 2,             // 可用高度
//                           content_x - 2,             // 可用宽度
//                           tabs[active].content,      // 内容文本
//                           1,                         // 常规文本颜色
//                           &tabs[active].scroll_offset); // 滚动位置
//
//        // 底部状态栏（使用反色提高可读性）
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        char status[100];
//        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//
//        mvwprintw(content_win, content_y - 1, 1, "%s", status);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//    }
//
//    // 清理子窗口
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
//// 生成长文本示例（带中文字符）
//const char* generate_chinese_text() {
//    static char buffer[4096];
//    // UTF-8 编码的中文文本
//    snprintf(buffer, sizeof(buffer),
//        "系统信息\n\n"
//        "操作系统: macOS 14.0 索诺玛\n"
//        "内核版本: Darwin 23.0.0\n"
//        "启动磁盘: Macintosh HD\n"
//        "启动模式: 正常\n"
//        "安全虚拟内存: 已启用\n"
//        "系统完整性保护: 已启用\n\n"
//        "硬件概览:\n"
//        "  型号名称: MacBook Pro\n"
//        "  型号标识符: Mac14,10\n"
//        "  芯片: Apple M2 Pro\n"
//        "  核心总数: 12 (8个性能核心和4个能效核心)\n"
//        "  内存: 32 GB\n"
//        "  系统固件版本: 10151.41.9\n"
//        "  OS 加载器版本: 10151.41.9\n\n"
//        "存储:\n"
//        "  APPLE SSD AP1024N: 1 TB\n"
//        "  容量: 1 TB (999.35 GB 已格式化)\n"
//        "  可用空间: 654.21 GB\n"
//        "  挂载点: /\n"
//        "  文件系统: APFS\n\n"
//        "网络:\n"
//        "  Wi-Fi:\n"
//        "    接口: en0\n"
//        "    硬件: Wi-Fi\n"
//        "    MAC 地址: ac:de:48:00:11:22\n"
//        "    IPv4 地址: 192.168.1.25\n"
//        "    IPv6 地址: fe80::aede:48ff:fe00:1122\n"
//        "    已连接: 是\n"
//        "    信号强度: -52 dBm\n"
//        "    信道: 149\n"
//        "    传输速率: 780 Mbps\n\n"
//        "  以太网:\n"
//        "    接口: en3\n"
//        "    硬件: 以太网\n"
//        "    MAC 地址: ac:de:48:00:33:44\n"
//        "    IPv4 地址: 192.168.1.26\n"
//        "    IPv6 地址: fe80::aede:48ff:fe00:3344\n"
//        "    已连接: 是\n"
//        "    链接速度: 1 Gbps\n\n"
//        "启动后时间: 2 天, 5 小时, 12 分钟");
//
//    return buffer;
//}
//
//// 主函数
//int N_test() {
//    // 初始化 UTF-8 支持
//    init_utf8();
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据（中文）
//    Tab tabs[3];
//
//    // 标签1: 系统信息
//    tabs[0].label = "系统信息";
//    tabs[0].content = generate_chinese_text();
//    tabs[0].scroll_offset = 0;
//
//    // 标签2: 网络状态
//    tabs[1].label = "网络状态";
//    tabs[1].content =
//        "网络状态\n\n"
//        "en0: 192.168.1.25 (已连接) [1.0 Gbps]\n"
//        "  IPv4: 192.168.1.25\n"
//        "  IPv6: fe80::aede:48ff:fe00:1122\n"
//        "  MAC: ac:de:48:00:11:22\n"
//        "  信号强度: -52 dBm\n\n"
//        "en3: 192.168.1.26 (已连接) [1.0 Gbps]\n"
//        "  IPv4: 192.168.1.26\n"
//        "  IPv6: fe80::aede:48ff:fe00:3344\n"
//        "  MAC: ac:de:48:00:33:44\n\n"
//        "活动连接:\n"
//        "  192.168.1.25:443 → 104.16.123.96:443 (HTTPS)\n"
//        "  192.168.1.25:5223 → 17.57.144.22:5223 (iMessage)\n"
//        "  192.168.1.26:548 → 192.168.1.100:548 (AFP)\n\n"
//        "带宽使用 (最近5分钟):\n"
//        "  en0: 接收: 1.2 MB/s, 发送: 0.4 MB/s\n"
//        "  en3: 接收: 4.8 MB/s, 发送: 0.2 MB/s";
//    tabs[1].scroll_offset = 0;
//
//    // 标签3: 用户列表
//    tabs[2].label = "用户列表";
//    tabs[2].content =
//        "活动用户\n\n"
//        "1. 张三 (SSH: 192.168.1.10)\n"
//        "   登录时间: 2023-10-20 09:15:32\n"
//        "   会话 ID: 3A7B\n"
//        "   进程: sshd\n"
//        "   活动: 高\n\n"
//        "2. 李四 (GUI: 控制台)\n"
//        "   登录时间: 2023-10-20 08:30:15\n"
//        "   会话 ID: Console\n"
//        "   进程: WindowServer\n"
//        "   活动: 空闲\n\n"
//        "3. 王五 (VNC: 10.0.0.5)\n"
//        "   登录时间: 2023-10-20 10:05:47\n"
//        "   会话 ID: 8C2D\n"
//        "   进程: AppleVNCServer\n"
//        "   活动: 中\n\n"
//        "4. 赵六 (API: 172.16.0.8)\n"
//        "   登录时间: 2023-10-20 07:45:22\n"
//        "   会话 ID: API-9F1A\n"
//        "   进程: apid\n"
//        "   活动: 低\n\n"
//        "会话总数: 8";
//    tabs[2].scroll_offset = 0;
//
//    // 显示模板
//    display_template(main_win,
//                    "macOS 系统监控仪表板",
//                    "使用方向键切换标签和滚动内容，按 Q 退出",
//                    tabs, 3, 0);
//
//    // 清理
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V4
 */
//#define _XOPEN_SOURCE_EXTENDED 1 // 启用宽字符支持
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 1000
//
//// 设置 UTF-8 支持
//void init_utf8() {
//    // 设置区域环境以支持 UTF-8
//    setlocale(LC_ALL, "");
//
//    // 初始化 ncurses
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(BUTTON1_CLICKED | BUTTON3_CLICKED | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);  // 禁用双击检测
//
//    // 检查终端是否支持颜色和宽字符
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    // 直接使用终端默认颜色设置
//    if (use_default_colors() != OK) {
//        return true; // 默认假设深色背景
//    }
//    return true;
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//
//    // 尝试使用透明背景
//    if (use_default_colors() != OK) {
//        use_default_colors();
//    }
//
//    bool dark_bg = is_dark_background();
//
//    // 定义颜色方案
//    if (dark_bg) {
//        // 深色背景方案
//        init_pair(1, COLOR_WHITE, -1);    // 常规文本
//        init_pair(2, COLOR_YELLOW, -1);   // 强调文本
//        init_pair(3, COLOR_CYAN, -1);     // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏反色
//    } else {
//        // 浅色背景方案
//        init_pair(1, COLOR_BLACK, -1);    // 常规文本
//        init_pair(2, COLOR_BLUE, -1);     // 强调文本
//        init_pair(3, COLOR_MAGENTA, -1);  // 标题
//        init_pair(4, COLOR_GREEN, -1);    // 成功状态
//        init_pair(5, COLOR_RED, -1);      // 错误状态
//        init_pair(6, COLOR_WHITE, COLOR_BLUE); // 状态栏反色
//    }
//}
//
//// 计算字符串的显示宽度（兼容窄字符和宽字符）
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    #ifdef NCURSES_WIDECHAR
//    // 宽字符版本
//    wchar_t wbuf[1024];
//    if (mbstowcs(wbuf, str, sizeof(wbuf)/sizeof(wbuf[0]) == (size_t)-1)) {
//        return strlen(str); // 转换失败，回退到字节计数
//    }
//
//    int width = 0;
//    for (wchar_t *p = wbuf; *p; p++) {
//        int w = wcwidth(*p);
//        if (w > 0) width += w;
//        else width += 1; // 控制字符或无效字符
//    }
//    return width;
//    #else
//    // 窄字符版本
//    return strlen(str);
//    #endif
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(SRes *sres, wchar_t *text, int length) {
//    if (!sres || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = sres->trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]); // 转换为小写比较
//        int found = 0;
//
//        // 在子节点中查找
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                // 更新最长匹配
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 根据词语获取颜色
//int get_word_color(SRes *sres, wchar_t *word) {
//    if (!sres || !word) return 1;
//
//    // 转换为小写用于查找
//    wchar_t lower_word[MAX_WORD_LEN];
//    wcscpy(lower_word, word);
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = sres->trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == word[i]) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//
//    wcstombs(w, lower_word, MAX_WORD_LEN);
//
//    if(strcmp(w, "the")==0){
//        return 2;
//    }
////
////    // 获取词信息
////    if (current->is_end && current->word_index >= 0 &&
////        current->word_index < sres->word_count) {
////        int freq = sres->dictionary[current->word_index].frequency;
////
////        // 根据词频选择颜色
////        if (freq > 1000) return 2; // 高频词 - 黄色
////        if (freq > 500)  return 3; // 中高频词 - 青色
////        if (freq > 100)  return 4; // 中频词 - 绿色
////        return 5;                 // 低频词 - 红色
////    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int default_color,
//                         int *scroll_offset, SRes *sres) {
//    if (!text || !win) return;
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
//    // 计算物理行数（基于分词结果）
//    int physical_lines = 0;
//    int line_physical_counts[MAX_LINES] = {0};
//
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) wlen = 0;
//        wline[wlen] = L'\0';
//
//        int line_width = 0;
//        int line_phys = 1;  // 至少一行
//
//        for (int j = 0; j < wlen; ) {
//            // 跳过空白字符（不参与分词）
//            if (iswspace(wline[j])) {
//                int space_width = wcwidth(wline[j]);
//                if (line_width + space_width > width) {
//                    line_phys++;
//                    line_width = space_width;
//                } else {
//                    line_width += space_width;
//                }
//                j++;
//                continue;
//            }
//
//            // 查找最长匹配
//            int match_len = find_longest_match(sres, wline + j, wlen - j);
//            int word_width = 0;
//
//            if (match_len > 0) {
//                // 计算匹配词的显示宽度（使用原始字符）
//                for (int k = 0; k < match_len; k++) {
//                    word_width += wcwidth(wline[j + k]);
//                }
//            } else {
//                // 处理未匹配字符
//                word_width = wcwidth(wline[j]);
//                match_len = 1;
//            }
//
//            // 检查是否需要换行
//            if (line_width + word_width > width) {
//                line_phys++;
//                line_width = word_width;
//            } else {
//                line_width += word_width;
//            }
//
//            j += match_len;
//        }
//
//        line_physical_counts[i] = line_phys;
//        physical_lines += line_phys;
//    }
//
//    // 滚动边界检查
//    int max_scroll = physical_lines - height;
//    if (max_scroll < 0) max_scroll = 0;
//    if (*scroll_offset > max_scroll) *scroll_offset = max_scroll;
//    if (*scroll_offset < 0) *scroll_offset = 0;
//
//    // 绘制可见内容
//    int current_y = start_y;
//    int skip_count = *scroll_offset;
//
//    for (int i = 0; i < line_count && current_y < start_y + height; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) wlen = 0;
//        wline[wlen] = L'\0';
//
//        int current_x = start_x;
//        int phys_in_line = 0;
//
//        // 跳过不可见的物理行
//        if (skip_count >= line_physical_counts[i]) {
//            skip_count -= line_physical_counts[i];
//            continue;
//        }
//
//        for (int j = 0; j < wlen && current_y < start_y + height; ) {
//            // 跳过空白字符
//            if (iswspace(wline[j])) {
//                wchar_t space_char[2] = {wline[j], L'\0'};
//                int char_width = wcwidth(wline[j]);
//
//                // 检查是否需要换行
//                if (current_x + char_width > start_x + width) {
//                    current_y++;
//                    phys_in_line++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                // 跳过不可见行
//                if (skip_count > 0) {
//                    skip_count--;
//                    j++;
//                    continue;
//                }
//
//                // 绘制空格
//                char mb_char[MB_CUR_MAX];
//                wctomb(mb_char, wline[j]);
//                mvwaddstr(win, current_y, current_x, mb_char);
//                current_x += char_width;
//                j++;
//                continue;
//            }
//
//            // 查找最长匹配
//            int match_len = find_longest_match(sres, wline + j, wlen - j);
//            int word_width = 0;
//
//            // 跳过不可见的物理行
//            if (skip_count > 0) {
//                if (match_len > 0) {
//                    // 计算匹配词的显示宽度
//                    for (int k = 0; k < match_len; k++) {
//                        word_width += wcwidth(wline[j + k]);
//                    }
//                    j += match_len;
//                } else {
//                    word_width = wcwidth(wline[j]);
//                    j++;
//                }
//
//                // 检查是否超出当前行
//                if (current_x + word_width > start_x + width) {
//                    phys_in_line++;
//                    current_x = start_x;
//                    skip_count--;
//                    if (skip_count == 0) break;
//                } else {
//                    current_x += word_width;
//                }
//                continue;
//            }
//
//            // 绘制可见内容
//            if (match_len > 0) {
//                // 绘制匹配词（保留原始大小写）
//                wchar_t word_buf[MAX_WORD_LEN];
//                wcsncpy(word_buf, wline + j, match_len);
//                word_buf[match_len] = L'\0';
//
//                // 计算显示宽度
//                for (int k = 0; k < match_len; k++) {
//                    word_width += wcwidth(wline[j + k]);
//                }
//
//                // 检查是否需要换行
//                if (current_x + word_width > start_x + width) {
//                    current_y++;
//                    phys_in_line++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                // 获取词颜色
//                int color_idx = get_word_color(sres, word_buf);
//
//                // 转换宽字符为多字节并绘制
//                char mb_word[MAX_WORD_LEN * 4];
//                wcstombs(mb_word, word_buf, sizeof(mb_word));
//
//                wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                mvwaddstr(win, current_y, current_x, mb_word);
//                wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//
//                current_x += word_width;
//                j += match_len;
//            } else {
//                // 绘制未匹配字符
//                wchar_t single_char[2] = {wline[j], L'\0'};
//                word_width = wcwidth(wline[j]);
//
//                // 检查是否需要换行
//                if (current_x + word_width > start_x + width) {
//                    current_y++;
//                    phys_in_line++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                // 转换并绘制单个字符
//                char mb_char[MB_CUR_MAX];
//                wctomb(mb_char, wline[j]);
//
//                wattron(win, COLOR_PAIR(default_color));
//                mvwaddstr(win, current_y, current_x, mb_char);
//                wattroff(win, COLOR_PAIR(default_color));
//
//                current_x += word_width;
//                j++;
//            }
//        }
//
//        // 移动到下一逻辑行
//        if (current_y < start_y + height) {
//            current_y++;
//        }
//    }
//
//    wattroff(win, COLOR_PAIR(default_color));
//    free(text_copy);
//
//    // 绘制滚动条（保持不变）
//    if (physical_lines > height) {
//        float ratio = (float)*scroll_offset / max_scroll;
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        wattron(win, COLOR_PAIR(2) | A_BOLD);
//        mvwaddch(win, scrollbar_pos, start_x + width, ACS_CKBOARD);
//        wattroff(win, COLOR_PAIR(2) | A_BOLD);
//    }
//}
//
//typedef struct {
//    const char *label;    // 标签文本
//    const char *content;  // 内容文本
//    int scroll_offset;    // 滚动位置
//} Tab;
//
//// 显示模板函数（兼容窄字符和宽字符）
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active, SRes *sres) {
//    // 获取父窗口尺寸
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    // 初始化颜色
//    init_adaptive_colors();
//
//    keypad(content_win, TRUE);
//    curs_set(0);  // 隐藏光标
//
//    int ch;
//    while ((ch = wgetch(content_win))) {
//        // ESC 或 'q' 退出
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].scroll_offset = 0;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].scroll_offset > 0) {
//                tabs[active].scroll_offset--;
//            }
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].scroll_offset++;
//        }
//        if (ch == KEY_PPAGE) { // Page Up
//            tabs[active].scroll_offset -= 5;
//            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
//        }
//        if (ch == KEY_NPAGE) { // Page Down
//            tabs[active].scroll_offset += 5;
//        }
//
//        // --- 绘制标题区 ---
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        // 计算标题居中位置
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        // 副标题
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // --- 绘制标签栏 ---
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // --- 绘制内容区 ---
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        // 获取内容区尺寸
//        int content_y, content_x;
//        getmaxyx(content_win, content_y, content_x);
//
//        // 使用增强的文本绘制函数显示内容
//        draw_scrollable_text(content_win,
//                               1, 1,                     // 起始位置
//                               content_y - 2,             // 可用高度
//                               content_x - 2,             // 可用宽度
//                               tabs[active].content,      // 内容文本
//                               1,                         // 常规文本颜色
//                               &tabs[active].scroll_offset, // 滚动位置
//                               sres);                     // Trie树和词典数据
//
//        // 底部状态栏（使用反色提高可读性）
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        char status[100];
//        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//
//        mvwprintw(content_win, content_y - 1, 1, "%s", status);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//    }
//
//    // 清理子窗口
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
////// 生成长文本示例（带中文字符）
////const char* generate_chinese_text() {
////    static char buffer[4096];
////    // UTF-8 编码的中文文本
////    snprintf(buffer, sizeof(buffer),
////        "系统信息\n\n"
////        "操作系统: macOS 14.0 索诺玛\n"
////        "内核版本: Darwin 23.0.0\n"
////        "启动磁盘: Macintosh HD\n"
////        "启动模式: 正常\n"
////        "安全虚拟内存: 已启用\n"
////        "系统完整性保护: 已启用\n\n"
////        "硬件概览:\n"
////        "  型号名称: MacBook Pro\n"
////        "  型号标识符: Mac14,10\n"
////        "  芯片: Apple M2 Pro\n"
////        "  核心总数: 12 (8个性能核心和4个能效核心)\n"
////        "  内存: 32 GB\n"
////        "  系统固件版本: 10151.41.9\n"
////        "  OS 加载器版本: 10151.41.9\n\n"
////        "存储:\n"
////        "  APPLE SSD AP1024N: 1 TB\n"
////        "  容量: 1 TB (999.35 GB 已格式化)\n"
////        "  可用空间: 654.21 GB\n"
////        "  挂载点: /\n"
////        "  文件系统: APFS\n\n"
////        "网络:\n"
////        "  Wi-Fi:\n"
////        "    接口: en0\n"
////        "    硬件: Wi-Fi\n"
////        "    MAC 地址: ac:de:48:00:11:22\n"
////        "    IPv4 地址: 192.168.1.25\n"
////        "    IPv6 地址: fe80::aede:48ff:fe00:1122\n"
////        "    已连接: 是\n"
////        "    信号强度: -52 dBm\n"
////        "    信道: 149\n"
////        "    传输速率: 780 Mbps\n\n"
////        "  以太网:\n"
////        "    接口: en3\n"
////        "    硬件: 以太网\n"
////        "    MAC 地址: ac:de:48:00:33:44\n"
////        "    IPv4 地址: 192.168.1.26\n"
////        "    IPv6 地址: fe80::aede:48ff:fe00:3344\n"
////        "    已连接: 是\n"
////        "    链接速度: 1 Gbps\n\n"
////        "启动后时间: 2 天, 5 小时, 12 分钟");
////
////    return buffer;
////}
//
//// 主函数
//int N_test(SRes *s) {
//    // 初始化 UTF-8 支持
//    init_utf8();
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据（中文）
//    Tab tabs[3];
//
//    // 标签1: 系统信息
//    tabs[0].label = "系统信息";
////    tabs[0].content = generate_chinese_text();
//    tabs[0].content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
//    tabs[0].scroll_offset = 0;
//
//    // 标签2: 网络状态
//    tabs[1].label = "网络状态";
//    tabs[1].content =
//        "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//    tabs[1].scroll_offset = 0;
//
//    // 标签3: 用户列表
//    tabs[2].label = "用户列表";
//    tabs[2].content =
//        "I once broke the oath to be silent and never will do so again!";
//    tabs[2].scroll_offset = 0;
//
//    // 显示模板
//    display_template(main_win,
//                    "macOS 系统监控仪表板",
//                    "使用方向键切换标签和滚动内容，按 Q 退出",
//                    tabs, 3, 0, s);
//
//    // 清理
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V5
 */
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 300
//#define MAX_PHYS_LINES 300
//#define MAX_WORDS_N 1000
//
//// 单词位置信息
//typedef struct {
//    int start_y;        // 起始行（窗口坐标）
//    int start_x;        // 起始列（窗口坐标）
//    int width;          // 单词宽度（字符数）
//    wchar_t word[MAX_WORD_LEN];   // 单词内容
//} WordPos;
//
//// 标签结构
//typedef struct {
//    const char *label;
//    const char *content;
//    int scroll_offset;
//    WordPos *word_positions;
//    int word_pos_count;
//    int last_clicked_word;
//} Tab;
//
////// 设置 UTF-8 支持
////void init_utf8() {
////    setlocale(LC_ALL, "");
////    initscr();
////    keypad(stdscr, TRUE);
////    raw();
////    noecho();
////    curs_set(0);
////
////    // 启用鼠标支持
////    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
////    mouseinterval(0);
////    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
////
////    if (!has_colors() || !has_ic() || !has_il()) {
////        endwin();
////        fprintf(stderr, "Your terminal doesn't support required features\n");
////        exit(1);
////    }
////}
//
//// 修改 init_utf8 函数以兼容所有终端
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用基本鼠标支持
//    mousemask(ALL_MOUSE_EVENTS, NULL);
//    mouseinterval(50); // 增加间隔以避免误触
//
//    // 尝试启用扩展鼠标报告（可选）
//    printf("\033[?1003h\n"); // 启用鼠标移动报告
//    fflush(stdout);
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
////// iTerm2 兼容性初始化
////void init_utf8() {
////    setlocale(LC_ALL, "");
////    initscr();
////    keypad(stdscr, TRUE);
////    raw();
////    noecho();
////    curs_set(0);
////
////    // iTerm2 兼容性：启用鼠标支持
////    mousemask(ALL_MOUSE_EVENTS, NULL);
////    mouseinterval(50);
////
////    // iTerm2 兼容性：启用扩展鼠标报告
////    printf("\033[?1003h\n"); // 启用鼠标移动报告
////    printf("\033[?1006h\n"); // 启用SGR扩展鼠标模式
////    fflush(stdout);
////
////    if (!has_colors() || !has_ic() || !has_il()) {
////        endwin();
////        fprintf(stderr, "Your terminal doesn't support required features\n");
////        exit(1);
////    }
////}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//    return true; // 默认深色背景
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        init_pair(1, COLOR_WHITE, -1);
//        init_pair(2, COLOR_YELLOW, -1);
//        init_pair(3, COLOR_CYAN, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_BLACK, COLOR_WHITE);
//    } else {
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//    }
//}
//
//// 计算字符串的显示宽度
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    wchar_t wbuf[1024];
//    size_t len = mbstowcs(wbuf, str, 1023);
//    if (len == (size_t)-1) {
//        return strlen(str);
//    }
//    wbuf[len] = L'\0';
//
//    int width = 0;
//    for (size_t i = 0; i < len; i++) {
//        int w = wcwidth(wbuf[i]);
//        if (w > 0) width += w;
//        else width += 1;
//    }
//    return width;
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(SRes *sres, wchar_t *text, int length) {
//    if (!sres || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = sres->trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]);
//        int found = 0;
//
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 根据词语获取颜色
//int get_word_color(SRes *sres, wchar_t *word) {
//    if (!sres || !word) return 1;
//
//    // 转换为小写用于查找
//    wchar_t lower_word[MAX_WORD_LEN];
//    wcscpy(lower_word, word);
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = sres->trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == word[i]) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//
//    wcstombs(w, lower_word, MAX_WORD_LEN);
//
//    if(strcmp(w, "the")==0){
//        return 2;
//    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int default_color,
//                         int *scroll_offset, SRes *sres, Tab *tab) {
//    if (!text || !win || !tab) return;
//
//    // 保留单词位置信息
//    if (!tab->word_positions) {
//        tab->word_positions = malloc(MAX_WORDS * sizeof(WordPos));
//    }
//    tab->word_pos_count = 0;  // 重置计数器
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
//    // 计算物理行 - 确保单词完整性
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) {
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
//            int match_len = find_longest_match(sres, wline + j, wlen - j);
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
//                // 处理非单词字符
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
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
//                    continue;  // 重新处理当前字符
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
//            int match_len = find_longest_match(sres, wline + j, end_idx - j);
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
//                // 获取词颜色
//                int color_idx = get_word_color(sres, word_buf);
//
//                // 检查是否完全在边界内
//                if (current_x + word_width <= start_x + width) {
//                    // 转换宽字符为多字节并绘制
//                    char mb_word[MAX_WORD_LEN * 4];
//                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
//                    if (converted == (size_t)-1) mb_word[0] = '\0';
//
//                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    mvwaddstr(win, current_y, current_x, mb_word);
//                    wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//
//                    // 记录单词位置信息
//                    if (tab->word_pos_count < MAX_WORDS) {
//                        WordPos *wp = &tab->word_positions[tab->word_pos_count];
//                        wp->start_y = current_y;
//                        wp->start_x = current_x;
//                        wp->width = word_width;
//                        wcsncpy(wp->word, word_buf, match_len);
//                        wp->word[match_len] = L'\0';
//                        tab->word_pos_count++;
//                    }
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
//                        char mb_partial[MAX_WORD_LEN * 4];
//                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
//
//                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                        mvwaddstr(win, current_y, current_x, mb_partial);
//                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//
//                        // 记录单词位置信息（完整单词）
//                        if (tab->word_pos_count < MAX_WORDS) {
//                            WordPos *wp = &tab->word_positions[tab->word_pos_count];
//                            wp->start_y = current_y;
//                            wp->start_x = current_x;
//                            wp->width = drawn_width;
//                            wcsncpy(wp->word, word_buf, match_len); // 记录完整单词
//                            wp->word[match_len] = L'\0';
//                            tab->word_pos_count++;
//                        }
//                    }
//
//                    j += match_len;
//                    break; // 移动到下一行
//                }
//            } else {
//                // 处理非单词字符
//                wchar_t single_char[2] = {wline[j], L'\0'};
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
//
//                // 转换并绘制单个字符
//                char mb_char[MB_CUR_MAX];
//                if (wctomb(mb_char, wline[j]) < 0) mb_char[0] = '?';
//
//                // 检查是否超出边界
//                if (current_x + char_width > start_x + width) {
//                    // 移动到下一行
//                    current_y++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                wattron(win, COLOR_PAIR(default_color));
//                mvwaddch(win, current_y, current_x, mb_char[0]);
//                wattroff(win, COLOR_PAIR(default_color));
//
//                // 不记录非单词字符的位置信息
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
//    // 高亮逻辑 - 只有在有点击时才执行（关键修复）
//    if (tab->last_clicked_word >= 0 && tab->last_clicked_word < tab->word_pos_count) {
//        WordPos *clicked_wp = &tab->word_positions[tab->last_clicked_word];
//
//        // 将点击的单词转换为小写用于比较
//        wchar_t clicked_lower[MAX_WORD_LEN];
//        wcscpy(clicked_lower, clicked_wp->word);
//        for (int i = 0; clicked_lower[i]; i++) {
//            clicked_lower[i] = towlower(clicked_lower[i]);
//        }
//
//        // 高亮所有相同的单词（忽略大小写）
//        for (int i = 0; i < tab->word_pos_count; i++) {
//            WordPos *wp = &tab->word_positions[i];
//
//            // 跳过宽度为0的单词
//            if (wp->width <= 0) continue;
//
//            // 将当前单词转换为小写
//            wchar_t current_lower[MAX_WORD_LEN];
//            wcscpy(current_lower, wp->word);
//            for (int j = 0; current_lower[j]; j++) {
//                current_lower[j] = towlower(current_lower[j]);
//            }
//
//            // 比较小写形式的单词
//            if (wcscmp(current_lower, clicked_lower) == 0) {
//                char mb_word[128];
//                wcstombs(mb_word, wp->word, sizeof(mb_word));
//
//                // 确保在窗口边界内绘制
//                if (wp->start_y >= 0 && wp->start_y < getmaxy(win) &&
//                    wp->start_x >= 0 && wp->start_x < getmaxx(win)) {
//
//                    // 保存原始属性
//                    int attrs = mvwinch(win, wp->start_y, wp->start_x) & A_ATTRIBUTES;
//
//                    wattron(win, COLOR_PAIR(2) | A_REVERSE);
//                    mvwaddnstr(win, wp->start_y, wp->start_x, mb_word, strlen(mb_word));
//
//                    // 恢复原始属性
//                    wattroff(win, COLOR_PAIR(2) | A_REVERSE);
//                    wattron(win, attrs);
//                }
//            }
//        }
//    }
//
//    wattroff(win, COLOR_PAIR(default_color));
//    free(text_copy);
//    free(phys_lines);
//
//    // 绘制滚动条
//    if (total_phys_lines > height) {
//        float ratio = max_scroll > 0 ? (float)*scroll_offset / max_scroll : 0;
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条背景
//        wattron(win, COLOR_PAIR(1));
//        for (int i = start_y; i < start_y + height; i++) {
//            if (start_x + width < getmaxx(win)) {
//                mvwaddch(win, i, start_x + width, ' ');
//            }
//        }
//        wattroff(win, COLOR_PAIR(1));
//
//        // 绘制滚动块
//        if (start_x + width < getmaxx(win)) {
//            wattron(win, COLOR_PAIR(2) | A_REVERSE);
//            mvwaddch(win, scrollbar_pos, start_x + width, ACS_CKBOARD);
//            wattroff(win, COLOR_PAIR(2) | A_REVERSE);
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
////// 显示模板函数（完整修复版）
////void display_template(WINDOW *parent, const char *title, const char *subtitle,
////                     Tab *tabs, int tab_count, int active, SRes *sres) {
////    int max_y, max_x;
////    getmaxyx(parent, max_y, max_x);
////
////    // 创建子窗口
////    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
////    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
////    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
////
////    init_adaptive_colors();
////    keypad(content_win, TRUE);
////    curs_set(0);
////
////    int content_y, content_x;
////    getmaxyx(content_win, content_y, content_x);
////
////    // 初始绘制
////    werase(title_win);
////    werase(tab_win);
////    werase(content_win);
////    wrefresh(title_win);
////    wrefresh(tab_win);
////    wrefresh(content_win);
////
////    int ch;
////    while (1) {
////        // 绘制标题区
////        werase(title_win);
////        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
////        box(title_win, 0, 0);
////
////        int title_len = display_width(title);
////        int title_x = (max_x - title_len) / 2;
////        if (title_x < 1) title_x = 1;
////
////        mvwprintw(title_win, 0, title_x, "%s", title);
////        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
////
////        wattron(title_win, A_DIM | COLOR_PAIR(1));
////        mvwprintw(title_win, 1, 1, "%s", subtitle);
////        wattroff(title_win, A_DIM | COLOR_PAIR(1));
////        wrefresh(title_win);
////
////        // 绘制标签栏
////        werase(tab_win);
////        int x = 2;
////        for (int i = 0; i < tab_count; i++) {
////            if (i == active) {
////                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
////                wprintw(tab_win, "> ");
////            } else {
////                wattron(tab_win, COLOR_PAIR(1));
////                wprintw(tab_win, "  ");
////            }
////
////            wprintw(tab_win, "%s", tabs[i].label);
////
////            if (i == active) {
////                wprintw(tab_win, " <");
////                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
////            } else {
////                wprintw(tab_win, "  ");
////                wattroff(tab_win, COLOR_PAIR(1));
////            }
////
////            x += display_width(tabs[i].label) + 4;
////        }
////        wrefresh(tab_win);
////
////        // 绘制内容区
////        werase(content_win);
////        box(content_win, 0, 0);
////
////        getmaxyx(content_win, content_y, content_x);
////
////        draw_scrollable_text(content_win,
////                           1, 1,
////                           content_y - 2,
////                           content_x - 2,
////                           tabs[active].content,
////                           1,
////                           &tabs[active].scroll_offset,
////                           sres,
////                           &tabs[active]);
////
////        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        char status[100];
////        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
////                active + 1, tab_count);
////
////        mvwprintw(content_win, content_y - 1, 1, "%s", status);
////        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        wrefresh(content_win);
////
////        // 获取输入
////        ch = wgetch(content_win);
////        if (ch == 27 || ch == 'q' || ch == 'Q') break;
////
////        // 处理鼠标事件 - 关键修复：只响应点击事件
////        if (ch == KEY_MOUSE) {
////            MEVENT event;
////            if (getmouse(&event) == OK) {
////                // 转换坐标到内容窗口
////                int win_y = getbegy(content_win);
////                int win_x = getbegx(content_win);
////
////                int y = event.y - win_y;
////                int x = event.x - win_x;
////
////                // 忽略边框点击
////                if (y <= 0 || y >= content_y - 1 || x <= 0 || x >= content_x - 1) {
////                    continue;
////                }
////
////                // 关键修改：只处理点击事件，忽略移动事件
////                if (event.bstate & (BUTTON1_CLICKED | BUTTON3_CLICKED)) {
////                    // 查找点击的单词 - 确保获取最长匹配
////                    int clicked_word = -1;
////                    int longest_match_len = 0;
////                    wchar_t longest_match[MAX_WORD_LEN] = L"";
////
////                    for (int i = 0; i < tabs[active].word_pos_count; i++) {
////                        WordPos *wp = &tabs[active].word_positions[i];
////
////                        // 检查是否在单词区域内
////                        if (y == wp->start_y &&
////                            x >= wp->start_x &&
////                            x < wp->start_x + wp->width) {
////
////                            // 获取当前位置的完整匹配长度
////                            int match_len = wcslen(wp->word);
////
////                            // 选择最长的匹配（trie树中的完整匹配）
////                            if (match_len > longest_match_len) {
////                                clicked_word = i;
////                                longest_match_len = match_len;
////                                wcscpy(longest_match, wp->word);
////                            }
////                        }
////                    }
////
////                    // 处理点击事件
////                    if (clicked_word != -1) {
////                        char mb_word[128];
////                        wcstombs(mb_word, longest_match, sizeof(mb_word));
////
////                        if (event.bstate & BUTTON1_CLICKED) {
////                            // 左键点击 - 设置高亮标记
////                            tabs[active].last_clicked_word = clicked_word;
////
////                            // 立即重绘内容区以显示高亮
////                            werase(content_win);
////                            box(content_win, 0, 0);
////
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "左键点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////                            wrefresh(content_win);
////                        }
////                        else if (event.bstate & BUTTON3_CLICKED) {
////                            // 右键点击 - 显示上下文菜单（不高亮单词）
////                            int menu_y = y;
////                            int menu_x = x;
////
////                            if (menu_y > content_y - 4) menu_y = content_y - 4;
////                            if (menu_x > content_x - 12) menu_x = content_x - 12;
////
////                            WINDOW *menu_win = derwin(content_win, 3, 20, menu_y, menu_x);
////                            wattron(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            box(menu_win, 0, 0);
////                            mvwaddstr(menu_win, 1, 2, "复制");
////                            mvwaddstr(menu_win, 1, 10, "搜索");
////                            wattroff(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(menu_win);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "右键点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(content_win);
////
////                            int menu_ch = wgetch(menu_win);
////                            delwin(menu_win);
////
////                            werase(content_win);
////                            box(content_win, 0, 0);
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            if (menu_ch == 'c' || menu_ch == 'C') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "已复制: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else if (menu_ch == 's' || menu_ch == 'S') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "搜索: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else {
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            }
////
////                            wrefresh(content_win);
////                        }
////                    }
////                }
////            }
////            continue;
////        }
////
////        // 处理标签切换
////        if (ch == KEY_LEFT || ch == 'h') {
////            active = (active - 1 + tab_count) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////        if (ch == KEY_RIGHT || ch == 'l') {
////            active = (active + 1) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////
////        // 处理内容滚动
////        if (ch == KEY_UP || ch == 'k') {
////            if (tabs[active].scroll_offset > 0) {
////                tabs[active].scroll_offset--;
////            }
////            continue;
////        }
////        if (ch == KEY_DOWN || ch == 'j') {
////            tabs[active].scroll_offset++;
////            continue;
////        }
////        if (ch == KEY_PPAGE) {
////            tabs[active].scroll_offset -= (content_y - 2);
////            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
////            continue;
////        }
////        if (ch == KEY_NPAGE) {
////            tabs[active].scroll_offset += (content_y - 2);
////            continue;
////        }
////    }
////
////    delwin(title_win);
////    delwin(tab_win);
////    delwin(content_win);
////}
////// 显示模板函数（macOS触摸板兼容版）
////void display_template(WINDOW *parent, const char *title, const char *subtitle,
////                     Tab *tabs, int tab_count, int active, SRes *sres) {
////    int max_y, max_x;
////    getmaxyx(parent, max_y, max_x);
////
////    // 创建子窗口
////    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
////    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
////    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
////
////    init_adaptive_colors();
////    keypad(content_win, TRUE);
////    curs_set(0);
////
////    int content_y, content_x;
////    getmaxyx(content_win, content_y, content_x);
////
////    // 初始绘制
////    werase(title_win);
////    werase(tab_win);
////    werase(content_win);
////    wrefresh(title_win);
////    wrefresh(tab_win);
////    wrefresh(content_win);
////
////    // macOS触摸板兼容性：设置更宽松的鼠标事件检测
////    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
////    mouseinterval(50); // 增加间隔以避免误触
////
////    int ch;
////    while (1) {
////        // 绘制标题区
////        werase(title_win);
////        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
////        box(title_win, 0, 0);
////
////        int title_len = display_width(title);
////        int title_x = (max_x - title_len) / 2;
////        if (title_x < 1) title_x = 1;
////
////        mvwprintw(title_win, 0, title_x, "%s", title);
////        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
////
////        wattron(title_win, A_DIM | COLOR_PAIR(1));
////        mvwprintw(title_win, 1, 1, "%s", subtitle);
////        wattroff(title_win, A_DIM | COLOR_PAIR(1));
////        wrefresh(title_win);
////
////        // 绘制标签栏
////        werase(tab_win);
////        int x = 2;
////        for (int i = 0; i < tab_count; i++) {
////            if (i == active) {
////                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
////                wprintw(tab_win, "> ");
////            } else {
////                wattron(tab_win, COLOR_PAIR(1));
////                wprintw(tab_win, "  ");
////            }
////
////            wprintw(tab_win, "%s", tabs[i].label);
////
////            if (i == active) {
////                wprintw(tab_win, " <");
////                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
////            } else {
////                wprintw(tab_win, "  ");
////                wattroff(tab_win, COLOR_PAIR(1));
////            }
////
////            x += display_width(tabs[i].label) + 4;
////        }
////        wrefresh(tab_win);
////
////        // 绘制内容区
////        werase(content_win);
////        box(content_win, 0, 0);
////
////        getmaxyx(content_win, content_y, content_x);
////
////        draw_scrollable_text(content_win,
////                           1, 1,
////                           content_y - 2,
////                           content_x - 2,
////                           tabs[active].content,
////                           1,
////                           &tabs[active].scroll_offset,
////                           sres,
////                           &tabs[active]);
////
////        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        char status[100];
////        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
////                active + 1, tab_count);
////
////        mvwprintw(content_win, content_y - 1, 1, "%s", status);
////        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        wrefresh(content_win);
////
////        // 获取输入
////        ch = wgetch(content_win);
////        if (ch == 27 || ch == 'q' || ch == 'Q') break;
////
////        // macOS触摸板兼容性：更强大的鼠标事件处理
////        if (ch == KEY_MOUSE) {
////            MEVENT event;
////            if (getmouse(&event) == OK) {
////                // 转换坐标到内容窗口
////                int win_y = getbegy(content_win);
////                int win_x = getbegx(content_win);
////
////                int y = event.y - win_y;
////                int x = event.x - win_x;
////
////                // macOS触摸板兼容性：调试信息
////                char debug_info[256];
////                snprintf(debug_info, sizeof(debug_info),
////                         "Mouse: (%d,%d) State: %ld (Content: %dx%d)",
////                         x, y, event.bstate, content_x, content_y);
////                mvwaddstr(content_win, 0, 1, debug_info);
////                wrefresh(content_win);
////
////                // 忽略边框点击
////                if (y <= 0 || y >= content_y - 1 || x <= 0 || x >= content_x - 1) {
////                    continue;
////                }
////
////                // macOS触摸板兼容性：检测点击事件
////                int is_click = 0;
////                if (event.bstate & BUTTON1_PRESSED) {
////                    is_click = 1; // 左键按下
////                }
////                else if (event.bstate & BUTTON3_PRESSED) {
////                    is_click = 2; // 右键按下
////                }
////                // 检测触摸板点击（macOS特定）
////                else if (event.bstate & REPORT_MOUSE_POSITION) {
////                    is_click = 1;
////                }
////
////                if (is_click) {
////                    // 查找点击的单词
////                    int clicked_word = -1;
////                    int longest_match_len = 0;
////                    wchar_t longest_match[MAX_WORD_LEN] = L"";
////
////                    for (int i = 0; i < tabs[active].word_pos_count; i++) {
////                        WordPos *wp = &tabs[active].word_positions[i];
////
////                        // 检查是否在单词区域内
////                        if (y == wp->start_y &&
////                            x >= wp->start_x &&
////                            x < wp->start_x + wp->width) {
////
////                            // 获取当前位置的完整匹配长度
////                            int match_len = wcslen(wp->word);
////
////                            // 选择最长的匹配（trie树中的完整匹配）
////                            if (match_len > longest_match_len) {
////                                clicked_word = i;
////                                longest_match_len = match_len;
////                                wcscpy(longest_match, wp->word);
////                            }
////                        }
////                    }
////
////                    // 处理点击事件
////                    if (clicked_word != -1) {
////                        char mb_word[128];
////                        wcstombs(mb_word, longest_match, sizeof(mb_word));
////
////                        if (is_click == 1) { // 左键点击
////                            // 设置高亮标记
////                            tabs[active].last_clicked_word = clicked_word;
////
////                            // 立即重绘内容区以显示高亮
////                            werase(content_win);
////                            box(content_win, 0, 0);
////
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////                            wrefresh(content_win);
////                        }
////                        else if (is_click == 2) { // 右键点击
////                            // 显示上下文菜单
////                            int menu_y = y;
////                            int menu_x = x;
////
////                            if (menu_y > content_y - 4) menu_y = content_y - 4;
////                            if (menu_x > content_x - 12) menu_x = content_x - 12;
////
////                            WINDOW *menu_win = derwin(content_win, 3, 20, menu_y, menu_x);
////                            wattron(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            box(menu_win, 0, 0);
////                            mvwaddstr(menu_win, 1, 2, "复制");
////                            mvwaddstr(menu_win, 1, 10, "搜索");
////                            wattroff(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(menu_win);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "右键点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(content_win);
////
////                            // 等待菜单选择
////                            int menu_ch = wgetch(menu_win);
////                            delwin(menu_win);
////
////                            // 重新绘制内容
////                            werase(content_win);
////                            box(content_win, 0, 0);
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            // 处理菜单选择
////                            if (menu_ch == 'c' || menu_ch == 'C') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "已复制: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else if (menu_ch == 's' || menu_ch == 'S') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "搜索: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else {
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            }
////
////                            wrefresh(content_win);
////                        }
////                    }
////                }
////            }
////            continue;
////        }
////
////        // 处理标签切换
////        if (ch == KEY_LEFT || ch == 'h') {
////            active = (active - 1 + tab_count) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////        if (ch == KEY_RIGHT || ch == 'l') {
////            active = (active + 1) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////
////        // 处理内容滚动
////        if (ch == KEY_UP || ch == 'k') {
////            if (tabs[active].scroll_offset > 0) {
////                tabs[active].scroll_offset--;
////            }
////            continue;
////        }
////        if (ch == KEY_DOWN || ch == 'j') {
////            tabs[active].scroll_offset++;
////            continue;
////        }
////        if (ch == KEY_PPAGE) {
////            tabs[active].scroll_offset -= (content_y - 2);
////            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
////            continue;
////        }
////        if (ch == KEY_NPAGE) {
////            tabs[active].scroll_offset += (content_y - 2);
////            continue;
////        }
////    }
////
////    delwin(title_win);
////    delwin(tab_win);
////    delwin(content_win);
////}
//
//// 显示模板函数（兼容所有终端的最终版）
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active, SRes *sres) {
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    init_adaptive_colors();
//    keypad(content_win, TRUE);
//    curs_set(0);
//
//    int content_y, content_x;
//    getmaxyx(content_win, content_y, content_x);
//
//    // 初始绘制
//    werase(title_win);
//    werase(tab_win);
//    werase(content_win);
//    wrefresh(title_win);
//    wrefresh(tab_win);
//    wrefresh(content_win);
//
//    // 兼容性设置：使用基本鼠标事件
//    mousemask(ALL_MOUSE_EVENTS, NULL);
//    mouseinterval(50); // 增加间隔以避免误触
//
//    int ch;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // 绘制标签栏
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // 绘制内容区
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        getmaxyx(content_win, content_y, content_x);
//
//        draw_scrollable_text(content_win,
//                           1, 1,
//                           content_y - 2,
//                           content_x - 2,
//                           tabs[active].content,
//                           1,
//                           &tabs[active].scroll_offset,
//                           sres,
//                           &tabs[active]);
//
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        char status[100];
//        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//
//        mvwprintw(content_win, content_y - 1, 1, "%s", status);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//
//        // 获取输入
//        ch = wgetch(content_win);
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理鼠标事件
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                // 转换坐标到内容窗口
//                int win_y = getbegy(content_win);
//                int win_x = getbegx(content_win);
//
//                int y = event.y - win_y;
//                int x = event.x - win_x;
//
//                // 调试信息
//                char debug_info[256];
//                snprintf(debug_info, sizeof(debug_info),
//                         "Mouse: (%d,%d) State: %ld (Content: %dx%d)",
//                         x, y, event.bstate, content_x, content_y);
//                mvwaddstr(content_win, 0, 1, debug_info);
//                wrefresh(content_win);
//
//                // 忽略边框点击
//                if (y <= 0 || y >= content_y - 1 || x <= 0 || x >= content_x - 1) {
//                    continue;
//                }
//
//                // 检测点击事件
//                int is_click = 0;
//                if (event.bstate & BUTTON1_PRESSED) {
//                    is_click = 1; // 左键按下
//                }
//                else if (event.bstate & BUTTON3_PRESSED) {
//                    is_click = 2; // 右键按下
//                }
//
//                // 处理滚动事件（兼容所有终端）
//                if (event.bstate & BUTTON4_PRESSED) {
//                    // 向上滚动
//                    if (tabs[active].scroll_offset > 0) {
//                        tabs[active].scroll_offset--;
//                    }
//                    continue;
//                }
//
//                if (is_click) {
//                    // 查找点击的单词
//                    int clicked_word = -1;
//                    int longest_match_len = 0;
//                    wchar_t longest_match[MAX_WORD_LEN] = L"";
//
//                    for (int i = 0; i < tabs[active].word_pos_count; i++) {
//                        WordPos *wp = &tabs[active].word_positions[i];
//
//                        // 检查是否在单词区域内
//                        if (y == wp->start_y &&
//                            x >= wp->start_x &&
//                            x < wp->start_x + wp->width) {
//
//                            // 获取当前位置的完整匹配长度
//                            int match_len = wcslen(wp->word);
//
//                            // 选择最长的匹配（trie树中的完整匹配）
//                            if (match_len > longest_match_len) {
//                                clicked_word = i;
//                                longest_match_len = match_len;
//                                wcscpy(longest_match, wp->word);
//                            }
//                        }
//                    }
//
//                    // 处理点击事件
//                    if (clicked_word != -1) {
//                        char mb_word[128];
//                        wcstombs(mb_word, longest_match, sizeof(mb_word));
//
//                        if (is_click == 1) { // 左键点击
//                            // 设置高亮标记
//                            tabs[active].last_clicked_word = clicked_word;
//
//                            // 立即重绘内容区以显示高亮
//                            werase(content_win);
//                            box(content_win, 0, 0);
//
//                            draw_scrollable_text(content_win,
//                                               1, 1,
//                                               content_y - 2,
//                                               content_x - 2,
//                                               tabs[active].content,
//                                               1,
//                                               &tabs[active].scroll_offset,
//                                               sres,
//                                               &tabs[active]);
//
//                            char status[128];
//                            snprintf(status, sizeof(status), "点击: %s", mb_word);
//                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//                            mvwaddstr(content_win, content_y - 1, 1, status);
//                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//                            wrefresh(content_win);
//                        }
//                        else if (is_click == 2) { // 右键点击
//                            // 显示上下文菜单
//                            int menu_y = y;
//                            int menu_x = x;
//
//                            if (menu_y > content_y - 4) menu_y = content_y - 4;
//                            if (menu_x > content_x - 12) menu_x = content_x - 12;
//
//                            WINDOW *menu_win = derwin(content_win, 3, 20, menu_y, menu_x);
//                            wattron(menu_win, COLOR_PAIR(6) | A_BOLD);
//                            box(menu_win, 0, 0);
//                            mvwaddstr(menu_win, 1, 2, "复制");
//                            mvwaddstr(menu_win, 1, 10, "搜索");
//                            wattroff(menu_win, COLOR_PAIR(6) | A_BOLD);
//                            wrefresh(menu_win);
//
//                            char status[128];
//                            snprintf(status, sizeof(status), "右键点击: %s", mb_word);
//                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//                            mvwaddstr(content_win, content_y - 1, 1, status);
//                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//                            wrefresh(content_win);
//
//                            // 等待菜单选择
//                            int menu_ch = wgetch(menu_win);
//                            delwin(menu_win);
//
//                            // 重新绘制内容
//                            werase(content_win);
//                            box(content_win, 0, 0);
//                            draw_scrollable_text(content_win,
//                                               1, 1,
//                                               content_y - 2,
//                                               content_x - 2,
//                                               tabs[active].content,
//                                               1,
//                                               &tabs[active].scroll_offset,
//                                               sres,
//                                               &tabs[active]);
//
//                            // 处理菜单选择
//                            if (menu_ch == 'c' || menu_ch == 'C') {
//                                char status_msg[128];
//                                snprintf(status_msg, sizeof(status_msg), "已复制: %s", mb_word);
//                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
//                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//                            } else if (menu_ch == 's' || menu_ch == 'S') {
//                                char status_msg[128];
//                                snprintf(status_msg, sizeof(status_msg), "搜索: %s", mb_word);
//                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
//                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//                            } else {
//                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//                                mvwaddstr(content_win, content_y - 1, 1, status);
//                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//                            }
//
//                            wrefresh(content_win);
//                        }
//                    }
//                }
//            }
//            continue;
//        }
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].scroll_offset = 0;
//            tabs[active].last_clicked_word = -1; // 清除高亮状态
//            continue;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].scroll_offset = 0;
//            tabs[active].last_clicked_word = -1; // 清除高亮状态
//            continue;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].scroll_offset > 0) {
//                tabs[active].scroll_offset--;
//            }
//            continue;
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].scroll_offset++;
//            continue;
//        }
//        if (ch == KEY_PPAGE) {
//            tabs[active].scroll_offset -= (content_y - 2);
//            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
//            continue;
//        }
//        if (ch == KEY_NPAGE) {
//            tabs[active].scroll_offset += (content_y - 2);
//            continue;
//        }
//    }
//
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
////// 显示模板函数（iTerm2 完全兼容版）
////void display_template(WINDOW *parent, const char *title, const char *subtitle,
////                     Tab *tabs, int tab_count, int active, SRes *sres) {
////    int max_y, max_x;
////    getmaxyx(parent, max_y, max_x);
////
////    // 创建子窗口
////    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
////    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
////    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
////
////    init_adaptive_colors();
////    keypad(content_win, TRUE);
////    curs_set(0);
////
////    int content_y, content_x;
////    getmaxyx(content_win, content_y, content_x);
////
////    // 初始绘制
////    werase(title_win);
////    werase(tab_win);
////    werase(content_win);
////    wrefresh(title_win);
////    wrefresh(tab_win);
////    wrefresh(content_win);
////
////    // 兼容性设置
////    mousemask(ALL_MOUSE_EVENTS, NULL);
////    mouseinterval(50);
////
////    // iTerm2 兼容性：启用扩展鼠标报告
////    printf("\033[?1003h\n"); // 启用鼠标移动报告
////    fflush(stdout);
////
////    int ch;
////    while (1) {
////        // 绘制标题区
////        werase(title_win);
////        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
////        box(title_win, 0, 0);
////
////        int title_len = display_width(title);
////        int title_x = (max_x - title_len) / 2;
////        if (title_x < 1) title_x = 1;
////
////        mvwprintw(title_win, 0, title_x, "%s", title);
////        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
////
////        wattron(title_win, A_DIM | COLOR_PAIR(1));
////        mvwprintw(title_win, 1, 1, "%s", subtitle);
////        wattroff(title_win, A_DIM | COLOR_PAIR(1));
////        wrefresh(title_win);
////
////        // 绘制标签栏
////        werase(tab_win);
////        int x = 2;
////        for (int i = 0; i < tab_count; i++) {
////            if (i == active) {
////                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
////                wprintw(tab_win, "> ");
////            } else {
////                wattron(tab_win, COLOR_PAIR(1));
////                wprintw(tab_win, "  ");
////            }
////
////            wprintw(tab_win, "%s", tabs[i].label);
////
////            if (i == active) {
////                wprintw(tab_win, " <");
////                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
////            } else {
////                wprintw(tab_win, "  ");
////                wattroff(tab_win, COLOR_PAIR(1));
////            }
////
////            x += display_width(tabs[i].label) + 4;
////        }
////        wrefresh(tab_win);
////
////        // 绘制内容区
////        werase(content_win);
////        box(content_win, 0, 0);
////
////        getmaxyx(content_win, content_y, content_x);
////
////        draw_scrollable_text(content_win,
////                           1, 1,
////                           content_y - 2,
////                           content_x - 2,
////                           tabs[active].content,
////                           1,
////                           &tabs[active].scroll_offset,
////                           sres,
////                           &tabs[active]);
////
////        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        char status[100];
////        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
////                active + 1, tab_count);
////
////        mvwprintw(content_win, content_y - 1, 1, "%s", status);
////        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////        wrefresh(content_win);
////
////        // 获取输入
////        ch = wgetch(content_win);
////        if (ch == 27 || ch == 'q' || ch == 'Q') break;
////
////        // 处理鼠标事件（iTerm2 兼容性修复）
////        if (ch == KEY_MOUSE) {
////            MEVENT event;
////            if (getmouse(&event) == OK) {
////                // iTerm2 兼容性：确保坐标在有效范围内
////                if (event.y < 0 || event.y >= LINES || event.x < 0 || event.x >= COLS) {
////                    continue;
////                }
////
////                // 转换坐标到内容窗口
////                int win_y = getbegy(content_win);
////                int win_x = getbegx(content_win);
////
////                int y = event.y - win_y;
////                int x = event.x - win_x;
////
////                // iTerm2 兼容性：调试信息
////                char debug_info[256];
////                snprintf(debug_info, sizeof(debug_info),
////                         "Mouse: screen(%d,%d) win(%d,%d) content(%d,%d) State: %ld",
////                         event.x, event.y, win_x, win_y, x, y, event.bstate);
////                mvwaddstr(content_win, 0, 1, debug_info);
////                wrefresh(content_win);
////
////                // 忽略无效坐标
////                if (y < 0 || y >= content_y || x < 0 || x >= content_x) {
////                    continue;
////                }
////
////                // 忽略边框区域
////                if (y == 0 || y == content_y - 1 || x == 0 || x == content_x - 1) {
////                    continue;
////                }
////
////                // 检测点击事件
////                int is_click = 0;
////                if (event.bstate & BUTTON1_PRESSED) {
////                    is_click = 1; // 左键按下
////                }
////                else if (event.bstate & BUTTON3_PRESSED) {
////                    is_click = 2; // 右键按下
////                }
////
////                // 处理滚动事件
////                if (event.bstate & BUTTON4_PRESSED) {
////                    // 向上滚动
////                    if (tabs[active].scroll_offset > 0) {
////                        tabs[active].scroll_offset--;
////                    }
////                    continue;
////                }
////
////                if (is_click) {
////                    // 查找点击的单词
////                    int clicked_word = -1;
////                    int longest_match_len = 0;
////                    wchar_t longest_match[MAX_WORD_LEN] = L"";
////
////                    for (int i = 0; i < tabs[active].word_pos_count; i++) {
////                        WordPos *wp = &tabs[active].word_positions[i];
////
////                        // 检查是否在单词区域内
////                        if (y == wp->start_y &&
////                            x >= wp->start_x &&
////                            x < wp->start_x + wp->width) {
////
////                            // 获取当前位置的完整匹配长度
////                            int match_len = wcslen(wp->word);
////
////                            // 选择最长的匹配
////                            if (match_len > longest_match_len) {
////                                clicked_word = i;
////                                longest_match_len = match_len;
////                                wcscpy(longest_match, wp->word);
////                            }
////                        }
////                    }
////
////                    // 处理点击事件
////                    if (clicked_word != -1) {
////                        char mb_word[128];
////                        wcstombs(mb_word, longest_match, sizeof(mb_word));
////
////                        if (is_click == 1) { // 左键点击
////                            // 设置高亮标记
////                            tabs[active].last_clicked_word = clicked_word;
////
////                            // 立即重绘内容区以显示高亮
////                            werase(content_win);
////                            box(content_win, 0, 0);
////
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////
////                            wrefresh(content_win);
////                        }
////                        else if (is_click == 2) { // 右键点击
////                            // 显示上下文菜单
////                            int menu_y = y;
////                            int menu_x = x;
////
////                            if (menu_y > content_y - 4) menu_y = content_y - 4;
////                            if (menu_x > content_x - 12) menu_x = content_x - 12;
////
////                            // 确保菜单位置在窗口内
////                            if (menu_y < 1) menu_y = 1;
////                            if (menu_x < 1) menu_x = 1;
////                            if (menu_y > content_y - 4) menu_y = content_y - 4;
////                            if (menu_x > content_x - 20) menu_x = content_x - 20;
////
////                            WINDOW *menu_win = derwin(content_win, 3, 20, menu_y, menu_x);
////                            wattron(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            box(menu_win, 0, 0);
////                            mvwaddstr(menu_win, 1, 2, "复制");
////                            mvwaddstr(menu_win, 1, 10, "搜索");
////                            wattroff(menu_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(menu_win);
////
////                            char status[128];
////                            snprintf(status, sizeof(status), "右键点击: %s", mb_word);
////                            wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                            mvwaddstr(content_win, content_y - 1, 1, status);
////                            wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            wrefresh(content_win);
////
////                            // 等待菜单选择
////                            int menu_ch = wgetch(menu_win);
////                            delwin(menu_win);
////
////                            // 重新绘制内容
////                            werase(content_win);
////                            box(content_win, 0, 0);
////                            draw_scrollable_text(content_win,
////                                               1, 1,
////                                               content_y - 2,
////                                               content_x - 2,
////                                               tabs[active].content,
////                                               1,
////                                               &tabs[active].scroll_offset,
////                                               sres,
////                                               &tabs[active]);
////
////                            // 处理菜单选择
////                            if (menu_ch == 'c' || menu_ch == 'C') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "已复制: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else if (menu_ch == 's' || menu_ch == 'S') {
////                                char status_msg[128];
////                                snprintf(status_msg, sizeof(status_msg), "搜索: %s", mb_word);
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status_msg);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            } else {
////                                wattron(content_win, COLOR_PAIR(6) | A_BOLD);
////                                mvwaddstr(content_win, content_y - 1, 1, status);
////                                wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
////                            }
////
////                            wrefresh(content_win);
////                        }
////                    }
////                }
////            }
////            continue;
////        }
////
////        // 处理标签切换
////        if (ch == KEY_LEFT || ch == 'h') {
////            active = (active - 1 + tab_count) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////        if (ch == KEY_RIGHT || ch == 'l') {
////            active = (active + 1) % tab_count;
////            tabs[active].scroll_offset = 0;
////            tabs[active].last_clicked_word = -1; // 清除高亮状态
////            continue;
////        }
////
////        // 处理内容滚动
////        if (ch == KEY_UP || ch == 'k') {
////            if (tabs[active].scroll_offset > 0) {
////                tabs[active].scroll_offset--;
////            }
////            continue;
////        }
////        if (ch == KEY_DOWN || ch == 'j') {
////            tabs[active].scroll_offset++;
////            continue;
////        }
////        if (ch == KEY_PPAGE) {
////            tabs[active].scroll_offset = (tabs[active].scroll_offset > content_y - 2) ?
////                tabs[active].scroll_offset - (content_y - 2) : 0;
////            continue;
////        }
////        if (ch == KEY_NPAGE) {
////            tabs[active].scroll_offset += (content_y - 2);
////            continue;
////        }
////    }
////
////    delwin(title_win);
////    delwin(tab_win);
////    delwin(content_win);
////}
//
//int N_test(SRes *sres) {
//    init_utf8();
//
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 初始化标签
//    for (int i = 0; i < 3; i++) {
//        tabs[i].word_positions = NULL;
//        tabs[i].word_pos_count = 0;
//        tabs[i].last_clicked_word = -1;
//        tabs[i].scroll_offset = 0;
//    }
//
//    // 标签1
//    tabs[0].label = "1";
//    tabs[0].content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
//
//    // 标签2
//    tabs[1].label = "2";
//    tabs[1].content =
//    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//
//    // 标签3
//    tabs[2].label = "3";
//    tabs[2].content =
//    "I once broke the oath to be silent and never will do so again!";
//
//    // 显示模板
//    display_template(main_win,
//                    "Words",
//                    "使用方向键切换标签和滚动内容，按 Q 退出",
//                    tabs, 3, 0, sres);
//
//    // 清理资源
//    for (int i = 0; i < 3; i++) {
//        if (tabs[i].word_positions) {
//            free(tabs[i].word_positions);
//        }
//    }
//
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V6
 */
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 300
//#define MAX_PHYS_LINES 300
//#define MAX_WORDS_N 1000
//#define MAX_WORD_LEN 50
//
//// 单词位置信息
//typedef struct {
//    int start_y;        // 起始行（窗口坐标）
//    int start_x;        // 起始列（窗口坐标）
//    int width;          // 单词宽度（字符数）
//    wchar_t word[MAX_WORD_LEN];   // 单词内容
//} WordPos;
//
//// 标签结构
//typedef struct {
//    const char *label;
//    const char *content;
//    int scroll_offset;
//    WordPos *word_positions;
//    int word_pos_count;
//    wchar_t hovered_word[MAX_WORD_LEN]; // 当前悬停的单词
//    wchar_t **learned_words; // 已学习的单词列表（动态数组）
//    int learned_count;       // 已学习单词数量
//} Tab;
//
//// 自定义函数原型
//void on_first_click(wchar_t *word);  // 第一次点击时调用
//void on_second_click(wchar_t *word); // 第二次点击时调用
//
//// 设置 UTF-8 支持
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//    return true; // 默认深色背景
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        init_pair(1, COLOR_WHITE, -1);      // 默认文本
//        init_pair(2, COLOR_YELLOW, -1);     // "the" 单词
//        init_pair(3, COLOR_CYAN, -1);       // 普通单词
//        init_pair(4, COLOR_GREEN, -1);      // 滚动条指示器
//        init_pair(5, COLOR_RED, -1);        // 错误/警告
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//        init_pair(8, COLOR_MAGENTA, -1);    // 学习状态高亮
//    } else {
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//        init_pair(8, COLOR_MAGENTA, -1);    // 学习状态高亮
//    }
//}
//
//// 计算字符串的显示宽度
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    wchar_t wbuf[1024];
//    size_t len = mbstowcs(wbuf, str, 1023);
//    if (len == (size_t)-1) {
//        return strlen(str);
//    }
//    wbuf[len] = L'\0';
//
//    int width = 0;
//    for (size_t i = 0; i < len; i++) {
//        int w = wcwidth(wbuf[i]);
//        if (w > 0) width += w;
//        else width += 1;
//    }
//    return width;
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(TrieNode *trie_root, wchar_t *text, int length) {
//    if (!trie_root || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]);
//        int found = 0;
//
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 检查单词是否在已学习列表中（忽略大小写）
//bool is_word_learned(Tab *tab, wchar_t *word) {
//    if (!tab || !word) return false;
//
//    // 转换为小写进行比较
//    wchar_t lower_word[MAX_WORD_LEN];
//    wcscpy(lower_word, word);
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    for (int i = 0; i < tab->learned_count; i++) {
//        wchar_t lower_learned[MAX_WORD_LEN];
//        wcscpy(lower_learned, tab->learned_words[i]);
//        for (int j = 0; lower_learned[j]; j++) {
//            lower_learned[j] = towlower(lower_learned[j]);
//        }
//
//        if (wcscmp(lower_word, lower_learned) == 0) {
//            return true;
//        }
//    }
//    return false;
//}
//
//// 根据词语获取颜色
//int get_word_color(TrieNode *trie_root, wchar_t *word,
//                  wchar_t *hovered_word, Tab *tab) {
//    if (!trie_root || !word || !tab) return 1;
//
//    // 检查是否是悬停的单词（忽略大小写）
//    wchar_t lower_hovered[MAX_WORD_LEN];
//    wchar_t lower_word[MAX_WORD_LEN];
//
//    wcscpy(lower_hovered, hovered_word);
//    wcscpy(lower_word, word);
//
//    for (int i = 0; lower_hovered[i]; i++) {
//        lower_hovered[i] = towlower(lower_hovered[i]);
//    }
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    if (wcscmp(lower_word, lower_hovered) == 0) {
//        return 7; // 悬停颜色
//    }
//
//    // 检查是否在已学习单词列表中
//    if (is_word_learned(tab, word)) {
//        return 8; // 学习状态高亮
//    }
//
//    // 转换为小写用于查找
//    wchar_t lower_word2[MAX_WORD_LEN];
//    wcscpy(lower_word2, word);
//    for (int i = 0; lower_word2[i]; i++) {
//        lower_word2[i] = towlower(lower_word2[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        wchar_t wc = towlower(word[i]);
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//    wcstombs(w, lower_word2, MAX_WORD_LEN);
//
//    if(strcmp(w, "the") == 0){
//        return 2;
//    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
//                         int height, int width,
//                         const char *text, int default_color,
//                         int *scroll_offset, TrieNode *trie_root, Tab *tab) {
//    if (!text || !win || !tab) return;
//
//    // 保留单词位置信息
//    if (!tab->word_positions) {
//        tab->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//    }
//    tab->word_pos_count = 0;  // 重置计数器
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
//    // 计算物理行 - 确保单词完整性
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) {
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
//                // 处理非单词字符
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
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
//                    continue;  // 重新处理当前字符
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
//                // 记录单词位置
//                if (tab->word_pos_count < MAX_WORDS_N) {
//                    WordPos *wp = &tab->word_positions[tab->word_pos_count];
//                    wp->start_y = current_y;
//                    wp->start_x = current_x;
//                    wp->width = word_width;
//                    wcsncpy(wp->word, word_buf, match_len);
//                    wp->word[match_len] = L'\0';
//                    tab->word_pos_count++;
//                }
//
//                // 获取词颜色（考虑悬停和学习状态）
//                int color_idx = get_word_color(trie_root, word_buf,
//                                              tab->hovered_word, tab);
//
//                // 检查是否完全在边界内
//                if (current_x + word_width <= start_x + width) {
//                    // 转换宽字符为多字节并绘制
//                    char mb_word[MAX_WORD_LEN * 4];
//                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
//                    if (converted == (size_t)-1) mb_word[0] = '\0';
//
//                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    mvwaddstr(win, current_y, current_x, mb_word);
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
//                        char mb_partial[MAX_WORD_LEN * 4];
//                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
//
//                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                        mvwaddstr(win, current_y, current_x, mb_partial);
//                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    }
//
//                    j += match_len;
//                    break; // 移动到下一行
//                }
//            } else {
//                // 处理非单词字符
//                wchar_t single_char[2] = {wline[j], L'\0'};
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
//
//                // 转换并绘制单个字符
//                char mb_char[MB_CUR_MAX];
//                if (wctomb(mb_char, wline[j]) < 0) mb_char[0] = '?';
//
//                // 检查是否超出边界
//                if (current_x + char_width > start_x + width) {
//                    // 移动到下一行
//                    current_y++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                wattron(win, COLOR_PAIR(default_color));
//                mvwaddch(win, current_y, current_x, mb_char[0]);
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
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条背景
//        wattron(win, COLOR_PAIR(1));
//        for (int i = start_y; i < start_y + height; i++) {
//            if (start_x + width < getmaxx(win)) {
//                mvwaddch(win, i, start_x + width, ' ');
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
//
//// 自定义函数实现
//void on_first_click(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//    // 在实际应用中，这里可以添加单词学习逻辑
//    // 例如：将单词添加到已学习列表、播放发音等
//}
//
//void on_second_click(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//    // 在实际应用中，这里可以添加取消学习逻辑
//    // 例如：从已学习列表中移除、重置学习状态等
//}
//
//// 显示模板函数
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active, SRes *sres) {
//    TrieNode *trie_root = sres->trie_root;
//
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *tab_win = derwin(parent, 1, max_x, 2, 0);
//    WINDOW *content_win = derwin(parent, max_y - 3, max_x, 3, 0);
//
//    init_adaptive_colors();
//    keypad(content_win, TRUE);
//    curs_set(0);
//
//    int content_y, content_x;
//    getmaxyx(content_win, content_y, content_x);
//
//    // 初始绘制
//    werase(title_win);
//    werase(tab_win);
//    werase(content_win);
//    wrefresh(title_win);
//    wrefresh(tab_win);
//    wrefresh(content_win);
//
//    int ch;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // 绘制标签栏
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // 绘制内容区
//        werase(content_win);
//        box(content_win, 0, 0);
//
//        getmaxyx(content_win, content_y, content_x);
//
//        draw_scrollable_text(content_win,
//                           1, 1,
//                           content_y - 2,
//                           content_x - 2,
//                           tabs[active].content,
//                           1,
//                           &tabs[active].scroll_offset,
//                           trie_root,
//                           &tabs[active]);
//
//        // 状态栏
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//        char status[100];
//        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//        mvwprintw(content_win, content_y - 1, 1, "%s", status);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//
//        wrefresh(content_win);
//
//        // 获取输入
//        ch = wgetch(content_win);
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理鼠标事件
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                // 转换坐标到内容窗口
//                int win_y = getbegy(content_win);
//                int win_x = getbegx(content_win);
//
//                int y = event.y - win_y;
//                int x = event.x - win_x;
//
//                // 忽略边框点击
//                if (y <= 0 || y >= content_y - 1 || x <= 0 || x >= content_x - 1) {
//                    continue;
//                }
//
//                // 查找鼠标下的单词
//                wchar_t current_word[MAX_WORD_LEN] = L"";
//                for (int i = 0; i < tabs[active].word_pos_count; i++) {
//                    WordPos *wp = &tabs[active].word_positions[i];
//
//                    // 检查是否在单词区域内
//                    if (y == wp->start_y &&
//                        x >= wp->start_x &&
//                        x < wp->start_x + wp->width) {
//                        wcscpy(current_word, wp->word);
//                        break;
//                    }
//                }
//
//                // 更新悬停状态
//                if (wcscmp(current_word, tabs[active].hovered_word) != 0) {
//                    wcscpy(tabs[active].hovered_word, current_word);
//
//                    // 重绘内容区以显示悬停效果
//                    werase(content_win);
//                    box(content_win, 0, 0);
//                    draw_scrollable_text(content_win,
//                                       1, 1,
//                                       content_y - 2,
//                                       content_x - 2,
//                                       tabs[active].content,
//                                       1,
//                                       &tabs[active].scroll_offset,
//                                       trie_root,
//                                       &tabs[active]);
//                    wrefresh(content_win);
//                }
//
//                // 处理左键点击事件
//                if ((event.bstate & BUTTON1_CLICKED) || (event.bstate & BUTTON1_PRESSED)) {
//                    if (current_word[0] != L'\0') {
//                        // 检查单词是否已学习（忽略大小写）
//                        bool is_learned = is_word_learned(&tabs[active], current_word);
//
//                        if (is_learned) {
//                            // 第二次点击：取消学习
//                            on_second_click(current_word);
//
//                            // 从已学习列表中移除（忽略大小写）
//                            for (int i = 0; i < tabs[active].learned_count; i++) {
//                                wchar_t lower1[MAX_WORD_LEN];
//                                wchar_t lower2[MAX_WORD_LEN];
//
//                                wcscpy(lower1, tabs[active].learned_words[i]);
//                                wcscpy(lower2, current_word);
//
//                                for (int j = 0; lower1[j]; j++) lower1[j] = towlower(lower1[j]);
//                                for (int j = 0; lower2[j]; j++) lower2[j] = towlower(lower2[j]);
//
//                                if (wcscmp(lower1, lower2) == 0) {
//                                    // 移除单词
//                                    free(tabs[active].learned_words[i]);
//                                    for (int j = i; j < tabs[active].learned_count - 1; j++) {
//                                        tabs[active].learned_words[j] = tabs[active].learned_words[j+1];
//                                    }
//                                    tabs[active].learned_count--;
//                                    break;
//                                }
//                            }
//                        } else {
//                            // 第一次点击：学习单词
//                            on_first_click(current_word);
//
//                            // 添加到已学习列表
//                            if (tabs[active].learned_count < MAX_WORDS_N) {
//                                wchar_t *copy = malloc((wcslen(current_word) + 1) * sizeof(wchar_t));
//                                wcscpy(copy, current_word);
//
//                                // 重新分配内存
//                                tabs[active].learned_words = realloc(tabs[active].learned_words,
//                                                                   (tabs[active].learned_count + 1) * sizeof(wchar_t*));
//                                tabs[active].learned_words[tabs[active].learned_count] = copy;
//                                tabs[active].learned_count++;
//                            }
//                        }
//
//                        // 重绘内容区以显示学习状态变化
//                        werase(content_win);
//                        box(content_win, 0, 0);
//                        draw_scrollable_text(content_win,
//                                           1, 1,
//                                           content_y - 2,
//                                           content_x - 2,
//                                           tabs[active].content,
//                                           1,
//                                           &tabs[active].scroll_offset,
//                                           trie_root,
//                                           &tabs[active]);
//                        wrefresh(content_win);
//                    }
//                }
//            }
//            continue;
//        }
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].scroll_offset = 0;
//            tabs[active].hovered_word[0] = L'\0'; // 重置悬停
//            continue;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].scroll_offset = 0;
//            tabs[active].hovered_word[0] = L'\0'; // 重置悬停
//            continue;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].scroll_offset > 0) {
//                tabs[active].scroll_offset--;
//            }
//            continue;
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].scroll_offset++;
//            continue;
//        }
//        if (ch == KEY_PPAGE) {
//            tabs[active].scroll_offset -= (content_y - 2);
//            if (tabs[active].scroll_offset < 0) tabs[active].scroll_offset = 0;
//            continue;
//        }
//        if (ch == KEY_NPAGE) {
//            tabs[active].scroll_offset += (content_y - 2);
//            continue;
//        }
//    }
//
//    delwin(title_win);
//    delwin(tab_win);
//    delwin(content_win);
//}
//
//int N_test(SRes *sres) {
//    init_utf8();
//
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 初始化标签
//    for (int i = 0; i < 3; i++) {
//        tabs[i].word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].word_pos_count = 0;
//        tabs[i].hovered_word[0] = L'\0';
//        tabs[i].learned_words = NULL;
//        tabs[i].learned_count = 0;
//        tabs[i].scroll_offset = 0;
//    }
//
//    // 标签1
//    tabs[0].label = "1";
//    tabs[0].content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
//
//    // 标签2
//    tabs[1].label = "2";
//    tabs[1].content =
//    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//
//    // 标签3
//    tabs[2].label = "3";
//    tabs[2].content =
//    "I once broke the oath to be silent and never will do so again!";
//
//    // 显示模板
//    display_template(main_win,
//                    "Vocabulary Learning",
//                    "Hover to preview, click to learn, click again to unlearn",
//                    tabs, 3, 0, sres);
//
//    // 清理资源
//    for (int i = 0; i < 3; i++) {
//        free(tabs[i].word_positions);
//        // 释放已学习单词内存
//        for (int j = 0; j < tabs[i].learned_count; j++) {
//            free(tabs[i].learned_words[j]);
//        }
//        free(tabs[i].learned_words);
//    }
//
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V7
 */
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 300
//#define MAX_PHYS_LINES 300
//#define MAX_WORDS_N 1000
//#define MAX_WORD_LEN 50
//
//// 单词位置信息
//typedef struct {
//    int start_y;        // 起始行（窗口坐标）
//    int start_x;        // 起始列（窗口坐标）
//    int width;          // 单词宽度（字符数）
//    wchar_t word[MAX_WORD_LEN];   // 单词内容
//} WordPos;
//
//// 内容区域结构
//typedef struct {
//    const char *content;
//    int scroll_offset;
//    WordPos *word_positions;
//    int word_pos_count;
//    wchar_t hovered_word[MAX_WORD_LEN];
//    wchar_t **learned_words;
//    int learned_count;
//} ContentArea;
//
//// 标签结构
//typedef struct {
//    const char *label;
//    ContentArea main_area;      // 主内容区
//    ContentArea top_area;       // 标题下方区域
//    ContentArea bottom_left;    // 底部左侧区域
//    ContentArea bottom_right;   // 底部右侧区域
//    ContentArea right_area;     // 右侧区域
//} Tab;
//
//// 自定义函数原型
//void on_first_click(wchar_t *word);  // 第一次点击时调用
//void on_second_click(wchar_t *word); // 第二次点击时调用
//
//// 设置 UTF-8 支持
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//    return true; // 默认深色背景
//}
//
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        init_pair(1, COLOR_WHITE, -1);      // 默认文本
//        init_pair(2, COLOR_YELLOW, -1);     // "the" 单词
//        init_pair(3, COLOR_CYAN, -1);       // 普通单词
//        init_pair(4, COLOR_GREEN, -1);      // 滚动条指示器
//        init_pair(5, COLOR_RED, -1);        // 错误/警告
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//        init_pair(8, COLOR_MAGENTA, -1);    // 学习状态高亮
//    } else {
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//        init_pair(8, COLOR_MAGENTA, -1);    // 学习状态高亮
//    }
//}
//
//// 计算字符串的显示宽度
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    wchar_t wbuf[1024];
//    size_t len = mbstowcs(wbuf, str, 1023);
//    if (len == (size_t)-1) {
//        return strlen(str);
//    }
//    wbuf[len] = L'\0';
//
//    int width = 0;
//    for (size_t i = 0; i < len; i++) {
//        int w = wcwidth(wbuf[i]);
//        if (w > 0) width += w;
//        else width += 1;
//    }
//    return width;
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(TrieNode *trie_root, wchar_t *text, int length) {
//    if (!trie_root || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]);
//        int found = 0;
//
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 检查单词是否在已学习列表中（忽略大小写）
//bool is_word_learned(ContentArea *area, wchar_t *word) {
//    if (!area || !word) return false;
//
//    // 转换为小写进行比较
//    wchar_t lower_word[MAX_WORD_LEN];
//    wcscpy(lower_word, word);
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    for (int i = 0; i < area->learned_count; i++) {
//        wchar_t lower_learned[MAX_WORD_LEN];
//        wcscpy(lower_learned, area->learned_words[i]);
//        for (int j = 0; lower_learned[j]; j++) {
//            lower_learned[j] = towlower(lower_learned[j]);
//        }
//
//        if (wcscmp(lower_word, lower_learned) == 0) {
//            return true;
//        }
//    }
//    return false;
//}
//
//// 根据词语获取颜色
//int get_word_color(TrieNode *trie_root, wchar_t *word,
//                  wchar_t *hovered_word, ContentArea *area) {
//    if (!trie_root || !word || !area) return 1;
//
//    // 检查是否是悬停的单词（忽略大小写）
//    wchar_t lower_hovered[MAX_WORD_LEN];
//    wchar_t lower_word[MAX_WORD_LEN];
//
//    wcscpy(lower_hovered, hovered_word);
//    wcscpy(lower_word, word);
//
//    for (int i = 0; lower_hovered[i]; i++) {
//        lower_hovered[i] = towlower(lower_hovered[i]);
//    }
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    if (wcscmp(lower_word, lower_hovered) == 0) {
//        return 7; // 悬停颜色
//    }
//
//    // 检查是否在已学习单词列表中
//    if (is_word_learned(area, word)) {
//        return 8; // 学习状态高亮
//    }
//
//    // 转换为小写用于查找
//    wchar_t lower_word2[MAX_WORD_LEN];
//    wcscpy(lower_word2, word);
//    for (int i = 0; lower_word2[i]; i++) {
//        lower_word2[i] = towlower(lower_word2[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        wchar_t wc = towlower(word[i]);
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//    wcstombs(w, lower_word2, MAX_WORD_LEN);
//
//    if(strcmp(w, "the") == 0){
//        return 2;
//    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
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
//    // 计算物理行 - 确保单词完整性
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) {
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
//                // 处理非单词字符
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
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
//                    continue;  // 重新处理当前字符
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
//                // 记录单词位置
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
//                // 获取词颜色（考虑悬停和学习状态）
//                int color_idx = get_word_color(trie_root, word_buf,
//                                              area->hovered_word, area);
//
//                // 检查是否完全在边界内
//                if (current_x + word_width <= start_x + width) {
//                    // 转换宽字符为多字节并绘制
//                    char mb_word[MAX_WORD_LEN * 4];
//                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
//                    if (converted == (size_t)-1) mb_word[0] = '\0';
//
//                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    mvwaddstr(win, current_y, current_x, mb_word);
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
//                        char mb_partial[MAX_WORD_LEN * 4];
//                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
//
//                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                        mvwaddstr(win, current_y, current_x, mb_partial);
//                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    }
//
//                    j += match_len;
//                    break; // 移动到下一行
//                }
//            } else {
//                // 处理非单词字符
//                wchar_t single_char[2] = {wline[j], L'\0'};
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
//
//                // 转换并绘制单个字符
//                char mb_char[MB_CUR_MAX];
//                if (wctomb(mb_char, wline[j]) < 0) mb_char[0] = '?';
//
//                // 检查是否超出边界
//                if (current_x + char_width > start_x + width) {
//                    // 移动到下一行
//                    current_y++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                wattron(win, COLOR_PAIR(default_color));
//                mvwaddch(win, current_y, current_x, mb_char[0]);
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
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条背景
//        wattron(win, COLOR_PAIR(1));
//        for (int i = start_y; i < start_y + height; i++) {
//            if (start_x + width < getmaxx(win)) {
//                mvwaddch(win, i, start_x + width, ' ');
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
//
//// 自定义函数实现
//void on_first_click(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//    // 在实际应用中，这里可以添加单词学习逻辑
//    // 例如：将单词添加到已学习列表、播放发音等
//}
//
//void on_second_click(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//    // 在实际应用中，这里可以添加取消学习逻辑
//    // 例如：从已学习列表中移除、重置学习状态等
//}
//
//// 处理区域内的鼠标事件
//void handle_area_mouse_event(ContentArea *area, MEVENT event,
//                            int win_y, int win_x, int height, int width,
//                            WINDOW *win, TrieNode *trie_root) {
//    // 转换坐标到内容窗口
//    int y = event.y - win_y;
//    int x = event.x - win_x;
//
//    // 忽略边框点击
//    if (y <= 0 || y >= height - 1 || x <= 0 || x >= width - 1) {
//        return;
//    }
//
//    // 查找鼠标下的单词
//    wchar_t current_word[MAX_WORD_LEN] = L"";
//    for (int i = 0; i < area->word_pos_count; i++) {
//        WordPos *wp = &area->word_positions[i];
//
//        // 检查是否在单词区域内
//        if (y == wp->start_y &&
//            x >= wp->start_x &&
//            x < wp->start_x + wp->width) {
//            wcscpy(current_word, wp->word);
//            break;
//        }
//    }
//
//    // 更新悬停状态
//    if (wcscmp(current_word, area->hovered_word) != 0) {
//        wcscpy(area->hovered_word, current_word);
//
//        // 重绘区域以显示悬停效果
//        werase(win);
//        box(win, 0, 0);
//        draw_scrollable_text(win,
//                           1, 1,
//                           height - 2,
//                           width - 2,
//                           area->content,
//                           1,
//                           &area->scroll_offset,
//                           trie_root,
//                           area);
//        wrefresh(win);
//    }
//
//    // 处理左键点击事件
//    if ((event.bstate & BUTTON1_CLICKED) || (event.bstate & BUTTON1_PRESSED)) {
//        if (current_word[0] != L'\0') {
//            // 检查单词是否已学习（忽略大小写）
//            bool is_learned = is_word_learned(area, current_word);
//
//            if (is_learned) {
//                // 第二次点击：取消学习
//                on_second_click(current_word);
//
//                // 从已学习列表中移除（忽略大小写）
//                for (int i = 0; i < area->learned_count; i++) {
//                    wchar_t lower1[MAX_WORD_LEN];
//                    wchar_t lower2[MAX_WORD_LEN];
//
//                    wcscpy(lower1, area->learned_words[i]);
//                    wcscpy(lower2, current_word);
//
//                    for (int j = 0; lower1[j]; j++) lower1[j] = towlower(lower1[j]);
//                    for (int j = 0; lower2[j]; j++) lower2[j] = towlower(lower2[j]);
//
//                    if (wcscmp(lower1, lower2) == 0) {
//                        // 移除单词
//                        free(area->learned_words[i]);
//                        for (int j = i; j < area->learned_count - 1; j++) {
//                            area->learned_words[j] = area->learned_words[j+1];
//                        }
//                        area->learned_count--;
//                        break;
//                    }
//                }
//            } else {
//                // 第一次点击：学习单词
//                on_first_click(current_word);
//
//                // 添加到已学习列表
//                if (area->learned_count < MAX_WORDS_N) {
//                    wchar_t *copy = malloc((wcslen(current_word) + 1) * sizeof(wchar_t));
//                    wcscpy(copy, current_word);
//
//                    // 重新分配内存
//                    area->learned_words = realloc(area->learned_words,
//                                               (area->learned_count + 1) * sizeof(wchar_t*));
//                    area->learned_words[area->learned_count] = copy;
//                    area->learned_count++;
//                }
//            }
//
//            // 重绘区域以显示学习状态变化
//            werase(win);
//            box(win, 0, 0);
//            draw_scrollable_text(win,
//                               1, 1,
//                               height - 2,
//                               width - 2,
//                               area->content,
//                               1,
//                               &area->scroll_offset,
//                               trie_root,
//                               area);
//            wrefresh(win);
//        }
//    }
//}
//
//// 显示模板函数
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active, SRes *sres) {
//    TrieNode *trie_root = sres->trie_root;
//
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 创建子窗口（新布局）
//    int top_height = 4;  // 标题下方区域高度
//    int bottom_height = 8; // 底部区域高度
//    int right_width = max_x / 3; // 右侧区域宽度
//    int tab_height = 1;  // 标签栏高度
//
//    // 计算主内容区高度
//    int content_height = max_y - top_height - bottom_height - tab_height;
//
//    // 创建窗口
//    WINDOW *title_win = derwin(parent, 2, max_x, 0, 0);
//    WINDOW *top_win = derwin(parent, top_height, max_x - right_width, 2, 0);
//    WINDOW *tab_win = derwin(parent, tab_height, max_x - right_width, 2 + top_height, 0);
//    WINDOW *content_win = derwin(parent, content_height, max_x - right_width, 3 + top_height, 0);
//    WINDOW *bottom_left_win = derwin(parent, bottom_height, (max_x - right_width) / 2, max_y - bottom_height, 0);
//    WINDOW *bottom_right_win = derwin(parent, bottom_height, (max_x - right_width) / 2, max_y - bottom_height, (max_x - right_width) / 2);
//    WINDOW *right_win = derwin(parent, max_y - 2, right_width, 2, max_x - right_width);
//
//    init_adaptive_colors();
//    keypad(content_win, TRUE);
//    curs_set(0);
//
//    int ch;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // 绘制标题下方区域
//        werase(top_win);
//        box(top_win, 0, 0);
//        draw_scrollable_text(top_win,
//                           1, 1,
//                           top_height - 2,
//                           max_x - right_width - 2,
//                           tabs[active].top_area.content,
//                           1,
//                           &tabs[active].top_area.scroll_offset,
//                           trie_root,
//                           &tabs[active].top_area);
//        wrefresh(top_win);
//
//        // 绘制标签栏
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // 绘制主内容区
//        werase(content_win);
//        box(content_win, 0, 0);
//        draw_scrollable_text(content_win,
//                           1, 1,
//                           content_height - 2,
//                           max_x - right_width - 2,
//                           tabs[active].main_area.content,
//                           1,
//                           &tabs[active].main_area.scroll_offset,
//                           trie_root,
//                           &tabs[active].main_area);
//        wrefresh(content_win);
//
//        // 绘制底部左侧区域
//        werase(bottom_left_win);
//        box(bottom_left_win, 0, 0);
//        draw_scrollable_text(bottom_left_win,
//                           1, 1,
//                           bottom_height - 2,
//                           (max_x - right_width) / 2 - 2,
//                           tabs[active].bottom_left.content,
//                           1,
//                           &tabs[active].bottom_left.scroll_offset,
//                           trie_root,
//                           &tabs[active].bottom_left);
//        wrefresh(bottom_left_win);
//
//        // 绘制底部右侧区域
//        werase(bottom_right_win);
//        box(bottom_right_win, 0, 0);
//        draw_scrollable_text(bottom_right_win,
//                           1, 1,
//                           bottom_height - 2,
//                           (max_x - right_width) / 2 - 2,
//                           tabs[active].bottom_right.content,
//                           1,
//                           &tabs[active].bottom_right.scroll_offset,
//                           trie_root,
//                           &tabs[active].bottom_right);
//        wrefresh(bottom_right_win);
//
//        // 绘制右侧区域
//        werase(right_win);
//        box(right_win, 0, 0);
//        draw_scrollable_text(right_win,
//                           1, 1,
//                           max_y - 4,
//                           right_width - 2,
//                           tabs[active].right_area.content,
//                           1,
//                           &tabs[active].right_area.scroll_offset,
//                           trie_root,
//                           &tabs[active].right_area);
//        wrefresh(right_win);
//
//        // 状态栏
//        wattron(content_win, COLOR_PAIR(6) | A_BOLD);
//        char status[100];
//        snprintf(status, sizeof(status), "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
//                active + 1, tab_count);
//        mvwprintw(content_win, content_height - 1, 1, "%s", status);
//        wattroff(content_win, COLOR_PAIR(6) | A_BOLD);
//        wrefresh(content_win);
//
//        // 获取输入
//        ch = wgetch(content_win);
//        if (ch == 27 || ch == 'q' || ch == 'Q') break;
//
//        // 处理鼠标事件
//        if (ch == KEY_MOUSE) {
//            MEVENT event;
//            if (getmouse(&event) == OK) {
//                // 获取各窗口的位置信息
//                int top_y = getbegy(top_win);
//                int top_x = getbegx(top_win);
//                int content_y = getbegy(content_win);
//                int content_x = getbegx(content_win);
//                int bottom_left_y = getbegy(bottom_left_win);
//                int bottom_left_x = getbegx(bottom_left_win);
//                int bottom_right_y = getbegy(bottom_right_win);
//                int bottom_right_x = getbegx(bottom_right_win);
//                int right_y = getbegy(right_win);
//                int right_x = getbegx(right_win);
//
//                // 检查事件发生在哪个窗口
//                if (event.y >= top_y && event.y < top_y + top_height &&
//                    event.x >= top_x && event.x < top_x + (max_x - right_width)) {
//                    // 标题下方区域
//                    handle_area_mouse_event(&tabs[active].top_area, event,
//                                           top_y, top_x, top_height, max_x - right_width,
//                                           top_win, trie_root);
//                }
//                else if (event.y >= content_y && event.y < content_y + content_height &&
//                         event.x >= content_x && event.x < content_x + (max_x - right_width)) {
//                    // 主内容区
//                    handle_area_mouse_event(&tabs[active].main_area, event,
//                                           content_y, content_x, content_height, max_x - right_width,
//                                           content_win, trie_root);
//                }
//                else if (event.y >= bottom_left_y && event.y < bottom_left_y + bottom_height &&
//                         event.x >= bottom_left_x && event.x < bottom_left_x + (max_x - right_width) / 2) {
//                    // 底部左侧区域
//                    handle_area_mouse_event(&tabs[active].bottom_left, event,
//                                           bottom_left_y, bottom_left_x, bottom_height, (max_x - right_width) / 2,
//                                           bottom_left_win, trie_root);
//                }
//                else if (event.y >= bottom_right_y && event.y < bottom_right_y + bottom_height &&
//                         event.x >= bottom_right_x && event.x < bottom_right_x + (max_x - right_width) / 2) {
//                    // 底部右侧区域
//                    handle_area_mouse_event(&tabs[active].bottom_right, event,
//                                           bottom_right_y, bottom_right_x, bottom_height, (max_x - right_width) / 2,
//                                           bottom_right_win, trie_root);
//                }
//                else if (event.y >= right_y && event.y < right_y + (max_y - 2) &&
//                         event.x >= right_x && event.x < right_x + right_width) {
//                    // 右侧区域
//                    handle_area_mouse_event(&tabs[active].right_area, event,
//                                           right_y, right_x, max_y - 2, right_width,
//                                           right_win, trie_root);
//                }
//            }
//            continue;
//        }
//
//        // 处理标签切换
//        if (ch == KEY_LEFT || ch == 'h') {
//            active = (active - 1 + tab_count) % tab_count;
//            tabs[active].main_area.scroll_offset = 0;
//            tabs[active].main_area.hovered_word[0] = L'\0';
//            continue;
//        }
//        if (ch == KEY_RIGHT || ch == 'l') {
//            active = (active + 1) % tab_count;
//            tabs[active].main_area.scroll_offset = 0;
//            tabs[active].main_area.hovered_word[0] = L'\0';
//            continue;
//        }
//
//        // 处理内容滚动
//        if (ch == KEY_UP || ch == 'k') {
//            if (tabs[active].main_area.scroll_offset > 0) {
//                tabs[active].main_area.scroll_offset--;
//            }
//            continue;
//        }
//        if (ch == KEY_DOWN || ch == 'j') {
//            tabs[active].main_area.scroll_offset++;
//            continue;
//        }
//        if (ch == KEY_PPAGE) {
//            tabs[active].main_area.scroll_offset -= (content_height - 2);
//            if (tabs[active].main_area.scroll_offset < 0) tabs[active].main_area.scroll_offset = 0;
//            continue;
//        }
//        if (ch == KEY_NPAGE) {
//            tabs[active].main_area.scroll_offset += (content_height - 2);
//            continue;
//        }
//    }
//
//    // 清理窗口
//    delwin(title_win);
//    delwin(top_win);
//    delwin(tab_win);
//    delwin(content_win);
//    delwin(bottom_left_win);
//    delwin(bottom_right_win);
//    delwin(right_win);
//}
//
//int N_test(SRes *sres) {
//    init_utf8();
//
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//    memset(tabs, 0, sizeof(tabs));
//
//    // 初始化标签
//    for (int i = 0; i < 3; i++) {
//        // 主内容区
//        tabs[i].main_area.word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].main_area.word_pos_count = 0;
//        tabs[i].main_area.hovered_word[0] = L'\0';
//        tabs[i].main_area.learned_words = NULL;
//        tabs[i].main_area.learned_count = 0;
//        tabs[i].main_area.scroll_offset = 0;
//
//        // 标题下方区域
//        tabs[i].top_area.word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].top_area.word_pos_count = 0;
//        tabs[i].top_area.hovered_word[0] = L'\0';
//        tabs[i].top_area.learned_words = NULL;
//        tabs[i].top_area.learned_count = 0;
//        tabs[i].top_area.scroll_offset = 0;
//
//        // 底部左侧区域
//        tabs[i].bottom_left.word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].bottom_left.word_pos_count = 0;
//        tabs[i].bottom_left.hovered_word[0] = L'\0';
//        tabs[i].bottom_left.learned_words = NULL;
//        tabs[i].bottom_left.learned_count = 0;
//        tabs[i].bottom_left.scroll_offset = 0;
//
//        // 底部右侧区域
//        tabs[i].bottom_right.word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].bottom_right.word_pos_count = 0;
//        tabs[i].bottom_right.hovered_word[0] = L'\0';
//        tabs[i].bottom_right.learned_words = NULL;
//        tabs[i].bottom_right.learned_count = 0;
//        tabs[i].bottom_right.scroll_offset = 0;
//
//        // 右侧区域
//        tabs[i].right_area.word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//        tabs[i].right_area.word_pos_count = 0;
//        tabs[i].right_area.hovered_word[0] = L'\0';
//        tabs[i].right_area.learned_words = NULL;
//        tabs[i].right_area.learned_count = 0;
//        tabs[i].right_area.scroll_offset = 0;
//    }
//
//    // 标签1
//    tabs[0].label = "1";
//    tabs[0].main_area.content = "ETY: the late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below).";
//    tabs[0].top_area.content = "Top Area Content for Tab 1: This area shows additional information related to the main content.";
//    tabs[0].bottom_left.content = "Bottom Left 1: Word usage statistics";
//    tabs[0].bottom_right.content = "Bottom Right 1: Related phrases";
//    tabs[0].right_area.content = "Right Area 1: Detailed word analysis and etymology for selected words.";
//
//    // 标签2
//    tabs[1].label = "2";
//    tabs[1].main_area.content = "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//    tabs[1].top_area.content = "Top Area Content for Tab 2: Contextual information about the sentence.";
//    tabs[1].bottom_left.content = "Bottom Left 2: Vocabulary difficulty";
//    tabs[1].bottom_right.content = "Bottom Right 2: Sentence structure";
//    tabs[1].right_area.content = "Right Area 2: Grammar rules applied in this sentence.";
//
//    // 标签3
//    tabs[2].label = "3";
//    tabs[2].main_area.content = "I once broke the oath to be silent and never will do so again!";
//    tabs[2].top_area.content = "Top Area Content for Tab 3: Historical context of this phrase.";
//    tabs[2].bottom_left.content = "Bottom Left 3: Synonyms for key words";
//    tabs[2].bottom_right.content = "Bottom Right 3: Common mistakes";
//    tabs[2].right_area.content = "Right Area 3: Pronunciation guide for difficult words.";
//
//    // 显示模板
//    display_template(main_win,
//                    "Vocabulary Learning",
//                    "Hover to preview, click to learn, click again to unlearn",
//                    tabs, 3, 0, sres);
//
//    // 清理资源
//    for (int i = 0; i < 3; i++) {
//        // 释放主内容区
//        free(tabs[i].main_area.word_positions);
//        for (int j = 0; j < tabs[i].main_area.learned_count; j++) {
//            free(tabs[i].main_area.learned_words[j]);
//        }
//        free(tabs[i].main_area.learned_words);
//
//        // 释放标题下方区域
//        free(tabs[i].top_area.word_positions);
//        for (int j = 0; j < tabs[i].top_area.learned_count; j++) {
//            free(tabs[i].top_area.learned_words[j]);
//        }
//        free(tabs[i].top_area.learned_words);
//
//        // 释放底部左侧区域
//        free(tabs[i].bottom_left.word_positions);
//        for (int j = 0; j < tabs[i].bottom_left.learned_count; j++) {
//            free(tabs[i].bottom_left.learned_words[j]);
//        }
//        free(tabs[i].bottom_left.learned_words);
//
//        // 释放底部右侧区域
//        free(tabs[i].bottom_right.word_positions);
//        for (int j = 0; j < tabs[i].bottom_right.learned_count; j++) {
//            free(tabs[i].bottom_right.learned_words[j]);
//        }
//        free(tabs[i].bottom_right.learned_words);
//
//        // 释放右侧区域
//        free(tabs[i].right_area.word_positions);
//        for (int j = 0; j < tabs[i].right_area.learned_count; j++) {
//            free(tabs[i].right_area.learned_words[j]);
//        }
//        free(tabs[i].right_area.learned_words);
//    }
//
//    delwin(main_win);
//    endwin();
//    return 0;
//}

/*
 V8
 */
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//
//#define MAX_TABS 8
//#define MAX_LINES 300
//#define MAX_PHYS_LINES 300
//#define MAX_WORDS_N 1000
//
//// 单词位置信息
//typedef struct {
//    int start_y;        // 起始行（窗口坐标）
//    int start_x;        // 起始列（窗口坐标）
//    int width;          // 单词宽度（字符数）
//    wchar_t word[MAX_WORD_LEN];   // 单词内容
//} WordPos;
//
//// 内容区域结构（统一用于所有区域）
//typedef struct {
//    const char *content;
//    int scroll_offset;
//    WordPos *word_positions;
//    int word_pos_count;
//    wchar_t hovered_word[MAX_WORD_LEN];
//    bool active; // 标记当前区域是否处于活动状态
//} ContentArea;
//
//// 标签结构
//typedef struct {
//    const char *label;
//    ContentArea content_area; // 使用统一的内容区域结构
//} Tab;
//
//// 自定义函数原型
//void on_word_clicked(wchar_t *word);  // 单词被点击时调用
//
//// 设置 UTF-8 支持
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//    return true; // 默认深色背景
//}
//
//// 颜色对定义 (已在外部初始化)
//enum ColorPairs {
//    CP_DEFAULT = 1,    // 默认文本
//    CP_THE_WORD,       // "the" 单词
//    CP_NORMAL_WORD,    // 普通单词
//    CP_SCROLLBAR,      // 滚动条指示器
//    CP_ERROR,          // 错误/警告
//    CP_STATUSBAR,      // 状态栏
//    CP_HOVER,          // 悬停效果
//    CP_TITLE,          // 标题
//    CP_SUBTITLE,       // 副标题
//    CP_BORDER          // 边框
//}
//// 初始化自适应颜色
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        init_pair(1, COLOR_WHITE, -1);      // 默认文本
//        init_pair(2, COLOR_YELLOW, -1);     // "the" 单词
//        init_pair(3, COLOR_CYAN, -1);       // 普通单词
//        init_pair(4, COLOR_GREEN, -1);      // 滚动条指示器
//        init_pair(5, COLOR_RED, -1);        // 错误/警告
//        init_pair(6, COLOR_BLACK, COLOR_WHITE); // 状态栏
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//    } else {
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//        init_pair(7, COLOR_BLUE, -1);       // 悬停效果
//    }
//}
//
//// 计算字符串的显示宽度
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    wchar_t wbuf[1024];
//    size_t len = mbstowcs(wbuf, str, 1023);
//    if (len == (size_t)-1) {
//        return strlen(str);
//    }
//    wbuf[len] = L'\0';
//
//    int width = 0;
//    for (size_t i = 0; i < len; i++) {
//        int w = wcwidth(wbuf[i]);
//        if (w > 0) width += w;
//        else width += 1;
//    }
//    return width;
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(TrieNode *trie_root, wchar_t *text, int length) {
//    if (!trie_root || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]);
//        int found = 0;
//
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 根据词语获取颜色
//int get_word_color(TrieNode *trie_root, wchar_t *word,
//                  wchar_t *hovered_word) {
//    if (!trie_root || !word) return 1;
//
//    // 检查是否是悬停的单词（忽略大小写）
//    wchar_t lower_hovered[MAX_WORD_LEN];
//    wchar_t lower_word[MAX_WORD_LEN];
//
//    wcscpy(lower_hovered, hovered_word);
//    wcscpy(lower_word, word);
//
//    for (int i = 0; lower_hovered[i]; i++) {
//        lower_hovered[i] = towlower(lower_hovered[i]);
//    }
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    if (wcscmp(lower_word, lower_hovered) == 0) {
//        return 7; // 悬停颜色
//    }
//
//    // 转换为小写用于查找
//    wchar_t lower_word2[MAX_WORD_LEN];
//    wcscpy(lower_word2, word);
//    for (int i = 0; lower_word2[i]; i++) {
//        lower_word2[i] = towlower(lower_word2[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        wchar_t wc = towlower(word[i]);
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//    wcstombs(w, lower_word2, MAX_WORD_LEN);
//
//    if(strcmp(w, "the") == 0){
//        return 2;
//    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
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
//    // 计算物理行 - 确保单词完整性
//    for (int i = 0; i < line_count; i++) {
//        wchar_t wline[1024];
//        size_t wlen = mbstowcs(wline, lines[i], 1023);
//        if (wlen == (size_t)-1) {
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
//                // 处理非单词字符
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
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
//                    continue;  // 重新处理当前字符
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
//                int color_idx = get_word_color(trie_root, word_buf,
//                                              area->hovered_word);
//
//                // 检查是否完全在边界内
//                if (current_x + word_width <= start_x + width) {
//                    // 转换宽字符为多字节并绘制
//                    char mb_word[MAX_WORD_LEN * 4];
//                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
//                    if (converted == (size_t)-1) mb_word[0] = '\0';
//
//                    wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    mvwaddstr(win, current_y, current_x, mb_word);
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
//                        char mb_partial[MAX_WORD_LEN * 4];
//                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
//
//                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
//                        mvwaddstr(win, current_y, current_x, mb_partial);
//                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
//                    }
//
//                    j += match_len;
//                    break; // 移动到下一行
//                }
//            } else {
//                // 处理非单词字符
//                wchar_t single_char[2] = {wline[j], L'\0'};
//                int char_width = wcwidth(wline[j]);
//                if (char_width < 0) char_width = 1;
//
//                // 转换并绘制单个字符
//                char mb_char[MB_CUR_MAX];
//                if (wctomb(mb_char, wline[j]) < 0) mb_char[0] = '?';
//
//                // 检查是否超出边界
//                if (current_x + char_width > start_x + width) {
//                    // 移动到下一行
//                    current_y++;
//                    current_x = start_x;
//                    if (current_y >= start_y + height) break;
//                }
//
//                wattron(win, COLOR_PAIR(default_color));
//                mvwaddch(win, current_y, current_x, mb_char[0]);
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
//        int scrollbar_pos = start_y + (int)(ratio * (height - 1));
//
//        if (scrollbar_pos < start_y) scrollbar_pos = start_y;
//        if (scrollbar_pos >= start_y + height) scrollbar_pos = start_y + height - 1;
//
//        // 绘制滚动条背景
//        wattron(win, COLOR_PAIR(1));
//        for (int i = start_y; i < start_y + height; i++) {
//            if (start_x + width < getmaxx(win)) {
//                mvwaddch(win, i, start_x + width, ' ');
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
//
//// 自定义函数实现
//void on_word_clicked(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//
//    // 在实际应用中，这里可以添加单词学习逻辑
//    // 全局学习状态将在其他地方处理
//}
//
//// 初始化内容区域
//void init_content_area(ContentArea *area, const char *content) {
//    area->content = content;
//    area->scroll_offset = 0;
//    area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//    area->word_pos_count = 0;
//    area->hovered_word[0] = L'\0';
//    area->active = false;
//}
//
//// 清理内容区域资源
//void cleanup_content_area(ContentArea *area) {
//    free(area->word_positions);
//}
//
//// 处理内容区域的鼠标事件
//void handle_content_mouse_event(ContentArea *area, MEVENT *event, int win_y, int win_x,
//                              int win_height, int win_width,
//                              TrieNode *trie_root, WINDOW *win) {
//    // 转换坐标到内容窗口
//    int y = event->y - win_y;
//    int x = event->x - win_x;
//
//    // 忽略边框点击
//    if (y <= 0 || y >= win_height - 1 || x <= 0 || x >= win_width - 1) {
//        return;
//    }
//
//    // 设置当前区域为活动区域
//    area->active = true;
//
//    // 查找鼠标下的单词（使用窗口内的绝对坐标）
//    wchar_t current_word[MAX_WORD_LEN] = L"";
//    for (int i = 0; i < area->word_pos_count; i++) {
//        WordPos *wp = &area->word_positions[i];
//
//        // 检查是否在单词区域内
//        if (y == wp->start_y &&
//            x >= wp->start_x &&
//            x < wp->start_x + wp->width) {
//            wcscpy(current_word, wp->word);
//            break;
//        }
//    }
//
//    // 更新悬停状态
//    if (wcscmp(current_word, area->hovered_word) != 0) {
//        wcscpy(area->hovered_word, current_word);
//    }
//
//    // 处理左键点击事件
//    if ((event->bstate & BUTTON1_CLICKED) || (event->bstate & BUTTON1_PRESSED)) {
//        if (current_word[0] != L'\0') {
//            // 处理单词点击
//            on_word_clicked(current_word);
//        }
//    }
//}
//
//// 刷新所有内容区域
//void refresh_all_areas(WINDOW *top_content_win, WINDOW *main_content_win,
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
//    draw_scrollable_text(top_content_win,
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
//    draw_scrollable_text(main_content_win,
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
//    draw_scrollable_text(bottom1_win,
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
//    draw_scrollable_text(bottom2_win,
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
//    draw_scrollable_text(right_content_win,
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
//
//// 显示模板函数
//void display_template(WINDOW *parent, const char *title, const char *subtitle,
//                     Tab *tabs, int tab_count, int active, SRes *sres) {
//    TrieNode *trie_root = sres->trie_root;
//
//    int max_y, max_x;
//    getmaxyx(parent, max_y, max_x);
//
//    // 计算区域尺寸
//    int title_height = 2;
//    int top_content_height = 4; // 顶部内容区高度
//    int tab_height = 1;
//    int main_content_height = (max_y - title_height - top_content_height - tab_height - 2) * 2 / 3;
//    int bottom_content_height = (max_y - title_height - top_content_height - tab_height - main_content_height - 2) / 2;
//    int right_content_width = max_x / 3; // 右侧内容区宽度
//    int left_width = max_x - right_content_width;
//
//    // 创建子窗口
//    WINDOW *title_win = derwin(parent, title_height, max_x, 0, 0);
//    WINDOW *top_content_win = derwin(parent, top_content_height, left_width, title_height, 0);
//    WINDOW *tab_win = derwin(parent, tab_height, left_width, title_height + top_content_height, 0);
//    WINDOW *main_content_win = derwin(parent, main_content_height, left_width,
//                                    title_height + top_content_height + tab_height, 0);
//    WINDOW *bottom1_win = derwin(parent, bottom_content_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height, 0);
//    WINDOW *bottom2_win = derwin(parent, bottom_content_height, left_width,
//                               title_height + top_content_height + tab_height + main_content_height + bottom_content_height, 0);
//    WINDOW *right_content_win = derwin(parent, max_y - title_height, right_content_width, title_height, left_width);
//
//    init_adaptive_colors();
//    keypad(main_content_win, TRUE);
//    curs_set(0);
//
//    // 初始化内容区域
//    ContentArea top_area, bottom1_area, bottom2_area, right_area;
//
//    init_content_area(&top_area, "This is the top content area. It contains additional information or context for the user. Hover over words to see them highlighted.");
//    init_content_area(&bottom1_area, "Bottom content area 1: This section can display supplementary material such as definitions, examples, or related vocabulary.");
//    init_content_area(&bottom2_area, "Bottom content area 2: This section might show usage statistics, progress tracking, or additional notes.");
//    init_content_area(&right_area, "Right content area: This vertical space can be used for displaying related content, references, or extended information about the current context.");
//
//    // 初始活动区域
//    tabs[active].content_area.active = true;
//
//    int ch;
//    while (1) {
//        // 绘制标题区
//        werase(title_win);
//        wattron(title_win, COLOR_PAIR(3) | A_BOLD);
//        box(title_win, 0, 0);
//
//        int title_len = display_width(title);
//        int title_x = (max_x - title_len) / 2;
//        if (title_x < 1) title_x = 1;
//
//        mvwprintw(title_win, 0, title_x, "%s", title);
//        wattroff(title_win, COLOR_PAIR(3) | A_BOLD);
//
//        wattron(title_win, A_DIM | COLOR_PAIR(1));
//        mvwprintw(title_win, 1, 1, "%s", subtitle);
//        wattroff(title_win, A_DIM | COLOR_PAIR(1));
//        wrefresh(title_win);
//
//        // 绘制标签栏
//        werase(tab_win);
//        int x = 2;
//        for (int i = 0; i < tab_count; i++) {
//            if (i == active) {
//                wattron(tab_win, COLOR_PAIR(2) | A_BOLD);
//                wprintw(tab_win, "> ");
//            } else {
//                wattron(tab_win, COLOR_PAIR(1));
//                wprintw(tab_win, "  ");
//            }
//
//            wprintw(tab_win, "%s", tabs[i].label);
//
//            if (i == active) {
//                wprintw(tab_win, " <");
//                wattroff(tab_win, COLOR_PAIR(2) | A_BOLD);
//            } else {
//                wprintw(tab_win, "  ");
//                wattroff(tab_win, COLOR_PAIR(1));
//            }
//
//            x += display_width(tabs[i].label) + 4;
//        }
//        wrefresh(tab_win);
//
//        // 刷新所有内容区域
//        refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//                    handle_content_mouse_event(&top_area, &event, top_win_y, top_win_x,
//                                             top_win_height, top_win_width,
//                                             trie_root, top_content_win);
//                }
//                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
//                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
//                    tabs[active].content_area.active = true;
//                    handle_content_mouse_event(&tabs[active].content_area, &event, main_win_y, main_win_x,
//                                             main_win_height, main_win_width,
//                                             trie_root, main_content_win);
//                }
//                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
//                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
//                    bottom1_area.active = true;
//                    handle_content_mouse_event(&bottom1_area, &event, bottom1_win_y, bottom1_win_x,
//                                             bottom1_win_height, bottom1_win_width,
//                                             trie_root, bottom1_win);
//                }
//                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
//                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
//                    bottom2_area.active = true;
//                    handle_content_mouse_event(&bottom2_area, &event, bottom2_win_y, bottom2_win_x,
//                                             bottom2_win_height, bottom2_win_width,
//                                             trie_root, bottom2_win);
//                }
//                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
//                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
//                    right_area.active = true;
//                    handle_content_mouse_event(&right_area, &event, right_win_y, right_win_x,
//                                             right_win_height, right_win_width,
//                                             trie_root, right_content_win);
//                }
//
//                // 如果有单词被点击，刷新所有区域
//                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
//                    refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//        refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//    cleanup_content_area(&top_area);
//    cleanup_content_area(&bottom1_area);
//    cleanup_content_area(&bottom2_area);
//    cleanup_content_area(&right_area);
//}
//
//int N_test(SRes *sres) {
//    init_utf8();
//
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    box(main_win, 0, 0);
//    wrefresh(main_win);
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 初始化标签
//    for (int i = 0; i < 3; i++) {
//        init_content_area(&tabs[i].content_area, ""); // 初始化内容区域
//        tabs[i].label = "";
//    }
//
//    // 标签1
//    tabs[0].label = "1";
//    tabs[0].content_area.content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
//
//    // 标签2
//    tabs[1].label = "2";
//    tabs[1].content_area.content =
//    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//
//    // 标签3
//    tabs[2].label = "3";
//    tabs[2].content_area.content =
//    "I once broke the oath to be silent and never will do so again!";
//
//    // 显示模板
//    display_template(main_win,
//                    "Vocabulary Learning",
//                    "Hover to preview words",
//                    tabs, 3, 0, sres);
//
//    // 清理资源
//    for (int i = 0; i < 3; i++) {
//        cleanup_content_area(&tabs[i].content_area);
//    }
//
//    delwin(main_win);
//    endwin();
//    return 0;
//}
/*
 V9
 */

//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//#include "S.h"
//
//#define MAX_TABS 8
//#define MAX_LINES 300
//#define MAX_PHYS_LINES 300
//#define MAX_WORDS_N 2000
//
//// 单词位置信息
//typedef struct {
//    int start_y;        // 起始行（窗口坐标）
//    int start_x;        // 起始列（窗口坐标）
//    int width;          // 单词宽度（字符数）
//    wchar_t word[MAX_WORD_LEN];   // 单词内容
//} WordPos;
//
//// 内容区域结构（统一用于所有区域）
//typedef struct {
//    const char *content;
//    int scroll_offset;
//    WordPos *word_positions;
//    int word_pos_count;
//    wchar_t hovered_word[MAX_WORD_LEN];
//    bool active; // 标记当前区域是否处于活动状态
//} ContentArea;
//
//// 标签结构
//typedef struct {
//    const char *label;
//    ContentArea content_area; // 使用统一的内容区域结构
//} Tab;
//
///**
// * @brief 显示多标签文本浏览界面
// *
// * @param parent 父窗口指针（可为NULL，表示使用标准屏幕）
// * @param title 主标题文本
// * @param subtitle 副标题文本
// * @param tabs 标签数组
// * @param tab_count 标签数量
// * @param active_tab 初始激活标签索引
// * @param sres 系统资源结构体指针（包含Trie树等资源）
// * @param top_content 顶部区域内容
// * @param bottom1_content 底部区域1内容
// * @param bottom2_content 底部区域2内容
// * @param right_content 右侧区域内容
// */
//void display_template_with_content(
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
//);
//
//// 自定义函数原型
//void on_word_clicked(wchar_t *word);  // 单词被点击时调用
//
//#define MIN_TERM_WIDTH 100
//#define MIN_TERM_HEIGHT 40
//
//// 修改 init_utf8 函数，添加终端尺寸检查
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//
//    // 检查终端尺寸
//    if (COLS < MIN_TERM_WIDTH || LINES < MIN_TERM_HEIGHT) {
//        endwin();
//        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
//                MIN_TERM_WIDTH, MIN_TERM_HEIGHT);
//        exit(1);
//    }
//
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//
//    // 更可靠的背景检测
//    const char* _term = getenv("TERM");
//    if (_term && (strstr(_term, "light") || strstr(_term, "Light"))) {
//        return false;
//    }
//
//    const char* colorfgbg = getenv("COLORFGBG");
//    if (colorfgbg) {
//        // 格式通常是 "foreground;background"
//        char* bg_str = strrchr(colorfgbg, ';');
//        if (bg_str) {
//            bg_str++;
//            int bg = atoi(bg_str);
//            // 深色背景的常见值：0, 1, 2, 4, 8
//            if (bg < 8 && bg != 7) { // 7 通常是浅灰色
//                return true;
//            }
//        }
//    }
//
//    return true; // 默认深色背景
//}
//
//// 优化自适应颜色方案
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        // 深色背景方案 - 更柔和的颜色
//        init_pair(1, COLOR_WHITE, -1);       // 默认文本
//        init_pair(2, COLOR_YELLOW, -1);      // "the" 单词
//        init_pair(3, COLOR_CYAN, -1);        // 普通单词
//        init_pair(4, COLOR_GREEN, -1);       // 滚动条指示器
//        init_pair(5, COLOR_RED, -1);         // 错误/警告
//        init_pair(6, COLOR_BLACK, COLOR_CYAN); // 状态栏 - 更柔和的青色背景
//        init_pair(7, COLOR_YELLOW, COLOR_BLUE); // 悬停效果 - 黄色文字蓝色背景
//        init_pair(8, COLOR_MAGENTA, -1);     // 标题
//        init_pair(9, COLOR_GREEN, -1);       // 副标题
//        init_pair(10, COLOR_BLUE, -1);       // 边框
//    } else {
//        // 浅色背景方案 - 更高对比度
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//        init_pair(7, COLOR_BLUE, COLOR_YELLOW); // 悬停效果 - 蓝色文字黄色背景
//        init_pair(8, COLOR_BLUE, -1);          // 标题
//        init_pair(9, COLOR_MAGENTA, -1);       // 副标题
//        init_pair(10, COLOR_BLUE, -1);          // 边框
//    }
//}
//
//// 计算字符串的显示宽度
//int display_width(const char *str) {
//    if (!str) return 0;
//
//    wchar_t wbuf[1024];
//    size_t len = mbstowcs(wbuf, str, 1023);
//    if (len == (size_t)-1) {
//        return strlen(str);
//    }
//    wbuf[len] = L'\0';
//
//    int width = 0;
//    for (size_t i = 0; i < len; i++) {
//        int w = wcwidth(wbuf[i]);
//        if (w > 0) width += w;
//        else width += 1;
//    }
//    return width;
//}
//
//// 查找最长匹配词（大小写不敏感）
//int find_longest_match(TrieNode *trie_root, wchar_t *text, int length) {
//    if (!trie_root || !text || length <= 0) return 0;
//
//    int max_match = 0;
//    TrieNode *current = trie_root;
//
//    for (int i = 0; i < length; i++) {
//        wchar_t wc = towlower(text[i]);
//        int found = 0;
//
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//
//                if (current->is_end) {
//                    max_match = i + 1;
//                }
//                break;
//            }
//        }
//
//        if (!found) break;
//    }
//
//    return max_match;
//}
//
//// 根据词语获取颜色
//int get_word_color(TrieNode *trie_root, wchar_t *word,
//                  wchar_t *hovered_word) {
//
//    if (!trie_root || !word) return 1;
//
//    // 检查是否是悬停的单词（忽略大小写）
//    wchar_t lower_hovered[MAX_WORD_LEN];
//    wchar_t lower_word[MAX_WORD_LEN];
//
//    wcscpy(lower_hovered, hovered_word);
//    wcscpy(lower_word, word);
//
//    for (int i = 0; lower_hovered[i]; i++) {
//        lower_hovered[i] = towlower(lower_hovered[i]);
//    }
//    for (int i = 0; lower_word[i]; i++) {
//        lower_word[i] = towlower(lower_word[i]);
//    }
//
//    if (wcscmp(lower_word, lower_hovered) == 0) {
//        return 7; // 悬停颜色
//    }
//
//    // 转换为小写用于查找
//    wchar_t lower_word2[MAX_WORD_LEN];
//    wcscpy(lower_word2, word);
//    for (int i = 0; lower_word2[i]; i++) {
//        lower_word2[i] = towlower(lower_word2[i]);
//    }
//
//    // 在Trie树中查找词
//    TrieNode *current = trie_root;
//    for (int i = 0; word[i]; i++) {
//        int found = 0;
//        wchar_t wc = towlower(word[i]);
//        for (int j = 0; j < current->child_count; j++) {
//            if (current->children[j].ch == wc) {
//                current = current->children[j].child;
//                found = 1;
//                break;
//            }
//        }
//        if (!found) return 1; // 未找到，使用默认颜色
//    }
//
//    char w[MAX_WORD_LEN];
//    wcstombs(w, lower_word2, MAX_WORD_LEN);
//
//    if(strcmp(w, "the") == 0){
//        return 2;
//    }
//
//    return 3; // 默认颜色
//}
//
//void draw_scrollable_text(WINDOW *win, int start_y, int start_x,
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
//                int color_idx = get_word_color(trie_root, word_buf,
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
//                // 转换宽字符为多字节
//                char mb_buf[MB_LEN_MAX];
//                mbstate_t state = {0};
//                size_t mb_len = wcrtomb(mb_buf, wch, &state);
//                if (mb_len == (size_t)-1) {
//                    mb_buf[0] = '?';
//                    mb_len = 1;
//                }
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
//                // 完整输出多字节字符
//                wattron(win, COLOR_PAIR(default_color));
//
//                // 确保字符不会绘制到边框位置
//                if (current_x + char_width <= start_x + width) {
//                    waddnstr(win, mb_buf, mb_len);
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
//
//// 自定义函数实现
//void on_word_clicked(wchar_t *word) {
//    char mb_word[128];
//    wcstombs(mb_word, word, sizeof(mb_word));
//
//    // 在实际应用中，这里可以添加单词学习逻辑
//    // 全局学习状态将在其他地方处理
//}
//
//// 初始化内容区域
//void init_content_area(ContentArea *area, const char *content) {
//    area->content = content;
//    area->scroll_offset = 0;
//    area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
//    area->word_pos_count = 0;
//    area->hovered_word[0] = L'\0';
//    area->active = false;
//}
//
//// 清理内容区域资源
//void cleanup_content_area(ContentArea *area) {
//    free(area->word_positions);
//}
//
//// 处理内容区域的鼠标事件
//void handle_content_mouse_event(ContentArea *area, MEVENT *event, int win_y, int win_x,
//                              int win_height, int win_width,
//                              TrieNode *trie_root, WINDOW *win) {
//    // 转换坐标到内容窗口
//    int y = event->y - win_y;
//    int x = event->x - win_x;
//
//    // 忽略边框点击
//    if (y <= 0 || y >= win_height - 1 || x <= 0 || x >= win_width - 1) {
//        return;
//    }
//
//    // 设置当前区域为活动区域
//    area->active = true;
//
//    // 查找鼠标下的单词（使用窗口内的绝对坐标）
//    wchar_t current_word[MAX_WORD_LEN] = L"";
//    for (int i = 0; i < area->word_pos_count; i++) {
//        WordPos *wp = &area->word_positions[i];
//
//        // 检查是否在单词区域内
//        if (y == wp->start_y &&
//            x >= wp->start_x &&
//            x < wp->start_x + wp->width) {
//            wcscpy(current_word, wp->word);
//            break;
//        }
//    }
//
//    // 更新悬停状态
//    if (wcscmp(current_word, area->hovered_word) != 0) {
//        wcscpy(area->hovered_word, current_word);
//    }
//
//    // 处理左键点击事件
//    if ((event->bstate & BUTTON1_CLICKED) || (event->bstate & BUTTON1_PRESSED)) {
//        if (current_word[0] != L'\0') {
//            // 处理单词点击
//            on_word_clicked(current_word);
//        }
//    }
//}
//
//// 刷新所有内容区域
//void refresh_all_areas(WINDOW *top_content_win, WINDOW *main_content_win,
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
//    draw_scrollable_text(top_content_win,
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
//    draw_scrollable_text(main_content_win,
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
//    draw_scrollable_text(bottom1_win,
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
//    draw_scrollable_text(bottom2_win,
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
//    draw_scrollable_text(right_content_win,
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
//
//void display_template_with_content(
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
//    init_adaptive_colors();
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
//        refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//                    handle_content_mouse_event(&top_area, &event, top_win_y, top_win_x,
//                                             top_win_height, top_win_width,
//                                             trie_root, top_content_win);
//                }
//                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
//                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
//                    tabs[active].content_area.active = true;
//                    handle_content_mouse_event(&tabs[active].content_area, &event, main_win_y, main_win_x,
//                                             main_win_height, main_win_width,
//                                             trie_root, main_content_win);
//                }
//                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
//                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
//                    bottom1_area.active = true;
//                    handle_content_mouse_event(&bottom1_area, &event, bottom1_win_y, bottom1_win_x,
//                                             bottom1_win_height, bottom1_win_width,
//                                             trie_root, bottom1_win);
//                }
//                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
//                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
//                    bottom2_area.active = true;
//                    handle_content_mouse_event(&bottom2_area, &event, bottom2_win_y, bottom2_win_x,
//                                             bottom2_win_height, bottom2_win_width,
//                                             trie_root, bottom2_win);
//                }
//                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
//                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
//                    right_area.active = true;
//                    handle_content_mouse_event(&right_area, &event, right_win_y, right_win_x,
//                                             right_win_height, right_win_width,
//                                             trie_root, right_content_win);
//                }
//
//                // 如果有单词被点击，刷新所有区域
//                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
//                    refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//        refresh_all_areas(top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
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
//    cleanup_content_area(&top_area);
//    cleanup_content_area(&bottom1_area);
//    cleanup_content_area(&bottom2_area);
//    cleanup_content_area(&right_area);
//
//    if (created_window) {
//        delwin(main_win);
//    }
//}
//
//int N_test(SRes *sres) {
//    init_utf8();
//
//    // 准备标签数据
//    Tab tabs[3];
//
//    // 初始化标签
//    for (int i = 0; i < 3; i++) {
//        init_content_area(&tabs[i].content_area, ""); // 初始化内容区域
//        tabs[i].label = "";
//    }
//
//    // 标签1
//    tabs[0].label = "1";
//    tabs[0].content_area.content = "ETY: the  late O.E. þe, nominative masculine form of the demonstrative pronoun and adjective. After c.950, it replaced earlier se (masc.), seo (fem.), þæt (neut.), and probably represents se altered by the þ- form which was used in all the masc. oblique cases (see below). O.E. se is from PIE base *so- \"this, that\" (cf. Skt. sa, Avestan ha, Gk. ho, he \"the,\" Ir., Gael. so \"this\"). For the þ- forms, see that. The s- forms were entirely superseded in English by mid-13c., excepting dialectal survival slightly longer in Kent. O.E. used 10 different words for \"the\" (see table, below), but did not distinguish \"the\" from \"that.\" That survived for a time as a definite article before vowels (cf. that one or that other). Adv. use in the more the merrier, the sooner the better, etc. is a relic of O.E. þy, originally the instrumentive case of the neuter demonstrative þæt (see that).        masc. Fem. Neut. Plural    Nom. se seo þæt þa    Acc. þone þa þæt þa    Gen. þæs þære þæs þara    Dat. þæm þære þæm þæm    Inst. þy, þon -- þy, þon --";
//
//    // 标签2
//    tabs[1].label = "2";
//    tabs[1].content_area.content =
//    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//
//    // 标签3
//    tabs[2].label = "3";
//    tabs[2].content_area.content =
//    "I once broke the oath to be silent and never will do so again!";
//
//    // 显示模板
//    display_template_with_content(NULL, "测试", "Hover to preview words", tabs, 3, 0, sres, "asfhdhdfhjadfhasjdfhjadshjfjhas", "ahsdfhsfdhjfadshjlafshj", "测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试", "ahsdfhsafsd\nfgjfshjsadasfhj\ndfasjdsfj");
//
//    // 清理资源
//    for (int i = 0; i < 3; i++) {
//        cleanup_content_area(&tabs[i].content_area);
//    }
//
//    endwin();
//    return 0;
//}

/*
 2-V1
 */
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <ctype.h>
//#include <wchar.h>
//#include <wctype.h>
//#define MIN_TERM_WIDTH 100
//#define MIN_TERM_HEIGHT 40
//
//#define MAX(x,y) ((x)>(y)?(x):(y))
//#define MIN(x,y) ((x)<(y)?(x):(y))
//
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//
//    // 检查终端尺寸
//    if (COLS < MIN_TERM_WIDTH || LINES < MIN_TERM_HEIGHT) {
//        endwin();
//        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
//                MIN_TERM_WIDTH, MIN_TERM_HEIGHT);
//        exit(1);
//    }
//
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 计算字符串显示宽度（考虑宽字符）
//int display_width(const wchar_t *str) {
//    int width = 0;
//    for (int i = 0; str[i]; i++) {
//        int w = wcwidth(str[i]);
//        width += (w > 0) ? w : 1;  // 处理零宽度字符
//    }
//    return width;
//}
//
//// 计算字符串中指定位置前的显示宽度
//int cursor_display_pos(const wchar_t *str, int cursor_index) {
//    int width = 0;
//    for (int i = 0; i < cursor_index && str[i]; i++) {
//        int w = wcwidth(str[i]);
//        width += (w > 0) ? w : 1;
//    }
//    return width;
//}
//
//// 输入框模板函数（完全支持UTF-8）
//void input_box_template(const char *Prompt, const char *Default_input) {
//    wchar_t prompt[MAX_WORD_LEN];
//    wchar_t default_input[MAX_WORD_LEN];
//    mbstowcs(prompt, Prompt, MAX_WORD_LEN);
//    mbstowcs(Default_input, default_input, MAX_WORD_LEN);
//
//    // 保存原始鼠标设置
//    mmask_t orig_mask;
//    mousemask(0, &orig_mask);  // 关闭鼠标事件
//
//    // 计算主窗口尺寸
//    int center_y = LINES / 2;
//    int center_x = COLS / 2;
//
//    // 创建主窗口
//    WINDOW *main_win = newwin(LINES, COLS, 0, 0);
//    wbkgd(main_win, COLOR_PAIR(1));
//    box(main_win, 0, 0);
//
//    // 显示提示信息（居中）
//    int prompt_len = wcslen(prompt);
//    int prompt_x = center_x - display_width(prompt) / 2;
//    mvwaddwstr(main_win, center_y - 3, MAX(1, prompt_x), prompt);
//
//    // 创建输入框（带边框）
//    int input_width = MIN(COLS - 10, 60);
//    int input_height = 3;
//    int input_y = center_y;
//    int input_x = center_x - input_width / 2;
//
//    WINDOW *input_win = newwin(input_height, input_width, input_y, input_x);
//    WINDOW *input_box = derwin(input_win, 1, input_width - 4, 1, 2);
//    wbkgd(input_win, COLOR_PAIR(2));
//    box(input_win, 0, 0);
//
//    // 显示默认输入内容（如有）
//    wchar_t input_buffer[256] = {0};
//    int cursor_index = 0;
//    if (default_input) {
//        wcsncpy(input_buffer, default_input, 255);
//        cursor_index = wcslen(input_buffer);
//        mvwaddwstr(input_box, 0, 0, input_buffer);
//    }
//
//    // 刷新窗口
//    wrefresh(main_win);
//    wrefresh(input_win);
//
//    // 设置输入模式
//    keypad(input_box, TRUE);
//    curs_set(1);  // 显示光标
//    echo();       // 显示输入字符
//
//    // 输入循环（使用wget_wch支持UTF-8）
//    wint_t wch;
//    bool input_complete = false;
//
//    // 初始光标位置
//    wmove(input_box, 0, cursor_display_pos(input_buffer, cursor_index));
//    wrefresh(input_box);
//
//    while (!input_complete) {
//        int ret = wget_wch(input_box, &wch);
//
//        // 处理特殊键值
////        if (ret == KEY_CODE_YES) {
//            switch (wch) {
//                case KEY_ENTER:  // 处理回车键
//                case '\n':
//                    input_complete = true;
//                    break;
//
//                case KEY_BACKSPACE:  // 处理退格键
//                case 127:
//                    wclear(input_box);
//                    if (cursor_index > 0) {
//                        // 计算被删除字符的宽度
//                        int char_width = wcwidth(input_buffer[cursor_index-1]);
//                        cursor_index--;
//
//                        // 移动字符串
//                        wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
//                                 wcslen(input_buffer) - cursor_index);
//
//                        // 重新显示并移动光标
//                        wclear(input_box);
//                        mvwaddwstr(input_box, 0, 0, input_buffer);
//                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                        wmove(input_box, 0, cursor_pos);
//                    }
//                    break;
//
//                case KEY_DC:  // 删除键
//                    if (cursor_index < wcslen(input_buffer)) {
//                        // 计算被删除字符的宽度
//                        int char_width = wcwidth(input_buffer[cursor_index]);
//
//                        wmemmove(&input_buffer[cursor_index], &input_buffer[cursor_index+1],
//                                 wcslen(input_buffer) - cursor_index);
//
//                        // 重新显示并移动光标
//                        wclear(input_box);
//                        mvwaddwstr(input_box, 0, 0, input_buffer);
//                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                        wmove(input_box, 0, cursor_pos);
//                    }
//                    break;
//
//                case KEY_LEFT:  // 左箭头
//                    if (cursor_index > 0) {
//                        cursor_index--;
//                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                        wmove(input_box, 0, cursor_pos);
//                    }
//                    break;
//
//                case KEY_RIGHT:  // 右箭头
//                    if (cursor_index < wcslen(input_buffer)) {
//                        cursor_index++;
//                        int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                        wmove(input_box, 0, cursor_pos);
//                    }
//                    break;
//
//                case KEY_HOME:  // Home键
//                    cursor_index = 0;
//                    wmove(input_box, 0, 0);
//                    break;
//
//                case KEY_END:  // End键
//                    cursor_index = wcslen(input_buffer);
//                    int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                    wmove(input_box, 0, cursor_pos);
//                    break;
//
//                case 27:  // ESC键退出
//                    input_buffer[0] = L'\0';
//                    input_complete = true;
//                    break;
//                default:
////            }
////        }
////        // 处理普通字符输入（包括UTF-8）
////        else if (iswprint(wch) && wcslen(input_buffer) < 255) {
//            // 获取字符宽度
//            int char_width = wcwidth(wch);
//            if (char_width > 0) {
//                // 在光标位置插入字符
//                if (cursor_index < wcslen(input_buffer)) {
//                    wmemmove(&input_buffer[cursor_index+1], &input_buffer[cursor_index],
//                            wcslen(input_buffer) - cursor_index + 1);
//                }
//                input_buffer[cursor_index] = (wchar_t)wch;
//                cursor_index++;
//
//                // 重新显示字符串
//                wclear(input_box);
//                mvwaddwstr(input_box, 0, 0, input_buffer);
//
//                // 计算新光标位置
//                int cursor_pos = cursor_display_pos(input_buffer, cursor_index);
//                wmove(input_box, 0, cursor_pos);
//            }
//        }
//
//        wrefresh(input_box);
//    }
//
//    // 隐藏光标并关闭回显
//    curs_set(0);
//    noecho();
//
//    // 处理用户输入的分支逻辑
//    WINDOW *result_win = derwin(main_win, 3, input_width, center_y + 4, input_x);
//    wbkgd(result_win, COLOR_PAIR(3));
//    box(result_win, 0, 0);
//
//    if (wcslen(input_buffer) == 0) {
//        mvwaddwstr(result_win, 1, 2, L"❌ 输入为空，操作已取消");
//    }
//    else if (wcscmp(input_buffer, L"quit") == 0 || wcscmp(input_buffer, L"exit") == 0) {
//        mvwaddwstr(result_win, 1, 2, L"⏹️ 程序将退出...");
//    }
//    else if (wcscmp(input_buffer, L"help") == 0) {
//        mvwaddwstr(result_win, 1, 2, L"ℹ️ 帮助信息：输入 'quit' 退出，'clear' 清屏");
//    }
//    else if (wcscmp(input_buffer, L"clear") == 0) {
//        werase(main_win);
//        box(main_win, 0, 0);
//        mvwaddwstr(main_win, center_y - 3, MAX(1, prompt_x), prompt);
//    }
//    else {
//        wchar_t result_msg[256];
//        swprintf(result_msg, 255, L"✅ 已接受输入: %ls", input_buffer);
//        mvwaddwstr(result_win, 1, 2, result_msg);
//    }
//
//    // 刷新结果窗口
//    wrefresh(result_win);
//
//    // 添加提示信息
//    mvwaddwstr(main_win, LINES - 2, 2, L"按任意键继续...");
//    wrefresh(main_win);
//
//    // 等待用户按键
//    wgetch(main_win);
//
//    // 清理窗口
//    delwin(input_box);
//    delwin(input_win);
//    delwin(result_win);
//    delwin(main_win);
//
//    // 恢复原始鼠标设置
//    mousemask(orig_mask, NULL);
//}
//
//// 使用示例
//int N1_test() {
//    init_utf8();
//    start_color();
//
//    // 初始化颜色对
//    init_pair(1, COLOR_WHITE, COLOR_BLACK);     // 主窗口
//    init_pair(2, COLOR_BLACK, COLOR_CYAN);      // 输入框
//    init_pair(3, COLOR_YELLOW, COLOR_BLUE);     // 结果框
//
//    // 测试汉字输入
//    input_box_template("📝 请输入中文测试:", "你好世界");
//
//    // 测试混合内容
//    input_box_template("📝 请输入混合内容:", "中文English混合123");
//
//    endwin();
//    return 0;
//}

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
#include "S.h"
#include "U.h"
#include "he.h"

#define MAX_TABS 8
#define MAX_LINES 300
#define MAX_PHYS_LINES 300
#define MAX_WORDS_N 2000

// 单词位置信息
typedef struct {
    int start_y;        // 起始行（窗口坐标）
    int start_x;        // 起始列（窗口坐标）
    int width;          // 单词宽度（字符数）
    wchar_t word[MAX_WORD_LEN];   // 单词内容
} WordPos;

// 内容区域结构（统一用于所有区域）
typedef struct {
    const char *content;
    int scroll_offset;
    WordPos *word_positions;
    int word_pos_count;
    wchar_t hovered_word[MAX_WORD_LEN];
    bool active; // 标记当前区域是否处于活动状态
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
void display_template_with_content(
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
);

// 自定义函数原型
void on_word_clicked(wchar_t *word);  // 单词被点击时调用

#define MIN_TERM_WIDTH 100
#define MIN_TERM_HEIGHT 40
#define MAX(x,y) ((x)>(y)?(x):(y))
#define MIN(x,y) ((x)<(y)?(x):(y))

// 修改 init_utf8 函数，添加终端尺寸检查
void init_utf8() {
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

// 改进的背景检测函数
bool is_dark_background() {
    if (use_default_colors() != OK) {
        return true;
    }
    
    // 更可靠的背景检测
    const char* _term = getenv("TERM");
    if (_term && (strstr(_term, "light") || strstr(_term, "Light"))) {
        return false;
    }
    
    const char* colorfgbg = getenv("COLORFGBG");
    if (colorfgbg) {
        // 格式通常是 "foreground;background"
        char* bg_str = strrchr(colorfgbg, ';');
        if (bg_str) {
            bg_str++;
            int bg = atoi(bg_str);
            // 深色背景的常见值：0, 1, 2, 4, 8
            if (bg < 8 && bg != 7) { // 7 通常是浅灰色
                return true;
            }
        }
    }
    
    return true; // 默认深色背景
}

// 颜色对定义 (已在外部初始化)
enum ColorPairs {
    CP_DEFAULT = 1,    // 默认文本
    CP_THE_WORD,       // "the" 单词
    CP_NORMAL_WORD,    // 普通单词
    CP_SCROLLBAR,      // 滚动条指示器
    CP_ERROR,          // 错误/警告
    CP_STATUSBAR,      // 状态栏
    CP_HOVER,          // 悬停效果
    CP_TITLE,          // 标题
    CP_SUBTITLE,       // 副标题
    CP_BORDER          // 边框
};

// 优化自适应颜色方案
void init_adaptive_colors() {
    start_color();
    use_default_colors();
    
    bool dark_bg = is_dark_background();
    
    if (dark_bg) {
        // 深色背景方案 - 更柔和的颜色
        init_pair(1, COLOR_WHITE, -1);       // 默认文本
        init_pair(2, COLOR_YELLOW, -1);      // "the" 单词
        init_pair(3, COLOR_CYAN, -1);        // 普通单词
        init_pair(4, COLOR_GREEN, -1);       // 滚动条指示器
        init_pair(5, COLOR_RED, -1);         // 错误/警告
        init_pair(6, COLOR_BLACK, COLOR_CYAN); // 状态栏 - 更柔和的青色背景
        init_pair(7, COLOR_YELLOW, COLOR_BLUE); // 悬停效果 - 黄色文字蓝色背景
        init_pair(8, COLOR_MAGENTA, -1);     // 标题
        init_pair(9, COLOR_GREEN, -1);       // 副标题
        init_pair(10, COLOR_BLUE, -1);       // 边框
    } else {
        // 浅色背景方案 - 更高对比度
        init_pair(1, COLOR_BLACK, -1);
        init_pair(2, COLOR_BLUE, -1);
        init_pair(3, COLOR_MAGENTA, -1);
        init_pair(4, COLOR_GREEN, -1);
        init_pair(5, COLOR_RED, -1);
        init_pair(6, COLOR_WHITE, COLOR_BLUE);
        init_pair(7, COLOR_BLUE, COLOR_YELLOW); // 悬停效果 - 蓝色文字黄色背景
        init_pair(8, COLOR_BLUE, -1);          // 标题
        init_pair(9, COLOR_MAGENTA, -1);       // 副标题
        init_pair(10, COLOR_BLUE, -1);          // 边框
    }
    init_pair(11, COLOR_WHITE, COLOR_CYAN);
    init_pair(12, COLOR_WHITE, COLOR_YELLOW);
    init_pair(13, COLOR_WHITE, COLOR_RED);
}

// 计算字符串的显示宽度
int display_width(const char *str) {
    if (!str) return 0;
    
    wchar_t wbuf[1024];
    size_t len = mbstowcs(wbuf, str, 1023);
    if (len == (size_t)-1) {
        return strlen(str);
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
    
    if (!trie_root || !word) return 1;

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
        return 7; // 悬停颜色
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
        if (!found) return 1; // 未找到，使用默认颜色
    }

    char w[MAX_WORD_LEN];
    wcstombs(w, lower_word2, MAX_WORD_LEN);

    cmph_uint32 id = cmph_search(ures->ud.hash, w, (cmph_uint32) strlen(w));
    Uen *en = ures->ud.Ur + id;
    

    return 3; // 默认颜色
}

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
        
        int current_width = 0;
        int start_idx = 0;
        int j = 0;
        
        while (j < wlen) {
            // 查找当前位置开始的最长匹配
            int match_len = find_longest_match(trie_root, wline + j, wlen - j);
            int word_width = 0;
            
            if (match_len > 0) {
                // 计算单词宽度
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
                
                if (current_width + char_width > width) {
                    // 创建新行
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
            int word_width = 0;
            
            if (match_len > 0) {
                // 获取匹配词
                wchar_t word_buf[MAX_WORD_LEN];
                wcsncpy(word_buf, wline + j, match_len);
                word_buf[match_len] = L'\0';
                
                // 计算显示宽度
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
//                    // 转换宽字符为多字节并绘制
//                    char mb_word[MAX_WORD_LEN * 4];
//                    size_t converted = wcstombs(mb_word, word_buf, sizeof(mb_word));
//                    if (converted == (size_t)-1) mb_word[0] = '\0';
                    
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
                        
//                        char mb_partial[MAX_WORD_LEN * 4];
//                        wcstombs(mb_partial, partial_word, sizeof(mb_partial));
                        
                        wattron(win, COLOR_PAIR(color_idx) | A_BOLD);
                        mvwaddwstr(win, current_y, current_x, partial_word);
                        wattroff(win, COLOR_PAIR(color_idx) | A_BOLD);
                    }
                    
                    j += match_len;
                    break; // 移动到下一行
                }
            } else {
                // ========== 主要修改点：处理非单词字符（包括汉字）==========
                wchar_t wch = wline[j];
                int char_width = wcwidth(wch);
                if (char_width < 0) char_width = 1;
                
                // 转换宽字符为多字节
                char mb_buf[MB_LEN_MAX];
                mbstate_t state = {0};
                size_t mb_len = wcrtomb(mb_buf, wch, &state);
                if (mb_len == (size_t)-1) {
                    mb_buf[0] = '?';
                    mb_len = 1;
                }
                
                // 检查是否超出边界 - 添加更严格的边界检查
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
                
                // 完整输出多字节字符
                wattron(win, COLOR_PAIR(default_color));
                
                // 确保字符不会绘制到边框位置
                if (current_x + char_width <= start_x + width) {
                    waddnstr(win, mb_buf, mb_len);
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

// 自定义函数实现
void on_word_clicked(wchar_t *word) {
    char mb_word[128];
    wcstombs(mb_word, word, sizeof(mb_word));

    // 在实际应用中，这里可以添加单词学习逻辑
    // 全局学习状态将在其他地方处理
}

// 初始化内容区域
void init_content_area(ContentArea *area, const char *content) {
    area->content = content;
    area->scroll_offset = 0;
    area->word_positions = malloc(MAX_WORDS_N * sizeof(WordPos));
    area->word_pos_count = 0;
    area->hovered_word[0] = L'\0';
    area->active = false;
}

// 清理内容区域资源
void cleanup_content_area(ContentArea *area) {
    free(area->word_positions);
}

// 处理内容区域的鼠标事件
void handle_content_mouse_event(ContentArea *area, MEVENT *event, int win_y, int win_x,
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
            on_word_clicked(current_word);
        }
    }
}

// 刷新所有内容区域
void refresh_all_areas(URes *ures, WINDOW *top_content_win, WINDOW *main_content_win,
                      WINDOW *bottom1_win, WINDOW *bottom2_win,
                      WINDOW *right_content_win,
                      ContentArea *top_area, ContentArea *main_area,
                      ContentArea *bottom1_area, ContentArea *bottom2_area,
                      ContentArea *right_area,
                      int top_content_height, int main_content_height,
                      int bottom_content_height, int right_content_width,
                      int left_width, int max_y, int title_height,
                      TrieNode *trie_root) {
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
    
    // 绘制右侧内容区
    werase(right_content_win);
    box(right_content_win, 0, 0);
    draw_scrollable_text(ures, right_content_win,
                      1, 1,
                      max_y - title_height - 2,
                      right_content_width - 2,
                      right_area->content,
                      1,
                      &right_area->scroll_offset,
                      trie_root,
                      right_area);
    wrefresh(right_content_win);
}

void display_template_with_content(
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
    WINDOW *main_win = parent;
    bool created_window = false;
    
    // 创建主窗口（如果未提供）
    if (!parent) {
        main_win = newwin(LINES, COLS, 0, 0);
//        box(main_win, 0, 0);
        wrefresh(main_win);
        created_window = true;
    }
    
    // 初始化内容区域
    ContentArea top_area, bottom1_area, bottom2_area, right_area;
    
    init_content_area(&top_area, top_content);
    init_content_area(&bottom1_area, bottom1_content);
    init_content_area(&bottom2_area, bottom2_content);
    init_content_area(&right_area, right_content);
    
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
    
    // 创建子窗口 - 修改底部窗口高度
    WINDOW *title_win = derwin(main_win, title_height, max_x, 0, 0);
    WINDOW *top_content_win = derwin(main_win, top_content_height, left_width, title_height, 0);
    WINDOW *tab_win = derwin(main_win, tab_height, left_width, title_height + top_content_height, 0);
    WINDOW *main_content_win = derwin(main_win, main_content_height, left_width,
                                    title_height + top_content_height + tab_height, 0);
    WINDOW *bottom1_win = derwin(main_win, bottom1_win_height, left_width,
                               title_height + top_content_height + tab_height + main_content_height, 0);
    WINDOW *bottom2_win = derwin(main_win, bottom2_win_height, left_width,
                               title_height + top_content_height + tab_height + main_content_height + bottom1_win_height, 0);
    WINDOW *right_content_win = derwin(main_win, max_y - title_height, right_content_width, title_height, left_width);
    
    // 初始化颜色和输入
    init_adaptive_colors();
    keypad(main_content_win, TRUE);
    curs_set(0);
    
    TrieNode *trie_root = sres->trie_root;
    
    // 主事件循环
    int ch;
    int active = active_tab;
    while (1) {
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

        // 修改标签栏绘制，增加视觉区分
        // 绘制标签栏
        werase(tab_win);
        int x = 2;
        for (int i = 0; i < tab_count; i++) {
            if (i == active) {
                wattron(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE); // 活动标签更突出
                wprintw(tab_win, " [%s] ", tabs[i].label);
                wattroff(tab_win, COLOR_PAIR(6) | A_BOLD | A_REVERSE);
            } else {
                wattron(tab_win, COLOR_PAIR(1) | A_DIM);
                wprintw(tab_win, " %s ", tabs[i].label);
                wattroff(tab_win, COLOR_PAIR(1) | A_DIM);
            }
            x += display_width(tabs[i].label) + 4;
        }
        wrefresh(tab_win);
        
        // 刷新所有内容区域
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area,
                         top_content_height, main_content_height,
                         bottom_content_height, right_content_width,
                         left_width, max_y, title_height, trie_root);
        
        // 状态栏
        wattron(main_content_win, COLOR_PAIR(6) | A_BOLD);
        char status[100];
        snprintf(status, sizeof(status),
                "←/→: Tabs | ↑/↓: Scroll | Tab %d/%d | Q: Quit",
                active + 1, tab_count);
        mvwprintw(main_content_win, main_content_height - 1, 1, "%s", status);
        wattroff(main_content_win, COLOR_PAIR(6) | A_BOLD);
        wrefresh(main_content_win);
        
        // 获取输入
        ch = wgetch(main_content_win);
        if (ch == 27 || ch == 'q' || ch == 'Q') break;
        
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
                
                // 清除所有区域的活动状态
                top_area.active = false;
                bottom1_area.active = false;
                bottom2_area.active = false;
                right_area.active = false;
                for (int i = 0; i < tab_count; i++) {
                    tabs[i].content_area.active = false;
                }
                
                // 确定鼠标在哪个区域
                if (event.y >= top_win_y && event.y < top_win_y + top_win_height &&
                    event.x >= top_win_x && event.x < top_win_x + top_win_width) {
                    top_area.active = true;
                    handle_content_mouse_event(&top_area, &event, top_win_y, top_win_x,
                                             top_win_height, top_win_width,
                                             trie_root, top_content_win);
                }
                else if (event.y >= main_win_y && event.y < main_win_y + main_win_height &&
                         event.x >= main_win_x && event.x < main_win_x + main_win_width) {
                    tabs[active].content_area.active = true;
                    handle_content_mouse_event(&tabs[active].content_area, &event, main_win_y, main_win_x,
                                             main_win_height, main_win_width,
                                             trie_root, main_content_win);
                }
                else if (event.y >= bottom1_win_y && event.y < bottom1_win_y + bottom1_win_height &&
                         event.x >= bottom1_win_x && event.x < bottom1_win_x + bottom1_win_width) {
                    bottom1_area.active = true;
                    handle_content_mouse_event(&bottom1_area, &event, bottom1_win_y, bottom1_win_x,
                                             bottom1_win_height, bottom1_win_width,
                                             trie_root, bottom1_win);
                }
                else if (event.y >= bottom2_win_y && event.y < bottom2_win_y + bottom2_win_height &&
                         event.x >= bottom2_win_x && event.x < bottom2_win_x + bottom2_win_width) {
                    bottom2_area.active = true;
                    handle_content_mouse_event(&bottom2_area, &event, bottom2_win_y, bottom2_win_x,
                                             bottom2_win_height, bottom2_win_width,
                                             trie_root, bottom2_win);
                }
                else if (event.y >= right_win_y && event.y < right_win_y + right_win_height &&
                         event.x >= right_win_x && event.x < right_win_x + right_win_width) {
                    right_area.active = true;
                    handle_content_mouse_event(&right_area, &event, right_win_y, right_win_x,
                                             right_win_height, right_win_width,
                                             trie_root, right_content_win);
                }
                
                // 如果有单词被点击，刷新所有区域
                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
                    refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
                                    &top_area, &tabs[active].content_area,
                                    &bottom1_area, &bottom2_area, &right_area,
                                    top_content_height, main_content_height,
                                    bottom_content_height, right_content_width,
                                    left_width, max_y, title_height, trie_root);
                }
            }
            continue;
        }
        
        // 处理标签切换
        if (ch == KEY_LEFT || ch == 'h') {
            active = (active - 1 + tab_count) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
            for (int i = 0; i < tab_count; i++) {
                tabs[i].content_area.active = false;
            }
            
            // 设置新标签为活动区域
            tabs[active].content_area.active = true;
            continue;
        }
        if (ch == KEY_RIGHT || ch == 'l') {
            active = (active + 1) % tab_count;
            tabs[active].content_area.scroll_offset = 0;
            tabs[active].content_area.hovered_word[0] = L'\0'; // 重置悬停
            
            // 清除所有区域的活动状态
            top_area.active = false;
            bottom1_area.active = false;
            bottom2_area.active = false;
            right_area.active = false;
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
        }
        
        // 如果没有活动区域，默认使用主内容区
        if (!active_area) {
            active_area = &tabs[active].content_area;
            active_area->active = true;
        }
        
        // 处理内容滚动
        if (ch == KEY_UP || ch == 'k') {
            if (active_area->scroll_offset > 0) {
                active_area->scroll_offset--;
            }
        }
        else if (ch == KEY_DOWN || ch == 'j') {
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
                page_size = (max_y - title_height) - 2;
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
                page_size = (max_y - title_height) - 2;
            }
            
            active_area->scroll_offset += page_size;
        }
        
        // 重绘所有内容区以显示滚动变化
        refresh_all_areas(ures, top_content_win, main_content_win, bottom1_win, bottom2_win, right_content_win,
                         &top_area, &tabs[active].content_area,
                         &bottom1_area, &bottom2_area, &right_area,
                         top_content_height, main_content_height,
                         bottom_content_height, right_content_width,
                         left_width, max_y, title_height, trie_root);
    }
    
    // 清理资源
    delwin(title_win);
    delwin(top_content_win);
    delwin(tab_win);
    delwin(main_content_win);
    delwin(bottom1_win);
    delwin(bottom2_win);
    delwin(right_content_win);
    
    cleanup_content_area(&top_area);
    cleanup_content_area(&bottom1_area);
    cleanup_content_area(&bottom2_area);
    cleanup_content_area(&right_area);
    
    if (created_window) {
        delwin(main_win);
    }
}

int N_test(URes *ures, SRes *sres) {
    init_utf8();
    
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
    display_template_with_content(ures, NULL, "测试", "Hover to preview words", tabs, 3, 0, sres, "asfhdhdfhjadfhasjdfhjadshjfjhas", "ahsdfhsfdhjfadshjlafshj", "测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试测试", "ahsdfhsafsd\nfgjfshjsadasfhj\ndfasjdsfj");
    
    // 清理资源
    for (int i = 0; i < 3; i++) {
        cleanup_content_area(&tabs[i].content_area);
    }

    endwin();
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
// 返回值: 用户输入的字符串（需要调用者释放内存）
int input_box_template(const char *Prompt, const char *Default_input, const char *Answer) {
    wchar_t prompt[MAX_WORD_LEN];
    wchar_t default_input[MAX_WORD_LEN];
    mbstowcs(prompt, Prompt, MAX_WORD_LEN);
    mbstowcs(default_input, Default_input, MAX_WORD_LEN);
    
    wchar_t answer[MAX_WORD_LEN];
    mbstowcs(answer, Answer, MAX_WORD_LEN);
    
    int cc=0;
    
    // 保存原始鼠标设置
    mmask_t orig_mask;
    mousemask(0, &orig_mask);  // 关闭鼠标事件
    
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
    if (default_input) {
        wcsncpy(input_buffer, default_input, 255);
        cursor_index = wcslen(input_buffer);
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
        int ret = wget_wch(input_box, &wch);
        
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
                    cursor_index = wcslen(input_buffer);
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
        
        wrefresh(input_box);
        
        if(wcscmp(answer, input_buffer)==0){
            cc = 1;
            break;
        }else if(wcscmp(L"skdl", input_buffer)==0){
            cc = 0;
            break;
        }
        
    }
    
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
    
    // 恢复原始鼠标设置
    mousemask(orig_mask, NULL);
    
//    return result;
    return cc;
}

// 智能文本布局结构
typedef struct {
    char **lines;
    int *line_widths;
    int line_count;
} TextLayout;

typedef void (*ButtonCallback)(void);

typedef struct {
    const char *text;
    ButtonCallback callback;
    int x, y, width, height;
    bool is_focused;
    bool is_hovered;
} Button;

// 新的按钮绘制函数 - 无边框无背景，悬停时字体变亮
void draw_button(Button *btn) {
    if (btn->is_hovered || btn->is_focused) {
        attron(COLOR_PAIR(7) | A_BOLD); // 悬停/焦点时使用高亮颜色
    } else {
        attron(COLOR_PAIR(3)); // 普通状态使用默认按钮颜色
    }

    // 居中显示按钮文本
    int text_x = btn->x + (btn->width - strlen(btn->text)) / 2;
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

        int line_len = strlen(start);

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
                        chunk_size = last_space - buffer;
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
    int text_length = strlen(text);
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
                int word_len = strlen(next_word);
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
        int line_len = strlen(layout.lines[i]);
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
    int title_x = (COLS - strlen(title)) / 2;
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

int N2_test() {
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
int N1_test() {
    init_utf8();
    init_adaptive_colors();
    start_color();
    
    // 使用模板函数
    wchar_t *input1 = input_box_template("📝 请输入您的姓名:", "张三", "");
    wprintf(L"您输入的姓名: %ls\n", input1);
    free(input1);
    
    wchar_t *input2 = input_box_template("📝 请输入您的邮箱:", "example@domain.com", "");
    wprintf(L"您输入的邮箱: %ls\n", input2);
    free(input2);
    
    endwin();
    return 0;
}

void ncurses_ini(){
    init_utf8();
    init_adaptive_colors();
    start_color();
}

void ncurses_close(){
    endwin();
}

/*
 2-V1
 */
//
//#define _XOPEN_SOURCE_EXTENDED 1
//#include <locale.h>
//#include <ncurses.h>
//#include <string.h>
//#include <stdlib.h>
//#include <stdbool.h>
//#include <wchar.h>
//#include <wctype.h>
//#include "S.h"
//
//#define MIN_TERM_WIDTH 100
//#define MIN_TERM_HEIGHT 40
//
//// 修改 init_utf8 函数，添加终端尺寸检查
//void init_utf8() {
//    setlocale(LC_ALL, "");
//    initscr();
//
//    // 检查终端尺寸
//    if (COLS < MIN_TERM_WIDTH || LINES < MIN_TERM_HEIGHT) {
//        endwin();
//        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
//                MIN_TERM_WIDTH, MIN_TERM_HEIGHT);
//        exit(1);
//    }
//
//    keypad(stdscr, TRUE);
//    raw();
//    noecho();
//    curs_set(0);
//
//    // 启用鼠标支持
//    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
//    mouseinterval(0);
//    printf("\033[?1003h\n"); // 启用所有鼠标事件报告
//
//    if (!has_colors() || !has_ic() || !has_il()) {
//        endwin();
//        fprintf(stderr, "Your terminal doesn't support required features\n");
//        exit(1);
//    }
//}
//
//// 改进的背景检测函数
//bool is_dark_background() {
//    if (use_default_colors() != OK) {
//        return true;
//    }
//
//    // 更可靠的背景检测
//    const char* _term = getenv("TERM");
//    if (_term && (strstr(_term, "light") || strstr(_term, "Light"))) {
//        return false;
//    }
//
//    const char* colorfgbg = getenv("COLORFGBG");
//    if (colorfgbg) {
//        // 格式通常是 "foreground;background"
//        char* bg_str = strrchr(colorfgbg, ';');
//        if (bg_str) {
//            bg_str++;
//            int bg = atoi(bg_str);
//            // 深色背景的常见值：0, 1, 2, 4, 8
//            if (bg < 8 && bg != 7) { // 7 通常是浅灰色
//                return true;
//            }
//        }
//    }
//
//    return true; // 默认深色背景
//}
//
//// 颜色对定义 (已在外部初始化)
//enum ColorPairs {
//    CP_DEFAULT = 1,    // 默认文本
//    CP_THE_WORD,       // "the" 单词
//    CP_NORMAL_WORD,    // 普通单词
//    CP_SCROLLBAR,      // 滚动条指示器
//    CP_ERROR,          // 错误/警告
//    CP_STATUSBAR,      // 状态栏
//    CP_HOVER,          // 悬停效果
//    CP_TITLE,          // 标题
//    CP_SUBTITLE,       // 副标题
//    CP_BORDER          // 边框
//};
//
//typedef void (*ButtonCallback)(void);
//
//typedef struct {
//    const char *text;
//    ButtonCallback callback;
//    int x, y, width, height;
//    bool is_focused;
//    bool is_hovered;
//} Button;
//
//// 新的按钮绘制函数 - 无边框无背景，悬停时字体变亮
//void draw_button(Button *btn) {
//    if (btn->is_hovered || btn->is_focused) {
//        attron(COLOR_PAIR(7) | A_BOLD); // 悬停/焦点时使用高亮颜色
//    } else {
//        attron(COLOR_PAIR(3)); // 普通状态使用默认按钮颜色
//    }
//
//    // 居中显示按钮文本
//    int text_x = btn->x + (btn->width - strlen(btn->text)) / 2;
//    int text_y = btn->y + btn->height / 2;
//
//    mvaddstr(text_y, text_x, btn->text);
//
//    if (btn->is_hovered || btn->is_focused) {
//        attroff(COLOR_PAIR(7) | A_BOLD);
//    } else {
//        attroff(COLOR_PAIR(3));
//    }
//}
//
//// 改进的文本显示函数 - 每行都居中
//void display_centered_text(const char *text, int start_y, int max_width) {
//    char *copy = strdup(text);
//    char *line = strtok(copy, "\n"); // 支持手动换行符
//
//    int y = start_y;
//
//    while (line != NULL) {
//        // 去除行首尾空白
//        char *start = line;
//        char *end = line + strlen(line) - 1;
//        while (isspace(*start)) start++;
//        while (end > start && isspace(*end)) end--;
//        *(end + 1) = '\0';
//
//        int line_len = strlen(start);
//
//        // 如果行长度超过最大宽度，需要自动换行
//        if (line_len > max_width) {
//            char buffer[max_width + 1];
//            int pos = 0;
//
//            while (line_len > 0) {
//                int chunk_size = line_len > max_width ? max_width : line_len;
//                strncpy(buffer, start + pos, chunk_size);
//                buffer[chunk_size] = '\0';
//
//                // 尝试在最后一个空格处断开
//                if (chunk_size == max_width && !isspace(start[pos + chunk_size])) {
//                    char *last_space = strrchr(buffer, ' ');
//                    if (last_space) {
//                        *last_space = '\0';
//                        chunk_size = last_space - buffer;
//                    }
//                }
//
//                // 居中显示这一行
//                int text_x = (COLS - chunk_size) / 2;
//                mvaddstr(y, text_x, buffer);
//
//                y++;
//                pos += chunk_size;
//                line_len -= chunk_size;
//
//                // 跳过空格
//                while (isspace(start[pos])) pos++;
//            }
//        } else {
//            // 居中显示整行
//            int text_x = (COLS - line_len) / 2;
//            mvaddstr(y, text_x, start);
//            y++;
//        }
//
//        line = strtok(NULL, "\n");
//    }
//
//    free(copy);
//}
//
//// 新的配色初始化函数
//void init_adaptive_colors() {
//    start_color();
//    use_default_colors();
//
//    bool dark_bg = is_dark_background();
//
//    if (dark_bg) {
//        // 深色背景方案 - 更柔和的颜色
//        init_pair(1, COLOR_WHITE, -1);       // 默认文本
//        init_pair(2, COLOR_YELLOW, -1);      // 强调文本
//        init_pair(3, COLOR_CYAN, -1);        // 普通按钮
//        init_pair(4, COLOR_GREEN, -1);       // 成功状态
//        init_pair(5, COLOR_RED, -1);         // 错误/警告
//        init_pair(6, COLOR_BLACK, COLOR_CYAN); // 状态栏
//        init_pair(7, COLOR_WHITE, -1);       // 悬停效果 - 白色文字
//        init_pair(8, COLOR_MAGENTA, -1);     // 标题
//        init_pair(9, COLOR_GREEN, -1);       // 副标题
//        init_pair(10, COLOR_BLUE, -1);        // 边框（不再使用）
//    } else {
//        // 浅色背景方案 - 更高对比度
//        init_pair(1, COLOR_BLACK, -1);
//        init_pair(2, COLOR_BLUE, -1);
//        init_pair(3, COLOR_MAGENTA, -1);
//        init_pair(4, COLOR_GREEN, -1);
//        init_pair(5, COLOR_RED, -1);
//        init_pair(6, COLOR_WHITE, COLOR_BLUE);
//        init_pair(7, COLOR_BLUE, -1);         // 悬停效果 - 蓝色文字
//        init_pair(8, COLOR_BLUE, -1);         // 标题
//        init_pair(9, COLOR_MAGENTA, -1);      // 副标题
//        init_pair(10, COLOR_BLUE, -1);        // 边框（不再使用）
//    }
//}
//
//// 智能文本布局结构
//typedef struct {
//    char **lines;
//    int *line_widths;
//    int line_count;
//} TextLayout;
//
//// 创建菱形文本布局
//TextLayout create_diamond_text_layout(const char *text, int max_width, int min_width) {
//    // 复制文本以便处理
//    char *text_copy = strdup(text);
//    char *text_ptr = text_copy;
//
//    // 估计最大行数
//    int text_length = strlen(text);
//    int estimated_lines = text_length / (min_width / 2) + 5;
//    if (estimated_lines < 3) estimated_lines = 3;
//
//    // 分配内存
//    char **lines = malloc(estimated_lines * sizeof(char *));
//    int *line_widths = malloc(estimated_lines * sizeof(int));
//    int actual_lines = 0;
//
//    // 第一遍：分割文本为单词
//    char *words[text_length / 2 + 1];  // 最多每两个字符一个单词
//    int word_count = 0;
//
//    char *word = strtok(text_copy, " \n\t");
//    while (word != NULL && word_count < text_length / 2 + 1) {
//        words[word_count++] = word;
//        word = strtok(NULL, " \n\t");
//    }
//
//    // 第二遍：创建菱形布局
//    if (word_count > 0) {
//        // 计算每行目标宽度（菱形分布）
//        int current_word = 0;
//        int line_index = 0;
//        int max_line_width = 0;
//
//        while (current_word < word_count) {
//            // 计算当前行的目标宽度（使用正弦曲线）
//            float position = (float)line_index / (estimated_lines - 1);
//            int target_width;
//
//            if (estimated_lines <= 1) {
//                target_width = (min_width + max_width) / 2;
//            } else {
//                // 使用正弦函数创建平滑宽度变化
//                float width_factor = sin(M_PI * position);
//                target_width = min_width + (int)((max_width - min_width) * width_factor);
//            }
//
//            // 确保目标宽度在合理范围内
//            if (target_width < min_width) target_width = min_width;
//            if (target_width > max_width) target_width = max_width;
//
//            // 构建当前行
//            int current_width = 0;
//            char line_buffer[target_width + 1];
//            line_buffer[0] = '\0';
//            int words_in_line = 0;
//
//            // 添加单词直到达到目标宽度
//            while (current_word < word_count) {
//                char *next_word = words[current_word];
//                int word_len = strlen(next_word);
//                int space_needed = (words_in_line > 0) ? word_len + 1 : word_len;
//
//                // 检查是否还能添加这个单词
//                if (current_width + space_needed <= target_width) {
//                    if (words_in_line > 0) {
//                        strcat(line_buffer, " ");
//                        current_width++;
//                    }
//                    strcat(line_buffer, next_word);
//                    current_width += word_len;
//                    words_in_line++;
//                    current_word++;
//                } else {
//                    // 无法添加更多单词
//                    break;
//                }
//            }
//
//            // 保存这一行
//            if (current_width > 0) {
//                lines[actual_lines] = strdup(line_buffer);
//                line_widths[actual_lines] = current_width;
//
//                // 更新最大行宽
//                if (current_width > max_line_width) {
//                    max_line_width = current_width;
//                }
//
//                actual_lines++;
//                line_index++;
//
//                // 检查是否超出估计行数
//                if (actual_lines >= estimated_lines) {
//                    break;
//                }
//            }
//        }
//    }
//
//    free(text_copy);
//
//    // 返回布局结构
//    TextLayout layout = {
//        .lines = lines,
//        .line_widths = line_widths,
//        .line_count = actual_lines
//    };
//    return layout;
//}
//
//// 释放文本布局内存
//void free_text_layout(TextLayout layout) {
//    for (int i = 0; i < layout.line_count; i++) {
//        free(layout.lines[i]);
//    }
//    free(layout.lines);
//    free(layout.line_widths);
//}
//
//// 显示菱形文本布局并返回实际高度
//int display_diamond_text(const char *text, int start_y, int max_width, int min_width) {
//    // 创建文本布局
//    TextLayout layout = create_diamond_text_layout(text, max_width, min_width);
//
//    // 计算垂直位置
//    int screen_height = LINES;
//    int screen_width = COLS;
//
//    // 计算起始行（垂直居中）
//    int start_row = start_y + (screen_height - start_y - layout.line_count) / 3;  // 1/3位置
//
//    // 显示每一行（水平居中）
//    for (int i = 0; i < layout.line_count; i++) {
//        int line_len = strlen(layout.lines[i]);
//        int col_pos = (screen_width - line_len) / 2;
//        mvaddstr(start_row + i, col_pos, layout.lines[i]);
//    }
//
//    // 释放内存
//    free_text_layout(layout);
//
//    // 返回文本区域结束行
//    return start_row + layout.line_count;
//}
//
//// 计算按钮起始位置
//int calculate_button_position(int text_end_row, int button_height, int button_spacing, int button_count) {
//    int screen_height = LINES;
//    int total_button_height = button_count * button_height + (button_count - 1) * button_spacing;
//
//    // 方案1：文本下方有足够空间
//    if (text_end_row + 3 + total_button_height < screen_height - 2) {
//        return text_end_row + 3;  // 文本下方留3行空白
//    }
//
//    // 方案2：空间紧张但可容纳
//    if (text_end_row + 1 + total_button_height < screen_height - 2) {
//        return text_end_row + 1;  // 文本下方留1行空白
//    }
//
//    // 方案3：空间不足，在屏幕底部显示
//    return screen_height - 2 - total_button_height;
//}
//
//// 在template_ui函数中使用改进的布局
//int template_ui(const char *title, const char *content, const char *button_texts[4], ButtonCallback callbacks[4]) {
//    const int min_width = MIN_TERM_WIDTH;
//    const int min_height = MIN_TERM_HEIGHT;
//
//    // 检查终端尺寸
//    if (COLS < min_width || LINES < min_height) {
//        endwin();
//        fprintf(stderr, "Terminal size too small! Please resize to at least %dx%d\n",
//                min_width, min_height);
//        exit(1);
//    }
//
//    // 清屏
//    clear();
//
//    // 绘制标题栏
//    attron(COLOR_PAIR(8) | A_BOLD);
//    mvhline(0, 0, ' ', COLS); // 标题背景
//
//    // 居中显示主标题
//    int title_x = (COLS - strlen(title)) / 2;
//    mvaddstr(0, title_x, title);
//    attroff(COLOR_PAIR(8) | A_BOLD);
//
//    // 计算内容区域参数
//    int content_top = 2;  // 从第2行开始
//    int max_content_width = COLS * 0.75;  // 最大宽度为75%
//    int min_content_width = COLS * 0.35;  // 最小宽度为35%
//
//    // 显示内容文本（使用菱形布局）并获取结束行
//    attron(COLOR_PAIR(1)); // 使用默认文本颜色
//    int text_end_row = display_diamond_text(content, content_top, max_content_width, min_content_width);
//    attroff(COLOR_PAIR(1));
//
//    // 按钮参数
//    const int button_count = 4;
//    int button_height = 2;
//    int button_spacing = 1;
//    int button_width = 20; // 固定按钮宽度
//
//    // 计算按钮起始位置
//    int button_area_top = calculate_button_position(text_end_row, button_height, button_spacing, button_count);
//
//    // 创建垂直排列的按钮
//    Button buttons[button_count];
//    int current_y = button_area_top;
//
//    for (int i = 0; i < button_count; i++) {
//        buttons[i] = (Button){
//            .text = button_texts[i],
//            .callback = callbacks[i],
//            .x = (COLS - button_width) / 2, // 水平居中
//            .y = current_y,
//            .width = button_width,
//            .height = button_height,
//            .is_focused = false,
//            .is_hovered = false
//        };
//        current_y += button_height + button_spacing;
//    }
//
//    // 初始渲染按钮
//    for (int i = 0; i < button_count; i++) {
//        draw_button(&buttons[i]);
//    }
//
//    refresh();
//
//    // 主事件循环
//    MEVENT event;
//    int ch;
//    int result = -1;
//    bool running = true;
//    // 添加变量跟踪是否有焦点按钮
//    int focused_button = -1;
//
//    while (running && (ch = getch()) != KEY_F(1)) { // F1退出
//        int prev_focused = -1;
//        int prev_hovered = -1;
//
//        // 保存之前的状态
//        for (int i = 0; i < button_count; i++) {
//            if (buttons[i].is_focused) prev_focused = i;
//            if (buttons[i].is_hovered) prev_hovered = i;
//            buttons[i].is_hovered = false; // 重置悬停状态
//        }
//
//        switch (ch) {
//            case KEY_MOUSE:
//                if (getmouse(&event) == OK) {
//                    // 检查鼠标是否在按钮上
//                    for (int i = 0; i < button_count; i++) {
//                        if (event.x >= buttons[i].x && event.x < buttons[i].x + buttons[i].width &&
//                            event.y >= buttons[i].y && event.y < buttons[i].y + buttons[i].height) {
//                            buttons[i].is_hovered = true;
//
//                            // 处理点击事件
//                            if (event.bstate & BUTTON1_CLICKED) {
//                                if (buttons[i].callback) buttons[i].callback();
//                                result = i;
//                                running = false;
//                            }
//                        }
//                    }
//                }
//                break;
//
//            case KEY_UP:
//                if (focused_button < 0) {
//                    buttons[0].is_focused = true;
//                    focused_button = 0;
//                    prev_focused = 0;
//                }else{
//                    //                if (prev_focused > 0) {
//                    buttons[prev_focused].is_focused = false;
////                    prev_focused = ;
//                    buttons[(prev_focused-1<0)?(button_count-1):(prev_focused-1)].is_focused = true;
//                    //                }
//                }
//                break;
//
//            case KEY_DOWN:
//                if (focused_button < 0) {
//                    buttons[0].is_focused = true;
//                    focused_button = 0;
//                    prev_focused = 0;
//                }else{
//                    //                if (prev_focused < button_count - 1) {
//                    buttons[prev_focused].is_focused = false;
////                    prev_focused = ;
//                    buttons[(prev_focused+1>=button_count)?0:(prev_focused+1)].is_focused = true;
//                    //                }
//                }
//                break;
//
//            case '\n': // Enter键
//            case KEY_ENTER:
//                if (focused_button < 0) {
//                    buttons[0].is_focused = true;
//                    focused_button = 0;
//                }
//                if (prev_focused >= 0 && buttons[prev_focused].callback) {
//                    buttons[prev_focused].callback();
//                    result = prev_focused;
//                    running = false;
//                }
//                break;
//
//            case '\t': // Tab键
//                if (focused_button < 0) {
//                    buttons[0].is_focused = true;
//                    focused_button = 0;
//                    prev_focused = 0;
//                }
//                if (prev_focused >= 0) {
//                    buttons[prev_focused].is_focused = false;
//                    buttons[(prev_focused + 1) % button_count].is_focused = true;
//                }
//                break;
//
//            case 27: // ESC键
//                result = -1;
//                running = false;
//                break;
//        }
//
//        // 检查是否需要重绘按钮
//        bool need_redraw = false;
//        for (int i = 0; i < button_count; i++) {
//            if (buttons[i].is_focused != (i == prev_focused) ||
//                buttons[i].is_hovered != (i == prev_hovered)) {
//                need_redraw = true;
//                break;
//            }
//        }
//
//        // 重新绘制按钮
//        if (need_redraw) {
//            for (int i = 0; i < button_count; i++) {
//                draw_button(&buttons[i]);
//            }
//            refresh();
//        }
//    }
//
//    return result;
//}
//
//int N2_test() {
//    init_utf8();
//    init_adaptive_colors();
//
//    const char *title = "简洁居中布局";
//
//    // 多行内容文本（包含短行和长行）
//    const char *content =
//    "The greater part of the students congratulated themselves that they thus escaped the work of thinking and understanding the subject.";
//
//    const char *buttons[] = {
//        "anbdbds", "ansdnkd", "shdjj", "jsjsjs"
//    };
//
//    ButtonCallback callbacks[] = {
//        NULL, NULL, NULL, NULL
//    };
//
//    int result = template_ui(title, content, buttons, callbacks);
//
//    endwin();
//    return 0;
//}

#endif
