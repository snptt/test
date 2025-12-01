//
//  S.h
//  test
//
//  Created by BoBo W on 2025/7/31.
//

#ifndef S_H
#define S_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <time.h>
#include <ctype.h>
#include <sys/stat.h>
#include <limits.h>

//#define MAX_WORDS 100000
#define MAX_WORD_LEN 100
#define MAX_RESULTS_S 6
#define MAX_EDIT_DISTANCE 2

typedef struct {
    wchar_t *word;
    int frequency;
    unsigned long length;
} WordInfo;

typedef struct {
    wchar_t ch;
    struct TrieNode *child;
} TrieChild;

typedef struct TrieNode {
    TrieChild *children;
    int child_count;
    int is_end;
    int word_index;
} TrieNode;

typedef struct {
    int word_index;
    int edit_distance;
    int prefix_match;
} FuzzyMatch;

typedef struct {
    WordInfo *dictionary;
    int word_count;
    TrieNode *trie_root;
    char fuzzy_search[MAX_RESULTS_S][MAX_WORD_LEN];
    char content[MAX_RESULTS_S*MAX_WORD_LEN];
} SRes;

TrieNode *create_trie_node(void) {
    TrieNode *node = (TrieNode *)malloc(sizeof(TrieNode));
    if (!node) {
        perror("create_trie_node: malloc failed");
        return NULL;
    }
    
    node->children = NULL;
    node->child_count = 0;
    node->is_end = 0;
    node->word_index = -1;
    
    return node;
}

int find_child_index(TrieNode *node, wchar_t ch) {
    for (int i = 0; i < node->child_count; i++) {
        if (node->children[i].ch == ch) {
            return i;
        }
    }
    return -1;
}

void add_trie_child(TrieNode *node, wchar_t ch) {
    if (find_child_index(node, ch) >= 0) {
        return;
    }
    
    int new_count = node->child_count + 1;
    TrieChild *new_children = realloc(node->children, new_count * sizeof(TrieChild));
    if (!new_children) {
        perror("add_trie_child: realloc failed");
        return;
    }
    
    node->children = new_children;
    node->child_count = new_count;
    
    node->children[new_count - 1].ch = ch;
    node->children[new_count - 1].child = create_trie_node();
}

void trie_insert(TrieNode *root, const wchar_t *word, int word_idx) {
    if (!root) return;
    
    TrieNode *node = root;
    
    for (int i = 0; word[i] != L'\0'; i++) {
        wchar_t ch = word[i];
        int child_idx = find_child_index(node, ch);
        
        if (child_idx < 0) {
            add_trie_child(node, ch);
            child_idx = node->child_count - 1;
        }
        
        if (child_idx >= 0 && child_idx < node->child_count) {
            node = node->children[child_idx].child;
        } else {
            fprintf(stderr, "Invalid child index: %d\n", child_idx);
            return;
        }
    }
    
    node->is_end = 1;
    node->word_index = word_idx;
}

void serialize_trie(FILE *file, TrieNode *node) {
    if (!node || !file) return;
    
    fwrite(&node->child_count, sizeof(int), 1, file);
    fwrite(&node->is_end, sizeof(int), 1, file);
    fwrite(&node->word_index, sizeof(int), 1, file);
    
    if (node->child_count > 0) {
        for (int i = 0; i < node->child_count; i++) {
            fwrite(&node->children[i].ch, sizeof(wchar_t), 1, file);
        }
        
        for (int i = 0; i < node->child_count; i++) {
            serialize_trie(file, node->children[i].child);
        }
    }
}

void free_trie(TrieNode *node);

