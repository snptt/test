//
//  main.c
//  dictionary
//
//  Created by BoBo W on 2025/6/23.
//
#include "ncurses_override.h"
#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include "he.h"
#include "Z.h"
#include "D.h"
#include "A.h"
#include "V.h"
#include "N.h"
#include "S.h"
#include "U.h"
//#define subtitle_idx_file "/Users/bobow/wp/res/subtitle_testing/index2.idx"
//#define subtitle_hash_file "/Users/bobow/wp/res/subtitle_testing/file_hash.mph"
//#define subtitle_source_file "/Users/bobow/wp/res/subtitle_testing/en-zh.txt/OpenSubtitles.en-zh.en"
//#define books_idx_file "/Users/bobow/wp/res/gutenberg/sentences_index.idx"
//#define books_hash_file "/Users/bobow/wp/res/gutenberg/file_hash.mph"
//#define books_source_file "/Users/bobow/wp/res/gutenberg/sentences.txt"
//#define dic_hash_file "/Users/bobow/Desktop/c++/test/dicc/file_hash.mph"
//#define dic_source_file "/Users/bobow/Desktop/c++/test/dicc/dic_file.bin"
//#define audio_rp "/Users/bobow/wp/res/pronn/VWLD.txt_res/"
//#define audio_idx_file "/Users/bobow/wp/res/pronn/index.idx"
//#define audio_hash_file "/Users/bobow/wp/res/pronn/file_hash.mph"
//#define audio_source_file "/Users/bobow/wp/res/pronn/VWLDc.txt"
//#define v_source_file "/Users/bobow/wp/res/vec_testing/wiki-news-300d-1M.vec"
//#define v_hash_file "/Users/bobow/wp/res/vec_testing/vec_hash.mph"
//#define s_index_file "/Users/bobow/wp/search/fuzzy_index.bin"
//#define userData_file "/Users/bobow/wp/dic/user_data.bin"

#define subtitle_idx_file "../res/subtitle_testing/index2.idx"
#define subtitle_hash_file "../res/subtitle_testing/file_hash.mph"
#define subtitle_source_file "../res/subtitle_testing/en-zh.txt/OpenSubtitles.en-zh.en"
#define books_idx_file "../res/gutenberg/sentences_index.idx"
#define books_hash_file "../res/gutenberg/file_hash.mph"
#define books_source_file "../res/gutenberg/sentences.txt"
#define dic_hash_file "../dic/file_hash.mph"
#define dic_source_file "../dic/dic_file.bin"
#define audio_rp "../res/pronn/VWLD.txt_res/"
#define audio_idx_file "../res/pronn/index.idx"
#define audio_hash_file "../res/pronn/file_hash.mph"
#define audio_source_file "../res/pronn/VWLDc.txt"
#define v_source_file "../res/vec_testing/wiki-news-300d-1M.vec"
#define v_hash_file "../res/vec_testing/vec_hash.mph"
#define s_index_file "../search/fuzzy_index.bin"
#define userData_file "../dic/user_data.bin"

