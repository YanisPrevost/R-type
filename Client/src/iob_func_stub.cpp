/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** iob_func_stub.cpp - Fix for __iob_func missing in newer MinGW versions
*/

#ifdef _WIN32

#include <stdio.h>
#include <stddef.h>
#pragma GCC diagnostic ignored "-Wattributes"

extern "C" {
    // These symbols are expected by old libraries like FLAC
    // They expect __iob_func to return a pointer to an array of FILE structures
    
    FILE* __cdecl __iob_func(void) {
        // Modern MinGW doesn't have __iob array, so we create a static one
        // and populate it with the standard I/O handles
        static FILE __iob_array[3];
        static int __iob_initialized = 0;
        
        if (!__iob_initialized) {
            __iob_array[0] = *stdin;
            __iob_array[1] = *stdout;
            __iob_array[2] = *stderr;
            __iob_initialized = 1;
        }
        
        return __iob_array;
    }
    
    // Alias to match the import name used by the pre-compiled FLAC library
    FILE* (*__mingw_imp___iob_func)(void) = __iob_func;
}

#endif
