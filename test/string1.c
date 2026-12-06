#include <stdio.h>

#define LYSTR_IMPL_
#include "../lystring/lystr.h"


int 
main(){
	
    fprintf(stderr, "STDC VER: %lu\n\n\n", __STDC_VERSION__);
    lystr str = lystr_new("Aku suka bokep, apakah kamu suka bokep");
	
	fprintf(stderr, "STRINGS: %.*s\n\n", (int)str.count, lystr_access(&str));
	
	lystr ostr = lystr_fromstr(&str, str.offset, str.count);
	lystr str2 = lystrSplitR(&str, ',');
	
	lystrTrim(&str);
	
	fprintf(stderr, "STRINGS2: %.*s\n", (int)str2.count, lystr_access(&str2));
	fprintf(stderr, "STRINGS: %.*s\n", (int)str.count, lystr_access(&str));
	
	
	lystr str3 = lystrSplit(&ostr, ',');
	lystrTrim(&str3);
	
	fprintf(stderr, "STRINGSO: %.*s\n", (int)ostr.count, lystr_access(&ostr));
	fprintf(stderr, "STRINGS3: %.*s\n", (int)str3.count, lystr_access(&str3));
	
	
}