typedef struct {
    ZRES *subtitle;
    ZRES *books;
    DRES *dic;
    ARES *audio;
    VRES *similar;
    SRes *search;
    URes *userData;
//    int32_t *Vdg;
//    const char **Vwordlist;
}Resources;
Resources resources;
void iniResources(void){
    resources.subtitle = iniZres(subtitle_hash_file, subtitle_idx_file, subtitle_source_file);
    resources.books = iniZres(books_hash_file, books_idx_file, books_source_file);
    resources.dic = iniDres(dic_hash_file, dic_source_file);
    resources.audio = iniARES(audio_rp, audio_idx_file, audio_hash_file, audio_source_file);
    resources.similar = iniVres(v_source_file, v_hash_file);
//    resources.Vwordlist = resources.dic->wordlist;
//    resources.Vdg = dg(resources.Vwordlist, resources.dic->hash, resources.similar->db.wordlist, resources.similar->db.hash, resources.similar->db.num_words);
//    printf("%s",resources.dic->wordlist[4]);
    resources.search = iniSres(s_index_file);
    resources.userData = iniURes(userData_file, resources.dic->wordlist, resources.dic->dic_file.header.num_words, resources.dic);
}
int getResources(const char *word){
    getZresValue(resources.subtitle, word);
    getZresValue(resources.books, word);
    getSound(resources.audio, word);
    getSimilar(resources.similar, word);
    return getDresValue(resources.dic, word);
}
void sp_print(char *s){
    int i=0;
    while (s[i]!='\0') {
        if(s[i]==LINE_BREAK)putchar('\n');
        else{
            putchar(s[i]);
        }
        i++;
    }
}
void ex_print(Glo *g){
    if(g==NULL)return;
    gloex **ex = g->exs;
    if(ex==NULL)return;
    printf("%d parts:\n",g->exsNum);
    int j=0;
    while (j<g->exsNum) {
        printf("Part %d: \n",j+1);
        if(ex[j]->pos>0)
        printf("%s\n",resources.dic->poslist[ex[j]->pos-1]);
        int k=0;
        while (k<ex[j]->num) {
        sp_print(ex[j]->para[k]);
            k++;
        }
        putchar('\n');
        j++;
    }
}
void resourcesTest(void){
//    playSound(resources.audio);
    printf("Testing...subtitle\n \"%s\"\n",resources.subtitle->value.sentence);
    printf("Testing...books\n \"%s\"\n",resources.books->value.sentence);
    
    const dicf *test = resources.dic->dic + resources.dic->value.n;
    Doutput *o = &resources.dic->value;
    printf("\"%s\" rank: %d TOTAL %d   SPOKEN %d    FICTION %d    MAGAZINE %d    NEWSPAPER %d   ACADEMIC %d\n",resources.dic->wordlist[resources.dic->value.n], test->rank,test->TOTAL,test->SPOKEN,test->FICTION,test->MAGAZINE,test->NEWSPAPER,test->ACADEMIC);
    printf("ETY: %s\n",o->ety);
    printf("\"%s\" has %d glo:\n",resources.dic->wordlist[resources.dic->value.n],o->gloNum);
    int i=0;
    while (i<o->gloNum) {
        printf("  glo %d from %s:\n",i,resources.dic->dic_file.header.sources[o->gloss[i]->sour]);
        ex_print(o->gloss[i]);
        i++;
    }
    printf("Similar: \n");
    for (int i=0; i<10; i++) {
        printf("  [%s]\n", resources.similar->output.wordstr[i]);
    }
//    Test T;
//    generate_test(resources.dic->wordlist[resources.dic->value.n], &T, 1, resources.books, resources.subtitle, resources.dic);
//    printf("T1: %s\n",T.T1.word_masked);
//    generate_test(resources.dic->wordlist[resources.dic->value.n], &T, 2, resources.books, resources.subtitle, resources.dic);
//    printf("T2: %s\n",T.T2.context_masked);
}
void cleanResourses(void){
    cleanURes(resources.userData);
    cleanZRES(resources.subtitle);
    cleanZRES(resources.books);
    cleanDres(resources.dic);
    cleanARES(resources.audio);
    cleanVres(resources.similar);
    cleanSres(resources.search);
    
//    free(resources.Vdg);
}



