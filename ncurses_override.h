//
//  Untitled.h
//  test
//
//  Created by BoBo W on 2025/8/18.
//

// ncurses_override.h
#ifndef NCURSES_OVERRIDE_H
#define NCURSES_OVERRIDE_H

// 阻止系统 ncurses 被包含
#define __NCURSES_H
#define _NCURSES_H
#define _CURSES_H

// 重定向所有 ncurses 相关头文件到 Homebrew 版本
#pragma clang system_header
#include <ncurses.h>
#undef __NCURSES_H  // 允许后续包含

// 重定义所有系统可能包含的 ncurses 头文件
#define curses.h ncurses/ncurses.h
#define ncurses.h ncurses/ncurses.h
#define ncurses_dll.h ncurses/ncurses_dll.h
#define term.h ncurses/term.h
#define unctrl.h ncurses/unctrl.h
#define termcap.h ncurses/termcap.h
#define tic.h ncurses/tic.h

#endif
