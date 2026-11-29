// NAME: fl.c
// DESC: File list / Just normal ls
// NOTE: This may be used for scwr tool as File Buffer print

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FL_CLEARSCREEN "\033[2J"

struct ResizeArena{
    void* base, *cur;
    size_t count, cap;
    struct ResizeArena* pnext;
};

typedef struct ResizeArena ResizeArena;

typedef struct {
    int id;
    int val;
} ProcessCell;

ProcessCell
getMaxProcessCell(ProcessCell s[], int n);
void
lsd_count_sorting(ProcessCell ptr[], int n, int exp);
void
msd_radix_sort(ProcessCell ptr[], int n);

typedef struct {
    char** data;
    size_t count, cap;
}DynChar;

typedef struct {
    ProcessCell* data;
    size_t count, cap;
}DynInt;

void
RArenaInit(ResizeArena* arena, size_t amount);
void*
RArenaInsert(ResizeArena* arena, void*, size_t szs);
void
DyCharInit(DynChar* dychar, size_t amount);
void
DyCharInsert(DynChar* dychar, char* pos);
void
DyIntInit(DynInt* dyint, size_t amount);
void
DyIntInsert(DynInt* dyint, int pos, int val);

#define ARENA_BASE_SIZE 512

#define Flm_Init(arena, dychar, dyint) {	\
RArenaInit(&arena, ARENA_BASE_SIZE);			\
DyCharInit(&dychar, 32);			\
DyIntInit(&dyint, 32);			\
}


int
___compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int
main(int argc, char** argv){ // TODO IMPLEMENTATION FOR SORT MODEL
    
    DIR* fd;
    struct dirent* infiles;
    
    fd = opendir(".");
    if (fd == NULL){
        fprintf(stderr, "ERRROR 1\n");
        exit(1);
    }
    
    ResizeArena arena = {0};
    DynChar dychar = {0};
    DynInt dyint = {0};
    
    Flm_Init(arena, dychar, dyint);
    
    // printf(FL_CLEARSCREEN);
    
    int dfd = dirfd(fd);
    
    int id = 0;
    while (infiles = readdir(fd)){
        if (strcmp(infiles->d_name, ".") == 0) continue;
        struct stat buffer;
        if (fstatat(dfd, infiles->d_name, &buffer, AT_SYMLINK_NOFOLLOW) == -1) {
            perror("ERROR -1");
            continue;
        }
        char* tval = RArenaInsert(&arena, infiles->d_name, strlen(infiles->d_name) + 1);
        DyCharInsert(&dychar, tval);
        if (S_ISDIR(buffer.st_mode)){
            DyIntInsert(&dyint, id, 0);
        } else if (S_ISREG(buffer.st_mode)){
            DyIntInsert(&dyint, id, 1);
        } else if (S_ISLNK(buffer.st_mode)){
            DyIntInsert(&dyint, id, 2);
        }
        id++;
        
    }
    // TODO SORT AND PRINT
    msd_radix_sort(dyint.data, dyint.count);
    
    for (int i = 0; i < dychar.count; ++i){
        switch (dyint.data[i].val){
            case 0:
            printf("<DIR> ");
            break;
            case 1:
            printf("      ");
            break;
            case 2:
            printf("<LNK> ");
            break;
        }
        printf("\t%s\n", dychar.data[dyint.data[i].id]);
    }
    
    return 0;
}

void
RArenaInit(ResizeArena* arena, size_t amount){
    arena->base = malloc(amount);
    if (arena->base == NULL){
        fprintf(stderr, "Error Malloc Arena");
        exit(3);
    }
    arena->pnext = NULL;
    arena->cur = arena->base;
    arena->count = 0;
    arena->cap = amount;
}

void*
RArenaInsert(ResizeArena* arena, void* src, size_t szs){
    if (arena->count + szs > arena->cap){
        ResizeArena* tview = arena, *curview = arena->pnext;
        while(curview){
            tview = curview;
            curview = curview->pnext;
        }
        if (tview->count + szs > tview->cap){
            ResizeArena* tbase = malloc(sizeof(ResizeArena));
            if (tbase == NULL){
                fprintf(stderr, "Error Malloc New Arena\n");
                exit(4);
            }
            memset(tbase, 0, sizeof(ResizeArena));
            RArenaInit(tbase, ARENA_BASE_SIZE);
            tview->pnext = tbase;
            arena = tbase;
        }else{
            arena = tview;
        }
    }
    memcpy(arena->cur, src, szs);
    void* ret = arena->cur;
    arena->cur = (char*)arena->cur + szs;
    arena->count += szs;
    return ret;
}

void
DyCharInit(DynChar* dychar, size_t amount){
    dychar->data = malloc(sizeof(char*) * amount);
    if (dychar->data == NULL){
        fprintf(stderr, "Error Malloc Dychar");
        exit(3);
    }
    dychar->cap = amount;
}

void
DyCharInsert(DynChar* dychar, char* pos){
    if (dychar->count + 1 > dychar->cap){
        dychar->data = realloc(dychar->data, sizeof(char*) * dychar->cap * 1.5);
        if (dychar->data == NULL){
            fprintf(stderr, "Error Realloc Dychar");
            exit(4);
        }
        dychar->cap *= 1.5;
    }
    dychar->data[dychar->count++] = pos;
}

void
DyIntInit(DynInt* dyint, size_t amount){
    dyint->data = malloc(sizeof(ProcessCell) * amount);
    if (dyint->data == NULL){
        fprintf(stderr, "Error Malloc 1st Dyint");
        exit(3);
    }
    dyint->cap = amount;
}

void
DyIntInsert(DynInt* dyint, int pos, int val){
    if (dyint->count + 1 > dyint->cap){
        ProcessCell* tbase = realloc(dyint->data, sizeof(ProcessCell) * dyint->cap * 1.5);
        if (tbase == NULL){
            fprintf(stderr, "Error Realloc Dyint");
            exit(4);
        }
        dyint->data = tbase;
        dyint->cap *= 1.5;
    }
    ProcessCell cell = {pos, val};
    dyint->data[dyint->count++] = cell;
}


ProcessCell
getMaxProcessCell(ProcessCell s[], int n) {
    ProcessCell tmax = s[0];
    for (int idx = 0; idx < n; ++idx) {
        if (s[idx].val > tmax.val) {
            tmax = s[idx];
        }
    }
    return tmax;
}

int
getExpPorcessCell(int v) {
    int ret_val = 1;
    while (v > 10) {
        v = v / 10;
        ret_val *= 10;
    }
    return ret_val;
}

void
lsd_count_sorting(ProcessCell ptr[], int n, int exp) {
    int counting[10] = {0};
    ProcessCell output[n];
    
    for (int idx = 0; idx < n; idx++) {
        counting[(ptr[idx].val / exp) % 10]++;
    }
    
    for (int idx = 1; idx < 10; idx++) {
        counting[idx] += counting[idx - 1];
    }
    
    for (int idx = n - 1; idx >= 0; idx--) {
        int digit = (ptr[idx].val / exp) % 10;
        output[--counting[digit]] = ptr[idx];
    }
    
    for (int idx = 0; idx < n; idx++) {
        ptr[idx] = output[idx];
    }
}

void
msd_radix_sort(ProcessCell ptr[], int n) {
    if (n == 1) {
        return;
    }
    ProcessCell max_val = getMaxProcessCell(ptr, n);
    int max_exp = getExpPorcessCell(max_val.val);
    
    for (int exp = max_exp; exp > 0; exp /= 10) {
        // printf("INDEX: %i\n", exp);
        lsd_count_sorting(ptr, n, exp);
    }
}