Tab * learn_ini_content(int *tab_num){
    if(resources.dic->value.gloNum==0){
        *tab_num=0;
        return NULL;
    }
    int n = resources.dic->value.gloss[0]->exsNum;
    if(n>MAX_TABS)n=MAX_TABS;
    Tab *tab = calloc(n, sizeof(Tab));
    for (int i=0; i<n; i++) {
        if(resources.dic->value.gloss[0]->exs[i]->pos>0){
            char *l = calloc(strlen(resources.dic->poslist[resources.dic->value.gloss[0]->exs[i]->pos-1])+1,sizeof(char));
            strcpy(l, resources.dic->poslist[resources.dic->value.gloss[0]->exs[i]->pos-1]);
            l[strlen(resources.dic->poslist[resources.dic->value.gloss[0]->exs[i]->pos-1])] = '\0';
            tab[i].label = l;
        }
        //        printf("%s\n",resources.dic->poslist[-1]);
        else if(resources.dic->value.gloss[0]->exs[i]->pos-1<0){
            int count = 0,l=0;
            if(resources.dic->value.content[i][0]=='-'&&resources.dic->value.content[i][1]=='-'&&resources.dic->value.content[i][2]=='-'&&resources.dic->value.content[i][3]=='-'&&resources.dic->value.content[i][4]=='-'&&resources.dic->value.content[i][5]=='\n'){
                count=6;
                l=6;
            }
            while (resources.dic->value.content[i][count]!='\n'&&resources.dic->value.content[i][count]!='\0') {
                count++;
            }
            count-=l;
            char *label = calloc(count+1, sizeof(char));
            int j=0;
            while (j<count) {
                label[j] = resources.dic->value.content[i][j+l];
                j++;
            }
            label[count] = '\0';
            tab[i].label = label;
        }
        tab[i].content_area.content = resources.dic->value.content[i];
//        tab[i].content_area.content = "\n2.resources.dic->value.content[i]\n1234abcdefg";
//        printf("\"%s\"\n",tab[i].content_area.content);
    }
    *tab_num = n;
    return tab;
}

void learn_cleanup_content(Tab *tabs, int tab_num){
    for (int i = 0; i < tab_num; i++) {
        free((void*)tabs[i].label);
//        free((void*)tabs[i].content_area.content);
        cleanup_content_area(&tabs[i].content_area);
    }
    free(tabs);
}

//Uen *ti;
int current;
char right_content[history_num*MAX_WORD_LEN];


//void pqPrint(void* data) {
//    printf("%d ", ((Uen*)data)-ti);
//    PRINT_TIME(((Uen*)data)->next_review);
//}

void review(void){
    int n = resources.userData->r_ent-resources.userData->ud.Ur;
    if(n<0||n>resources.userData->ud.wordNum)return;
    if(!getResources(resources.userData->ud.wordList_U[n])){
        
        int tab_num;
        Tab *tabs = learn_ini_content(&tab_num);
        int s=0;
        if(resources.subtitle->value.sentence[0]!='\0'){
            s = display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[n], "", tabs, tab_num, 0, resources.search, resources.dic->value.ety, resources.similar->output.content, resources.subtitle->value.sentence, right_content, resources.audio);
//                printf("%s\n",resources.userData->ud.wordList_U[learn]);
//                printf("%s\n",resources.similar->output.content);
//                printf("S: %s\n",resources.subtitle->value.sentence);
//                printf("%s\n",right_content);
//                display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[learn], "", tabs, tab_num, 0, resources.search, " ", "resources.similar->output.content", "resources.subtitle->value.sentence", "right_content");
            
        }else{
            s = display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[n], "", tabs, tab_num, 0, resources.search, resources.dic->value.ety, resources.similar->output.content, resources.books->value.sentence, right_content, resources.audio);
//                printf("%s\n",resources.userData->ud.wordList_U[learn]);
//                printf("%s\n",resources.similar->output.content);
//                printf("B: %s\n",resources.books->value.sentence);
//                printf("%s\n",right_content);
        }
//            printf("%s\n",resources.dic->value.ety);
//            sleep(1);
        learn_cleanup_content(tabs, tab_num);
        if(s){
            resources.userData->ud.Ur[n].flag=-1;
        }
    }
}

