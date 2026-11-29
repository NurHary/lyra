#define LYDIR_IMPL_
#include "lydir.h"

#include <stdio.h>

int 
main(){
    lydir ld = {0};
    lydir_opendir(&ld, ".");
    fprintf(stderr, "PATH: %s\n", ld.path);
    int ok = 0;
    while(ok = lydir_readdir(&ld)){
        if (ok == 1){
            switch (ld.ftype){
                case LYDIR_FILE:
                printf("FILE\t");
                break;
                case LYDIR_DIR:
                printf("DIR\t");
                break;
                case LYDIR_LINK:
                printf("LINK\t");
                break;
            }
            printf("%s\n", ld.fname);
        }
    }
    fprintf(stderr, "\n\nUJICOBA3 %d\n\n", ok);
    lydir_closedir(&ld);
    
}