TrieNode *deserialize_trie(FILE *file) {
    if (!file) {
        fprintf(stderr, "deserialize_trie: NULL file pointer\n");
        return NULL;
    }
    
    // 检查是否到达文件末尾
    if (feof(file)) {
        fprintf(stderr, "deserialize_trie: reached end of file\n");
        return NULL;
    }
    
    TrieNode *node = create_trie_node();
    if (!node) {
        fprintf(stderr, "deserialize_trie: failed to create node\n");
        return NULL;
    }
    
    // 读取节点基本信息
    if (fread(&node->child_count, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "deserialize_trie: failed to read child_count\n");
        free(node);
        return NULL;
    }
    
    if (fread(&node->is_end, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "deserialize_trie: failed to read is_end\n");
        free(node);
        return NULL;
    }
    
    if (fread(&node->word_index, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "deserialize_trie: failed to read word_index\n");
        free(node);
        return NULL;
    }
    
    // 处理子节点
    if (node->child_count > 0) {
        node->children = malloc(node->child_count * sizeof(TrieChild));
        if (!node->children) {
            perror("deserialize_trie: malloc failed for children");
            free(node);
            return NULL;
        }
        
        // 读取所有子节点字符
        for (int i = 0; i < node->child_count; i++) {
            if (fread(&node->children[i].ch, sizeof(wchar_t), 1, file) != 1) {
                fprintf(stderr, "deserialize_trie: failed to read child char at index %d\n", i);
                
                // 清理已分配的子节点
                for (int j = 0; j < i; j++) {
                    if (node->children[j].child) {
                        free_trie(node->children[j].child);
                    }
                }
                free(node->children);
                free(node);
                return NULL;
            }
            // 暂时将子节点指针设为NULL
            node->children[i].child = NULL;
        }
        
        // 递归反序列化子节点
        for (int i = 0; i < node->child_count; i++) {
            node->children[i].child = deserialize_trie(file);
            if (!node->children[i].child) {
                fprintf(stderr, "deserialize_trie: failed to deserialize child %d\n", i);
                
                // 清理已分配的子节点
                for (int j = 0; j < i; j++) {
                    if (node->children[j].child) {
                        free_trie(node->children[j].child);
                    }
                }
                free(node->children);
                free(node);
                return NULL;
            }
        }
    }
    
    return node;
}

void free_trie(TrieNode *node) {
    if (!node) return;
    
    for (int i = 0; i < node->child_count; i++) {
        if (node->children[i].child) {
            free_trie(node->children[i].child);
        }
    }
    
    free(node->children);
    free(node);
}


// 用于比较函数的全局字典指针
static WordInfo *g_dictionary = NULL;

int min3(int a, int b, int c) {
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}

static void fuzzy_trie_search(TrieNode *node, const wchar_t *prefix, unsigned long prefix_len,
                             wchar_t *current_path, int depth,
                             int max_edits, const int *prev_row,
                             FuzzyMatch *results, int *result_count, int max_results)
{
    int curr_row[prefix_len+1];
    wchar_t c = current_path[depth-1];
    curr_row[0] = depth;
    int min_ed = curr_row[0];

    for (int j = 1; j <= prefix_len; j++) {
        int cost = (c == prefix[j-1]) ? 0 : 1;
        int deletion = prev_row[j] + 1;
        int insertion = curr_row[j-1] + 1;
        int substitution = prev_row[j-1] + cost;
        curr_row[j] = min3(deletion, insertion, substitution);
        if (curr_row[j] < min_ed) min_ed = curr_row[j];
    }

    if (node->is_end) {
        int ed = curr_row[prefix_len];
        if (ed <= max_edits) {
            int prefix_match = 0;
            for (int i = 0; i < depth && i < prefix_len; i++) {
                if (current_path[i] == prefix[i]) {
                    prefix_match++;
                } else {
                    break;
                }
            }

            if (*result_count < max_results) {
                results[*result_count].word_index = node->word_index;
                results[*result_count].edit_distance = ed;
                results[*result_count].prefix_match = prefix_match;
                (*result_count)++;
            } else {
                int worst_index = -1;
                int worst_edit = -1;
                int worst_prefix = INT_MAX;
                for (int i = 0; i < max_results; i++) {
                    if (results[i].edit_distance > worst_edit ||
                        (results[i].edit_distance == worst_edit && results[i].prefix_match < worst_prefix)) {
                        worst_index = i;
                        worst_edit = results[i].edit_distance;
                        worst_prefix = results[i].prefix_match;
                    }
                }
                if (ed < worst_edit || (ed == worst_edit && prefix_match > worst_prefix)) {
                    results[worst_index].word_index = node->word_index;
                    results[worst_index].edit_distance = ed;
                    results[worst_index].prefix_match = prefix_match;
                }
            }
        }
    }

    if (min_ed <= max_edits) {
        for (int i = 0; i < node->child_count; i++) {
            wchar_t child_char = node->children[i].ch;
            if (depth < MAX_WORD_LEN - 1) {
                current_path[depth] = child_char;
                fuzzy_trie_search(node->children[i].child, prefix, prefix_len, current_path, depth+1,
                                 max_edits, curr_row, results, result_count, max_results);
            }
        }
    }
}

