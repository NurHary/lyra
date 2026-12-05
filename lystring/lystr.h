// NAME:  lystr.h
// DESC:  Lyra Strings With Small String Optimization
//        and written length with offset values.

//~ NOTE(KillingWhales): Next To Do
// PART(KillingWhales): Implementation Function
// TODO(KillingWhales): Macros Config Tambahan serta standarisasi macros config
// TODO(KillingWhales): Test On Windows and cpp compilers
//~ END OFNOTE(KillingWhales) (30-09-2026)

#if (__STDC_VERSION__ <= 199900l)
#error "lyra library can only be used on std c >= 99"
#endif

#ifndef LYSTR_H_
#define LYSTR_H_

//~ SEGMENT CONFIGURATION

#define LYSTR_VER_ 0.02f // (05-12-2026)

#ifdef LYCONFIG
#include LYCONFIG
#endif // LYCONFIG

#ifndef LYSTRC_SSOMINSZS
#define LYSTRC_SSOMINSZS 8
#endif // LYSTRC_SSOMINSZS

#ifndef LYSTRC_ALLOCATOR
#define LYSTRC_ALLOCATOR malloc
#endif // LYSTRC_ALLOCATOR

#ifndef LYSTRC_FREE
#define LYSTRC_FREE free
#endif // LYSTRC_FREE

#if !defined(LYC_USEARENA) || !defined(LYSTRC_USEARENA)
// TODO(KillingWhales))
#else
// TODO(KillingWhales)
#endif // defined(LYC_USEARENA) || defined(LYSTRC_USEARENA)

//~ SEGMENT: STRUCT DECLARATION

#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <ctype.h>

// Small String Optimized Static Strings 
typedef struct lystr{
	union {
		char sml[8];
		char* lng;
	}str;
	size_t count, offset; 
	const size_t cap;
	int8_t islong : 1; // apabila ada tambahan field lagi
}lystr;


//~ SEGMENT: FUNCTION DECLARATION

//! Create new strings with value of (*s). 
//! NOTES: this will automatically assign with the zero termination
lystr
lystr_new(const char* s);

//! Create New Strings from (*s) with predeetrmined (len).
//! NOTES: len must be + 1 if len not with the zero termination
lystr
lystr_newlen(const char* s, size_t len);

//! Create str where the values copy from (*str) with (toffset) as offset of new string and (tcount) as count of new strings, 
//! if (*str) .islong, then this didn't allocate.
lystr
lystr_fromstr(lystr* str, size_t toffset, size_t tcount);


char*
lystr_access(lystr* str);

//! Slices (*str) with value of (l) for left and (r) for right
void
lystrSlices(lystr* str, int l, int r);

//! Trim (*str) from space [isspace()] from left and right
void
lystrTrim(lystr* str);

//! Split (*str) with (sep) as splittimg point, return *trimmed* lystr
//! after the (sep) while the (*str) will max to the (sep) position
lystr
lystrSplit(lystr* str, char sep);

//! Split (*str) with (sep) as splittimg point, return *trimmed* lystr
//! start at 0 before (sep) while the (*str) will start after (sep) position
lystr
lystrSplitR(lystr* str, char sep, char p);

//! split string (*str) and (sep) as seperator then make list of lystr
//! based on how many (sep) encountered
lystr*
lystrSplitMulti(lystr* str, char sep, size_t rlen);

//! Free 
void
lystr_multifree(lystr* str, size_t amnt);

void
lystr_free(lystr* str);


#endif // LYSTR_H_

//~ SEGMENT: STRUCT AND DECLARATION
#ifdef LYSTR_IMPL_

#if defined(LYSTRC_USEARENA) || defined(LYC_USEARENA)

#else // !LYSTRC_USEARENA || !LYC_USEARENA

lystr
lystr_new(const char* s){
	int32_t len = strlen(s);
	lystr ret = {0, .count = len+1, .cap =len+1, .offset=0, .islong=0};
	if (len + 1 < 8){
		memcpy(ret.str.sml, s, len+1);
	} else{
		ret.islong = 1;
		char* loc = malloc(sizeof(char)*(len+1));
		memcpy(loc, s, len+1);
		ret.str.lng = loc;
	}
	return ret;
}

