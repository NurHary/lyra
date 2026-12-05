// NAME:  con.h
// DESC:  Conditional utilities for lyra development

// RENAMING FOR EASIER CALLING 

//~ NOTE(KillingWhales): Next Thing To Do
// DONE(KillingWhales): Menambahkan tcc di segment compiler
// DONE(KillingWhales): Expand Apple seperti target development ke ios atau macos atau lainnya.
// DONE(KillingWhales): LYCONFIG
// TODO(KillingWhales): Membuat penamaan Macro untuk versi compiler
//~ END OF NOTE(KillingWhales) (05-12-2026)


#ifndef LYCON_H_
#define LYCON_H_

//~ SEGMENT: MODULE CONFIG (05-12-2026)
#define LYCON_VER_ 0.02f // 

#ifdef LYCONFIG
#include LYCONFIG
#endif // LYCONFIG

#ifndef LYCONC_OSTESTMSG
#define LYCONC_OSTESTMSG "INFO | OS\t\t: "
#endif // LYCONC_OSTESTMSG

#ifndef LYCONC_COMPTESTMSG
#define LYCONC_COMPTESTMSG "INFO | COMPILER\t\t: "
#endif // LYCONC_COMPTESTMSG

// TODO(KillingWhales): MENAMBAHKAN USE COLOR SERTA INTEROP DENGAN LYLOG


//~ SEGMENT: OPERATING SYSTEMS

#ifdef _WIN32
#define LYOS_WINDOWS
#ifdef _WIN64
#define LYOS_WINDOWS64
#else
#define LYOS_WINDOWS32
#endif // _WIN64
#endif // _WIN32

#if defined(__linux) || defined(__linux__)
#define LYOS_LINUX
#endif // __linux__ || __linux

#ifdef __APPLE__
#include "TargetConditionals.h"

#if defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
#define LYOS_IOS
#endif // TARGET_OS_IPHONE

#if defined(TARGET_OS_SIMULATOR) && TARGET_OS_SIMULATOR
#define LYOS_IOSSIM
#endif // TARGET_OS_SIMULATOR

#if defined(TARGET_OS_OSX) && TARGET_OS_OSX
#define LYOS_MACOS
#endif // TARGET_OS_MAC

#define LYOS_APPLE
#endif // __APPLE__

#if defined(__unix) || defined(__unix__) || defined(__APPLE__)
#define LYOS_UNIX
#endif // __unix

// POSIX
#if defined(LYOS_UNIX)
#include <unistd.h>
#if defined(_POSIX_VERSION)
#define LYOS_POSIX
#endif // defined(_POSIX_VERSION)
#endif // defined(LYOS_UNIX)


//~ SEGMENT: COMPILER
#if defined(__TINYC__)
#define LYCOMP_TCC
#elif defined(__clang__)
#define LYCOMP_CLANG
#elif defined(_MSC_VER)
#define LYCOMP_MSVC
#elif defined(__GNUC__)
#define LYCOMP_GCC
#endif

#if defined(__EMSCRIPTEN__)
#define LYTC_EMSCRIPTEN
#endif // defined(__EMSCRIPTEN__)

// COMPATIBILITY
#if defined(_MSVC_VER)
#define LYCOMP_MSC_COMPAT
#endif

#endif // LYCON_H_

//~ SEGMENT: IMPLEMENTATION
#ifdef LYCON_IMPL_
#include <stdio.h>

void
lycon_testos(){
#ifndef NDEBUG
	
#ifdef LYOS_WINDOWS32
    fprintf(stderr, LYCONC_OSTESTMSG "WINDOWS 32\n");
#endif // LYOS_WINDOWS32
    
#ifdef LYOS_WINDOWS64
	fprintf(stderr, LYCONC_OSTESTMSG "WINDOWS 64\n");
#endif // LYOS_WINDOWS64
    
#ifdef LYOS_LINUX
	fprintf(stderr, LYCONC_OSTESTMSG "Linux\n");
#endif // LYOS_LINUX
    
#ifdef LYOS_APPLE
	fprintf(stderr, LYCONC_OSTESTMSG "APPLE\n");
#endif // LYOS_APPLE
    
#ifdef LYOS_UNIX
	fprintf(stderr, LYCONC_OSTESTMSG "UNIX\n");
#endif // LYOS_UNIX
    
#ifdef LYOS_POSIX
	fprintf(stderr, LYCONC_OSTESTMSG "POSIX\n");
#endif // LYOS_POSIX
	
#endif // NDEBUG
}

void
lycon_testcomp(){
#ifndef NDEBUG
	
#ifdef LYCOMP_GCC
	fprintf(stderr, LYCONC_COMPTESTMSG "GCC\n");
#endif // LYCOMP_GCC
	
#ifdef LYCOMP_CLANG
	fprintf(stderr, LYCONC_COMPTESTMSG "CLANG\n");
#endif // LYCOMP_CLANG
	
#ifdef LYCMP_MSVC
	fprintf(stderr, LYCONC_COMPTESTMSG "MSVC\n");
#endif // LYCMP_MSVC
	
#ifdef LYCOMP_TCC
	fprintf(stderr, LYCONC_COMPTESTMSG "TCC\n");
#endif // LYCOMP_TCC
	
#endif // NDEBUG
}


#endif // LYCON_IMPL_