int compare_matches(const void *a, const void *b) {
    const FuzzyMatch *ma = (const FuzzyMatch *)a;
    const FuzzyMatch *mb = (const FuzzyMatch *)b;
    
    if (ma->edit_distance == 0 && mb->edit_distance != 0) return -1;
    if (mb->edit_distance == 0 && ma->edit_distance != 0) return 1;
    
    if (ma->prefix_match != mb->prefix_match) {
        return mb->prefix_match - ma->prefix_match;
    }
    
    if (ma->edit_distance != mb->edit_distance) {
        return ma->edit_distance - mb->edit_distance;
    }
    
    return g_dictionary[mb->word_index].frequency - g_dictionary[ma->word_index].frequency;
}

int fuzzy_prefix_search(TrieNode *trie_root, WordInfo *dictionary, const wchar_t *prefix, FuzzyMatch *results, int max_results) {
    if (!prefix || !*prefix) return 0;
    
    unsigned long prefix_len = wcslen(prefix);
    if (prefix_len > MAX_WORD_LEN) {
        prefix_len = MAX_WORD_LEN;
    }
    
    wchar_t *current_path = (wchar_t *)malloc(MAX_WORD_LEN * sizeof(wchar_t));
    if (!current_path) return 0;
    wmemset(current_path, 0, MAX_WORD_LEN);
    
    int result_count = 0;

    int *prev_row = (int *)malloc((prefix_len+1) * sizeof(int));
    if (!prev_row) {
        free(current_path);
        return 0;
    }

    for (int j = 0; j <= prefix_len; j++) {
        prev_row[j] = j;
    }

    for (int i = 0; i < trie_root->child_count; i++) {
        wchar_t c = trie_root->children[i].ch;
        current_path[0] = c;
        fuzzy_trie_search(trie_root->children[i].child, prefix, prefix_len, current_path, 1,
                         MAX_EDIT_DISTANCE, prev_row, results, &result_count, max_results);
    }

    free(prev_row);
    free(current_path);

    if (result_count > 0) {
        // 使用全局变量传递字典给比较函数
        g_dictionary = dictionary;
        qsort(results, result_count, sizeof(FuzzyMatch), compare_matches);
        g_dictionary = NULL; // 重置全局变量
    }

    return result_count;
}

int load_index(const char *idx_file, WordInfo **dictionary, int *word_count_ptr, TrieNode **trie_root_ptr) {
    FILE *file = fopen(idx_file, "rb");
    if (!file) {
        perror("Cannot open index file");
        return 0;
    }
    
    if (fread(word_count_ptr, sizeof(int), 1, file) != 1) {
        perror("Failed to read word_count");
        fclose(file);
        return 0;
    }
    
    *dictionary = (WordInfo *)malloc(*word_count_ptr * sizeof(WordInfo));
    if (!*dictionary) {
        perror("Dictionary allocation failed");
        fclose(file);
        return 0;
    }
    
    for (int i = 0; i < *word_count_ptr; i++) {
        int len;
        if (fread(&len, sizeof(int), 1, file) != 1) {
            fprintf(stderr, "Failed to read word length for word %d\n", i);
            goto read_error;
        }
        
        if (len <= 0 || len >= MAX_WORD_LEN) {
            fprintf(stderr, "Invalid word length: %d for word %d\n", len, i);
            goto read_error;
        }
        
        (*dictionary)[i].word = (wchar_t *)malloc((len + 1) * sizeof(wchar_t));
        if (!(*dictionary)[i].word) {
            perror("Word allocation failed");
            goto read_error;
        }
        
        if (fread((*dictionary)[i].word, sizeof(wchar_t), len, file) != (size_t)len) {
            fprintf(stderr, "Failed to read word data for word %d\n", i);
            free((*dictionary)[i].word);
            goto read_error;
        }
        (*dictionary)[i].word[len] = L'\0';
        
        if (fread(&(*dictionary)[i].frequency, sizeof(int), 1, file) != 1) {
            fprintf(stderr, "Failed to read frequency for word %d\n", i);
            free((*dictionary)[i].word);
            goto read_error;
        }
        if (fread(&(*dictionary)[i].length, sizeof(int), 1, file) != 1) {
            fprintf(stderr, "Failed to read length for word %d\n", i);
            free((*dictionary)[i].word);
            goto read_error;
        }
    }
    
    // 在读取字典后获取当前位置
    long pos = ftell(file);
    printf("After reading dictionary, file position: %ld\n", pos);
    
    *trie_root_ptr = deserialize_trie(file);
    if (!*trie_root_ptr) {
        fprintf(stderr, "Trie deserialization failed\n");
        goto read_error;
    }
    
    // 检查是否成功读取整个文件
    fgetc(file); // 尝试读取一个字节
    if (!feof(file)) {
        fprintf(stderr, "Warning: did not reach end of index file\n");
    }
    
    fclose(file);
    printf("Index loaded from %s\n", idx_file);
    return 1;
    
read_error:
    perror("Read error");
    fclose(file);
    if (*dictionary) {
        for (int i = 0; i < *word_count_ptr; i++) {
            if ((*dictionary)[i].word) free((*dictionary)[i].word);
        }
        free(*dictionary);
        *dictionary = NULL;
    }
    *word_count_ptr = 0;
    return 0;
}

