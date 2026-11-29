#define LYCON_IMPL_
#include "lycon.h"

#include <windows.h>
#include <stdio.h>
#include <string.h>

int 
main() {
    lycon_testos();
    
    WIN32_FIND_DATAA data;
    HANDLE hfind = FindFirstFileA("lycon.h", &data);
    
    if (hfind == INVALID_HANDLE_VALUE) {
        perror("FindFirstFileA");
        return 1;
    }
    
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY){
            if (strcmp(data.cFileName, ".") == 0 | strcmp(data.cFileName, "..") == 0)
                continue;
            printf("[DIR]  %s\n", data.cFileName);
        }
        else
            printf("[FILE] %s\n", data.cFileName);
        
    } while (FindNextFileA(hfind, &data));
    
    /*
    while(FindNextFileA(hfind, &data)){
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            printf("<DIR>   %s\n", data.cFileName);
        else
            printf("<FILE>  %s\n", data.cFileName);
    }
*/
    
    FindClose(hfind);
    return 0;
}