lystr
lystr_newlen(const char* s, size_t len){
	lystr ret = {0, .count= len+1, .cap = len+1, .offset=0, .islong=0};
	if (len < 8){
		memcpy(ret.str.sml, s, len);
	} else{
		ret.islong = 1;
		char* loc = malloc(sizeof(char)*(len));
		memcpy(loc, s, len);
		ret.str.lng = loc;
	}
	return ret;
}

lystr
lystr_fromstr(lystr* str, size_t toffset, size_t tcount){
	fprintf(stderr, "FROM STR: %lu %lu %lu\n", tcount, toffset, str->cap);
	if (toffset >= str->cap) return (lystr) {0};
	lystr ret = {0, .count = tcount, .offset = toffset, .cap = str->cap};
	
	if (str->islong){
		ret.islong = 1;
		ret.str.lng = str->str.lng;
	} else{
		memcpy(ret.str.sml, str->str.sml + toffset, tcount);
	}
	return ret;
}

inline char*
lystr_access(lystr* str){
	return (str->islong) ? str->str.lng + str->offset : str->str.sml + str->offset;
}


void
lystrSlices(lystr* str, int l, int r){
	if (l > str->count || r > str->count - l)
        return;
	str->offset += l;
	str->count -= l + r;
}


void
lystrTrim(lystr* str){
	if (str->islong){
		while (str->count && isspace(*(str->str.lng + str->offset)))
			lystrSlices(str, 1, 0);
		
		while (str->count && (isspace(*(str->str.lng + str->offset + str->count - 1)) || *(str->str.lng + str->offset + str->count - 1) == '\0'))
			lystrSlices(str, 0, 1);
		
		return;
	}else{
		fprintf(stderr, "SMOLLLL TRIMMM\n");
		while (str->count && isspace(*(str->str.sml + str->offset)))
			lystrSlices(str, 1, 0);
		
		while (str->count && (isspace(*(str->str.sml + str->offset + str->count - 1)) || *(str->str.sml + str->offset + str->count - 1) == '\0'))
			lystrSlices(str, 0, 1);
		
		
	}
	
	/* 
	int i = 0;
	fprintf(stderr, "TRIM: %s, %c\n", data);
	
	while(str->count && isspace(data[i])){
		fprintf(stderr, "CALL TRIM LEFT\n");
		lystrSlices(str, 1, 0);
		++i;
	}
	
	fprintf(stderr, "TEST: %s\n", data + str->count);
	while(str->count && isspace(data[str->count - 1])){
		fprintf(stderr, "CALL TRIM RIGHT\n");
		lystrSlices(str, 0, 1);
	} */
}

lystr
lystrSplit(lystr* str, char sep){
	char* data = lystr_access(str);
	size_t fallbackoff = str->offset, fallbackcnt = str->count;
	
	while(str->count && data[str->offset] != sep){
		lystrSlices(str, 1, 0);
	}
	
	if (str->count == 0) {
		str->offset = fallbackoff;
		str->count = fallbackcnt;
		return (lystr){0}; // return 0, and revert change from str
	}
	
	fprintf(stderr, "SPLIT RET: tcount: %d\n", fallbackcnt - str->offset);
	lystr ret = lystr_fromstr(str, str->offset + 1, fallbackcnt - str->offset - 1); // count is with \0
	
	str->count = str->offset;
	str->offset = fallbackoff;
	return ret;
}


lystr
lystrSplitR(lystr* str, char sep, char p){
}


lystr*
lystrSplitMulti(lystr* str, char sep, size_t rlen){
}

void
lystr_multifree(lystr* str, size_t amnt){
}

void
lystr_free(lystr* str){
	if (str->islong)
		LYSTRC_FREE(str->str.lng); // TODO(KillingWhales) LYSTR_FREE
}
#endif // LYC_USEARENA || LYSTRC_USEARENA

#endif // LYSTR_IMPL_