int autocomplete(const wchar_t * input, SRes * s, int max_results_num, FuzzyMatch * results) {
    wchar_t prefix[MAX_WORD_LEN];

    size_t len = wcslen(input);
    if(len>=MAX_WORD_LEN)return 0;

    
    for (int i = 0; i < len; i++) {
        prefix[i] = towlower(input[i]);
    }
    prefix[len] = L'\0';
    
    int result_count = fuzzy_prefix_search(s->trie_root, s->dictionary, prefix, results, max_results_num);
    s->content[0] = '\0';
    for (int i = 0; i < result_count; i++) {
        char wb[MAX_WORD_LEN];
        wcstombs(wb, s->dictionary[results[i].word_index].word, MAX_WORD_LEN);
        snprintf(s->content, MAX_RESULTS_S*MAX_WORD_LEN, "%s\n%s",s->content,wb);
    }

    return result_count;
}

void free_dictionary(WordInfo *dictionary, int word_count) {
    if (!dictionary) return;
    
    for (int i = 0; i < word_count; i++) {
        if (dictionary[i].word) free(dictionary[i].word);
    }
    free(dictionary);
}

// 结构用于存储搜索状态
typedef struct {
    TrieNode *node;
    wchar_t *path;
    int depth;
} SearchState;

// 检查单词是否存在于Trie中
int trie_contains(TrieNode *root, const wchar_t *word) {
    if (!root || !word) return 0;
    
    TrieNode *node = root;
    for (int i = 0; word[i] != L'\0'; i++) {
        int idx = find_child_index(node, word[i]);
        if (idx < 0) return 0;
        node = node->children[idx].child;
        if (!node) return 0;
    }
    return node ? node->is_end : 0;
}

// 从指定节点生成随机单词
wchar_t *generate_random_word_from_node(TrieNode *node, int max_len) {
    if (!node) return NULL;
    
    wchar_t *buffer = malloc((max_len + 1) * sizeof(wchar_t));
    if (!buffer) return NULL;
    
    int len = 0;
    TrieNode *current = node;
    
    // 随机游走直到形成完整单词或达到最大长度
    while (current && len < max_len) {
        // 记录当前路径
        if (current->is_end && len > 0 && rand() % 4 == 0) {
            // 40%概率提前结束
            break;
        }
        
        if (current->child_count == 0) break;
        
        // 随机选择子节点
        int idx = rand() % current->child_count;
        buffer[len++] = current->children[idx].ch;
        current = current->children[idx].child;
    }
    
    buffer[len] = L'\0';
    
    // 确保生成的是有效单词
    if (len > 0 && current && current->is_end) {
        return buffer;
    }
    
    free(buffer);
    return NULL;
}

// 寻找路径上的变异点
int find_mutation_point(TrieNode *root, const wchar_t *word) {
    if (!root || !word || wcslen(word) == 0) return -1;
    
    TrieNode *current = root;
    int last_branch_point = -1;
    int len = (int) wcslen(word);
    
    for (int i = 0; i < len; i++) {
        int idx = find_child_index(current, word[i]);
        if (idx < 0) return i;  // 路径中断处
        
        // 记录有多于一个分支的位置
        if (current->child_count > 1) {
            last_branch_point = i;
        }
        
        current = current->children[idx].child;
        if (!current) return i + 1;
    }
    
    // 返回最后的分支点或单词末尾
    return (last_branch_point >= 0) ? last_branch_point : len - 1;
}

