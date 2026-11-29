// Name:  lymat.h
// Desc:  Lymatrix library written by KillingWhales
// Auth:  KillingWhales (Nur Hary)
// Stat:  On Development
// Targ:  Complete and SIMD

#ifndef LYMAT_H_
#define __LYMAT_VERSION__ 0.01

#include <stddef.h>

#ifndef LYVECTOR_STRUCT_
#define LYVECTOR_STRUCT_VER 0.01f
// Data Declarations //
typedef union {
  struct {
    float x, y;
  };
  float e[2];
} v2;

typedef union {
  struct {
    float x, y, z;
  };
  float e[3];
} v3;

typedef union {
  struct {
    float x, y, z, a;
  };
  float e[4];
} v4;

typedef union {
  struct {
    int32_t x, y;
  };
  int32_t e[2];
} v2i;

typedef union {
  struct {
    int32_t x, y, z;
  };
  int32_t e[3];
} v3i;

typedef union {
  struct{
    int32_t x, y, z, a;
  };
  int32_t e[4];
} v4i;

typedef v2i v2b;
typedef v3i v3b;
typedef v4i v4b;
typedef v4 quaternion; // quaternion

#endif // LYVECTOR_STRUCT_


typedef struct {
  v2 data[2];
  size_t amount;
}lymt2;

typedef struct {
  v3 data[3];
  size_t amount;
}lymt3;

typedef struct {
  v4 data[4];
  size_t amount;
}lymt4;


#endif // LYMAT_H_
