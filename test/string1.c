#include <stdio.h>

#define LYSTR_IMPL_
#include "../lystrings/lystr.h"


int 
main(){
	lystr str = lystr_new("BOKEP KITA, SUKA BOKEPPPP   ");
	lystr smlstr = lystr_new("j   ");
	lystrTrim(&smlstr);
	
	fprintf(stderr, "HASIL: %.*s | %d\n\n", str.count, lystr_access(&str), str.count);
	
	lystr str2 = lystrSplit(&str, ',');
	lystrTrim(&str2);
	fprintf(stderr, "HASIL: %.*s | %d\n", str.count, lystr_access(&str), str.count);
	fprintf(stderr, "HASIL2: %.*s\n", str2.count, lystr_access(&str2));
}