// 主函数：生成相似词
int generate_similar_words(TrieNode *root, const wchar_t *word,
                          wchar_t **results, int max_results) {
    if (!root || !word || max_results <= 0) return 0;
    
    srand(time(NULL));
    int found = 0;
    int word_len =(int) wcslen(word);
    
    // 方法1: 路径变异 - 在关键点改变路径
    int mutation_point = find_mutation_point(root, word);
    if (mutation_point >= 0) {
        // 到达变异点的路径
        TrieNode *current = root;
        wchar_t prefix[100] = {0};
        
        for (int i = 0; i < mutation_point; i++) {
            int idx = find_child_index(current, word[i]);
            if (idx < 0) break;
            
            prefix[i] = word[i];
            current = current->children[idx].child;
        }
        prefix[mutation_point] = L'\0';
        
        if (current) {
            // 尝试所有可能的分支
            for (int i = 0; i < current->child_count && found < max_results; i++) {
                // 跳过原始路径
                if (mutation_point < word_len &&
                    current->children[i].ch == word[mutation_point]) {
                    continue;
                }
                
                // 生成新路径
                wchar_t *new_word = generate_random_word_from_node(
                    current->children[i].child,
                    word_len + 10  // 允许稍长的单词
                );
                
                if (new_word) {
                    // 构建完整单词: 前缀 + 变异字符 + 新路径
                    int prefix_len =(int) wcslen(prefix);
                    int new_len =(int) wcslen(new_word);
                    wchar_t *full_word = malloc((prefix_len + 1 + new_len + 1) * sizeof(wchar_t));
                    
                    wcscpy(full_word, prefix);
                    full_word[prefix_len] = current->children[i].ch;
                    wcscpy(full_word + prefix_len + 1, new_word);
                    
                    // 添加到结果
                    if (wcscmp(full_word, word) != 0) {
                        results[found++] = full_word;
                    } else {
                        free(full_word);
                    }
                    
                    free(new_word);
                }
            }
        }
    }
    
    // 方法2: 子树嫁接 - 共享子树组合
    if (found < max_results) {
        // 寻找共享前缀的其他单词
        TrieNode *current = root;
        wchar_t common_prefix[100] = {0};
        int prefix_len = 0;
        
        for (int i = 0; i < word_len; i++) {
            int idx = find_child_index(current, word[i]);
            if (idx < 0) break;
            
            common_prefix[i] = word[i];
            current = current->children[idx].child;
            prefix_len++;
        }
        common_prefix[prefix_len] = L'\0';
        
        if (prefix_len > 0) {
            // 收集共享前缀的其他单词
            for (int attempt = 0; attempt < 50 && found < max_results; attempt++) {
                wchar_t *other_word = generate_random_word_from_node(root, word_len + 5);
                if (!other_word) continue;
                
                // 检查共享前缀长度
                int shared_len = 0;
                while (shared_len < prefix_len &&
                       shared_len < wcslen(other_word) &&
                       other_word[shared_len] == common_prefix[shared_len]) {
                    shared_len++;
                }
                
                // 确保有足够的共享部分
                if (shared_len < prefix_len / 2) {
                    free(other_word);
                    continue;
                }
                
                // 创建混合词: 原始词前半 + 其他词后半
                int mix_point = shared_len + rand() % (prefix_len - shared_len + 1);
                int new_len = mix_point + (int)wcslen(other_word + mix_point);
                
                wchar_t *mixed_word = malloc((new_len + 1) * sizeof(wchar_t));
                wcsncpy(mixed_word, word, mix_point);
                wcscpy(mixed_word + mix_point, other_word + mix_point);
                
                // 验证有效性
                if (wcscmp(mixed_word, word) != 0 &&
                    trie_contains(root, mixed_word)) {
                    results[found++] = mixed_word;
                } else {
                    free(mixed_word);
                }
                
                free(other_word);
            }
        }
    }
    
    // 方法3: 元音变换 - 适用于字母语言
    if (found < max_results && word_len > 3) {
        // 定义元音集合（可根据语言调整）
        const wchar_t vowels[] = L"aeiouAEIOU";
        const int vowel_count = wcslen(vowels);
        
        for (int attempt = 0; attempt < 20 && found < max_results; attempt++) {
            wchar_t *variant = wcsdup(word);
            if (!variant) continue;
            
            int changes = 0;
            
            // 随机变换1-2个元音
            for (int i = 0; i < 1 + rand() % 2; i++) {
                int pos = rand() % word_len;
                
                // 如果是元音则变换
                if (wcschr(vowels, variant[pos])) {
                    wchar_t new_vowel = vowels[rand() % vowel_count];
                    if (new_vowel != variant[pos]) {
                        variant[pos] = new_vowel;
                        changes++;
                    }
                }
            }
            
            // 验证结果
            if (changes > 0 && wcscmp(variant, word) != 0 &&
                trie_contains(root, variant)) {
                results[found++] = variant;
            } else {
                free(variant);
            }
        }
    }
    
    // 方法4: 随机前缀扩展 - 保证总能生成结果
    if (found < max_results) {
        int prefix_len = (word_len > 0) ? 1 : 0;
        wchar_t prefix[2] = {0};
        
        if (prefix_len > 0) {
            prefix[0] = word[0];
            prefix[1] = L'\0';
        }
        
        for (int attempt = 0; attempt < 30 && found < max_results; attempt++) {
            // 从根节点开始
            TrieNode *node = root;
            wchar_t buffer[100] = {0};
            int buf_len = 0;
            
            // 添加前缀（如果有）
            if (prefix_len > 0) {
                int idx = find_child_index(node, prefix[0]);
                if (idx < 0) continue;
                
                node = node->children[idx].child;
                buffer[buf_len++] = prefix[0];
            }
            
            // 随机扩展
            while (node && buf_len < 50) {
                if (node->is_end && buf_len > prefix_len &&
                    (buf_len > word_len || rand() % 3 == 0)) {
                    // 40%概率在有效单词处停止
                    break;
                }
                
                if (node->child_count == 0) break;
                
                int rand_idx = rand() % node->child_count;
                wchar_t ch = node->children[rand_idx].ch;
                node = node->children[rand_idx].child;
                buffer[buf_len++] = ch;
            }
            buffer[buf_len] = L'\0';
            
            // 验证单词
            if (buf_len > 0 && node && node->is_end &&
                wcscmp(buffer, word) != 0) {
                // 检查是否重复
                int duplicate = 0;
                for (int i = 0; i < found; i++) {
                    if (wcscmp(buffer, results[i]) == 0) {
                        duplicate = 1;
                        break;
                    }
                }
                
                if (!duplicate) {
                    results[found] = wcsdup(buffer);
                    if (results[found]) found++;
                }
            }
        }
    }
    
    return found;
}

