// NAME:  lydir.h
// DESC:  lyra directory handler / wrapper for windows and linux (MacOs Later)

#ifndef LYDIR_H_
#define LYDIR_H_

#ifdef LYCONFIG
#include "LYCONFIG"
#endif // LYCONFIG

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __linux // IF USING LINUX
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif

#ifdef _WIN32 // IF USING WINDOWS
#include <windows.h>
#endif // _WIN32

typedef enum {
    LYDIR_FILE,
    LYDIR_DIR,
    LYDIR_LINK
}LYDIR_FILETYPE;

// Lyra Directories
typedef struct{
    char path[128];
#ifdef _WIN32
    WIN32_FIND_DATA data;
    HANDLE handle;
    int8_t state: 1;
#endif // _WIN32
#ifdef __linux
    struct dirent* data;
    DIR* handle;
    int dfd;
#endif // __linux
    char* fname;
    LYDIR_FILETYPE ftype;
}lydir;

// Lyra Directory entries
typedef struct {
    char* name;
}lydirent;


void
lydir_opendir(lydir* ld, char* path);

int
lydir_readdir(lydir* ld);

void
lydir_closedir(lydir* ld);

void
lydir_mkdir(char* name);

void
lydir_rmdir(char* name);

#endif // LYDIR_H_


#ifdef LYDIR_IMPL_
void
lydir_opendir(lydir* ld, char* path){
    int pl = strlen(path);
    if (pl > 128){ // 128 == path max len
        fprintf(stderr, "LYDIR ERROR: Path Terlalu Panjang\n");
        exit(120);
    }
    memcpy(ld->path, path, pl + 1);
    
    
#ifdef __linux
    ld->handle = opendir(ld->path);
    if (ld->handle == NULL){
        fprintf(stderr, "LYDIR ERROR: dirent Gagal Open Directory\n");
        exit(120);
    }
    ld->dfd = dirfd(ld->handle);
#endif // __linux
}

int
lydir_readdir(lydir* ld){
#ifdef _WIN32
    if (ld->state == 0) {
        char pattern[sizeof(ld->path) + 2];
        size_t len = strlen(ld->path);
        
        const char *sep = (len > 0 &&
                           (ld->path[len-1] == '\\' || ld->path[len-1] == '/'))
            ? "" : "\\";
        
        snprintf(pattern, sizeof(pattern), "%s%s*", ld->path, sep);
        ld->handle = FindFirstFileA(pattern, &ld->data);
        if (ld->handle == INVALID_HANDLE_VALUE) {
            fprintf(stderr, "LYDIR ERROR: FindFirstFileA failed (%lu)\n",
                    (unsigned long)GetLastError());
            exit(120);
        }
        ld->state = 1;
    }
    else {
        if (!FindNextFileA(ld->handle, &ld->data)) {
            DWORD err = GetLastError();
            if (err != ERROR_NO_MORE_FILES) {
                fprintf(stderr, "LYDIR ERROR: FindNextFileA failed (%lu)\n",
                        (unsigned long)err);
            }
            return 0;
        }
    }
    
    ld->fname = ld->data.cFileName;
    if (ld->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        ld->ftype = LYDIR_DIR;
    else
        ld->ftype = LYDIR_FILE;
    
    return 1;
#endif
    
#ifdef __linux 
    if (ld->data = readdir(ld->handle)) {
        ld->fname = ld->data->d_name;
        struct stat buffer;
        if (fstatat(ld->dfd, ld->data->d_name, &buffer, AT_SYMLINK_NOFOLLOW) == -1) {
            perror("LYDIR ERROR: dirent opendir fstatat| ");
            return 2; // 2 means continue
        }
        if (S_ISDIR(buffer.st_mode)){
            ld->ftype = LYDIR_DIR;
        } else if (S_ISREG(buffer.st_mode)){
            ld->ftype = LYDIR_FILE;
        } else if (S_ISLNK(buffer.st_mode)){
            ld->ftype = LYDIR_LINK;
        }
        return 1;
    };
    return 0;
#endif // __linux 
}

void
lydir_closedir(lydir* ld){
#ifdef _WIN32
    FindClose(ld->handle);
#endif // _WIN32
    
#ifdef __linux
    closedir(ld->handle);
#endif // __linux
}

void
lydir_mkdir(char* name);

void
lydir_rmdir(char* name);
#endif // LYDIR_IMPL_