int main(int argc, const char * argv[]) {
//
//    setbuf(stdout, NULL);
    iniResources();
    
    
//    getResources("how");
//    for (int i=0; i<strlen(resources.dic->value.ety); i++) {
//        printf("%c\n",resources.dic->value.ety[i]);
//    }
    
//    getResources(resources.dic->wordlist[26203]);
//    resourcesTest();
//    int tab_num;
//    Tab *tabs = learn_ini_content(&tab_num);
    
    
//    ti = resources.userData->ud.Ur;
    
//    printf("%s\n",resources.dic->wordlist[18028]);
//    getResources("San Cristóbal");
//    printf("%d\n",resources.dic->value.gloNum);
//    char query[maxWordL];
//    while (1) {
//        printf("\nEnter word to search (or ':q' to quit): ");
//        if (!fgets(query, sizeof(query), stdin)) {
//            if (feof(stdin)) break;
//            continue;
//        }
//
//        size_t len = strlen(query);
//        if (len > 0 && query[len-1] == '\n') {
//            query[len-1] = '\0';
//            len--;
//        }
//
//        if (len == 0) continue;
//        if (strcmp(query, ":q") == 0) break;
//        sleep(1);
//        getResources(query);
//        resourcesTest();
//    }
//    int n = fuzzy_S(resources.search, "bio");
//    for (int i=0; i<n; i++) {
//        printf("%s\n",resources.search->fuzzy_search[i]);
//    }
    
//    NS_test(resources.search);
//    N_test(resources.search);
//    N1_test();
    
    
    
    current=resources.userData->ud.learn_history[history_num-1];
//    int count = 0;
    
    ncurses_ini();
    
//    Resting();
    START_LEARNING_TIME = time(NULL);
    
    const char* LT = getenv("LEARNING_TIME");
    if(LT){
        LEARNING_TIME = atoi(LT);
    }
    const char* RT = getenv("RESTING_TIME");
    if(RT){
        RESTING_TIME = atoi(RT);
    }
    
    while (!finish) {
        if(resting){
            START_RESTING_TIME = time(NULL);
            Resting();
            START_LEARNING_TIME = time(NULL);
            continue;
        }
        right_content[0]='\0';
        snprintf(right_content, sizeof(right_content), "%d learned\n%d need review2d\n", resources.userData->ud.learned,resources.userData->ud.tobereviewed2d);
        int learn = getLearn(&resources.userData->ud);
        if(learn==-1){
            int i=0,end=1;
            resources.userData->ud.learned = 0;
            while (i<resources.userData->ud.wordNum) {
                if(resources.userData->ud.Ur[i].flag>0)resources.userData->ud.learned++;
                if(resources.userData->ud.Ur[i].flag==0)end=0;
                i++;
            }
            if(end)break;
        }
//        printf("%d learning\n",learn);
        current = (current+1)%(history_num-1);
        resources.userData->ud.learn_history[current] = learn;
        for(int i=current,c=0;c<history_num;c++){
            if(resources.userData->ud.learn_history[i]!=-1)snprintf(right_content, history_num*MAX_WORD_LEN, "%s\n%s", right_content,resources.userData->ud.wordList_U[resources.userData->ud.learn_history[i]]);
//            if(resources.userData->ud.learn_history[i]!=-1)printf("%s\n",resources.userData->ud.wordList_U[resources.userData->ud.learn_history[i]]);
            i = (i-1)<0?history_num-2:i-1;
        }
//        printf("Learn:%d\n",learn);
//        printf("%d\n",count++);
        if(!getResources(resources.userData->ud.wordList_U[learn])){
            playSound(resources.audio);
            int tab_num;
            Tab *tabs = learn_ini_content(&tab_num);
            int s=0;
            s=rand()%2;
            if(resources.subtitle->value.sentence[0]!='\0'){
//                int word_count;
//                const char **words = generate_learned_words(resources.userData, &word_count);
//                for (int i=0; i<word_count; i++) {
//                    printf("%s\n",words[i]);
//                }
//                display_words_grid_fullscreen(resources.userData, NULL, "", resources.search->trie_root, 1);
                s = display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[learn], "", tabs, tab_num, 0, resources.search, resources.dic->value.ety, resources.similar->output.content, resources.subtitle->value.sentence, right_content, resources.audio);
//                printf("%s\n",resources.userData->ud.wordList_U[learn]);
//                printf("%s\n",resources.similar->output.content);
//                printf("S: %s\n",resources.subtitle->value.sentence);
//                printf("%s\n",right_content);
//                display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[learn], "", tabs, tab_num, 0, resources.search, " ", "resources.similar->output.content", "resources.subtitle->value.sentence", "right_content");
                
            }else{
                s = display_template_with_content(resources.userData, NULL, resources.userData->ud.wordList_U[learn], "", tabs, tab_num, 0, resources.search, resources.dic->value.ety, resources.similar->output.content, resources.books->value.sentence, right_content, resources.audio);
//                printf("%s\n",resources.userData->ud.wordList_U[learn]);
//                printf("%s\n",resources.similar->output.content);
//                printf("B: %s\n",resources.books->value.sentence);
//                printf("%s\n",right_content);
            }
//            printf("%s\n",resources.dic->value.ety);
//            sleep(1);
            learn_cleanup_content(tabs, tab_num);
            if(s){
                resources.userData->ud.Ur[learn].flag=-1;
            }
        }
        if(!finish){
            //        updateReviewQ(&resources.userData->ud, NULL);
//                    printf(" 1:\n");
//                    printQueue(resources.userData->ud.review, pqPrint);
            while (getReview(resources.userData)){
                //            printf("reviewing: %d\n",resources.userData->r_ent-resources.userData->ud.Ur);
                //            printf("size: %d\n",resources.userData->ud.review->size);
//                            printf(" 2:\n");
//                            printQueue(resources.userData->ud.review, pqPrint);
                if(is_before_tomorrow(resources.userData->r_ent->next_review)){
                    resources.userData->ud.tobereviewed2d--;
                }
                memsys_active_recall_test(resources.search, resources.userData, resources.books, resources.subtitle, resources.dic, resources.audio);
                //            updateReviewQ(&resources.userData->ud, resources.userData->r_ent);
                addReviewQ(&resources.userData->ud, resources.userData->r_ent);
                review();
//                            printf(" 3:\n");
//                            printQueue(resources.userData->ud.review, pqPrint);
                //            printf(" 1\n");
            }
            
            updateReviewQ(&resources.userData->ud, resources.userData->ud.Ur+learn);
            
        }
//        count++;
//        printf("%d learned\n",resources.userData->ud.learned);
//        printf("%d 2b reviewed 2d\n",resources.userData->ud.tobereviewed2d);
    }
