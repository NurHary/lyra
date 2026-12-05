// NAME:  lydir.h
// DESC:  lyra directory handler / wrapper for windows and linux (MacOs Later)

//~ NOTES(KillingWhales): Next To Do
// TODO(KillingWhales): Add More info on lydir for examples:
// 1. Hidden Files
// 2. File Extensions
// 3. Last Edited
// 4. ETC
// TODO(KillingWhales): Add Implementaton For Macos (Posix or non)
// TODO(KillingWhales): Fungsi Get Full Path
// TODO(KillingWhales): Meningkatkan Dokumentasi
//~ END OF NOTES(KillingWhales) (30-09-2026)

#ifndef LYDIR_H_
#define LYDIR_H_

#define ___LYDIR_VER___ 0.01f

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

// TODO: Menambahkan Atribut - Atribut lainnya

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
    char* fext; // TO IMPLEMENT
    LYDIR_FILETYPE ftype;
    int8_t ok: 3;
    int8_t is_hidden : 1; // TO IMPLEMENT
}lydir;


void
lydir_opendir(lydir* ld, char* path);

void
lydir_readdir(lydir* ld);

void
lydir_closedir(lydir* ld);

void
lydir_mkdir(char* name);

void
lydir_rmdir(char* name);

void
lydir_getffilepath(lydir* ld, char* buf);

void
lydir_getfdirpath(lydir* ld, char* buf);

int
lydir_isfileexist(lydir* ld, const char* file);

void
lydir_searchfile(lydir* ld, const char* file);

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

void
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
            ld->ok = 0
                return;
        }
    }
    
    ld->fname = ld->data.cFileName;
    if (ld->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        ld->ftype = LYDIR_DIR;
    else
        ld->ftype = LYDIR_FILE;
    
    ld->ok = 1;
    return;
#endif // _WIN32
    
#ifdef __linux 
    if (ld->data = readdir(ld->handle)) {
        ld->fname = ld->data->d_name;
        struct stat buffer;
        if (fstatat(ld->dfd, ld->data->d_name, &buffer, AT_SYMLINK_NOFOLLOW) == -1) {
            perror("LYDIR ERROR: dirent opendir fstatat| ");
            ld->ok = 2; // 2 means continue
            return; 
        }
        if (S_ISDIR(buffer.st_mode)){
            ld->ftype = LYDIR_DIR;
        } else if (S_ISREG(buffer.st_mode)){
            ld->ftype = LYDIR_FILE;
        } else if (S_ISLNK(buffer.st_mode)){
            ld->ftype = LYDIR_LINK;
        }
        ld->ok = 1;
        return;
    };
    ld->ok = 0;
    return;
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