// NAME:  lyret.h
// DESC:  Lyra return, wrapper to work around returning values
/* date = December 8th 2026 10:09 pm */

//~ NOTE(KillingWhales): 

//~ END OF NOTE(KillingWhales)


//~ SEGMENT: DOCUMENTATION & DOCUMENTATION CONVETION




//~ SEGMENT: PRELUDE
#if !defined(__STDC_VERSION__) && (__STDC_VERSION__ <= 199901L)
#error "lyra library can only be used on std c >= 99"
#endif

#ifndef LYRET_H_
#define LYRET_H_

#include <stdint.h>


//~ SEGMENT: STRUCT DECLARATION
enum LYRET_TYPE {
	LYRET_ERR, LYRET_RET
};

enum LYRET_ERRMSG{
	// TODO (KillingWhales): X MACROS
};
static char* lyret_errmsg[] = {}; // TODO (KillingWhales): X Macros 


// union val: union that might contain:
//     struct err: struct that contains
//                 enum msg  : error message, used on: LYRET_ERRMSG or lyret_errmsg to 
//                             determine error msg.
//                 int32_t fv: fallback values
//     void* ret s: return values
// enum type: note that lyerr is discriminated union
typedef struct {
	union {
		void* ret;
		struct {
			enum LYRET_TYPE msg;
			int32_t fv // fallback values;
		} err;
	} val;
	enum LYRET_TYPE type;
}lyret;

//~ SEGMENT: FUNCTION DECLARATION

lyret
lyret_newret(void* ret);

lyret
lyret_newerr(enum LYRET_ERRMSG err);

//! Function To Get The Values If Exist Or Get The Fallback Values
void
lyret_access(lyret* ret, void* dst, size_t szs);

void
lyretPrintMsg(lyret ret);




#endif //LYRET_H_