//    printf("%f ",resources.userData->ud.currentLearningThreshold);
//    N_test(resources.userData, resources.search);
    ncurses_close();
    resources.userData->ud.learn_history[history_num-1] = current;
//    printf("%d\n",Testing2);
//    printf("%d\n",Testing);
//    printf("%s\n", resources.userData->ud.wordList_U[Testing]);
//    printf("%d\n", resources.userData->ud.Ur[Testing].flag);
    
    
    
//    int i=0;
//    while (i<resources.userData->ud.wordNum) {
//        if(resources.userData->ud.Ur[i].flag>0)printf("%d\n",i);
//        i++;
//    }
//    22871
//    23407
//    28201
//    31293
//    40837
//    48394
//    48856
//    50647
//    53899
//    55321
//    55345
//    56417
//    60018
//    62001
//    62670
//    63660
//    64113
//    64622
//    64890
    
//    printQueue(resources.userData->ud.review, pqPrint);
//    resources.userData->ud.Ur[48394].next_review+=31536000;
//    printQueue(resources.userData->ud.review, pqPrint);
//    updateReviewQ(&resources.userData->ud, &resources.userData->ud.Ur[48394]);
//    printQueue(resources.userData->ud.review, pqPrint);
     
     
//    int mode;
//    printManualQueue(resources.userData->ud.review, pqPrint);
//    printQueue(resources.userData->ud.review, pqPrint);
//    printf("%d %d\n",(Uen*)peek(resources.userData->ud.review, &mode)-resources.userData->ud.Ur,mode);
//    manualEnqueue(resources.userData->ud.review, resources.userData->ud.Ur+1);
//    printManualQueue(resources.userData->ud.review, pqPrint);
//    printQueue(resources.userData->ud.review, pqPrint);
//    printf("%d %d\n",(Uen*)peek(resources.userData->ud.review, &mode)-resources.userData->ud.Ur,mode);
    
    cleanResourses();
    return 0;
}