// 释放结果内存
void free_similar_words(wchar_t **results, int count) {
    for (int i = 0; i < count; i++) {
        free(results[i]);
    }
}

SRes * iniSres(const char* S_index_path){
    setlocale(LC_ALL, "");
    SRes * res = calloc(1, sizeof(SRes));
    if(load_index(S_index_path, &res->dictionary, &res->word_count, &res->trie_root)){
        return res;
    }
    return NULL;
}

void cleanSres(SRes *res){
    free_trie(res->trie_root);
    free_dictionary(res->dictionary, res->word_count);
}

int fuzzy_S(SRes *res, const char* input){
    FuzzyMatch result[MAX_RESULTS_S];
    wchar_t wide_str[MAX_WORD_LEN];
    mbstowcs(wide_str, input, MAX_WORD_LEN);
    int n = autocomplete(wide_str, res, MAX_RESULTS_S, result);
    if(n<=0)return 0;
    for (int i=0; i<n; i++) {
        wcstombs(res->fuzzy_search[i],res->dictionary[result[i].word_index].word,MAX_WORD_LEN);
    }
    return n;
}

int simiG(const char * word, TrieNode *root, char result[3][MAX_WORD_LEN]) {
    wchar_t t[MAX_WORD_LEN];
    mbstowcs(t, word, MAX_WORD_LEN);

    wchar_t *similar_words[3] = {NULL};
    int found = generate_similar_words(root, t, similar_words, 3);
    
    if (found > 0) {
        for (int j = 0; j < found; j++) {
            wcstombs(result[j],similar_words[j],MAX_WORD_LEN);
        }
        free_similar_words(similar_words, found);
        return found;
    } else {
        return 0;
    }
}

#endif
