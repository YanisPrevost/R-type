/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** setjmp_stub.cpp - Stub pour résoudre les symboles manquants de freetype sur MinGW
*/

#ifdef _WIN32
    #ifdef __MINGW64__

    typedef long long jmp_buf[16];

    extern "C" {
        int __attribute__((used)) _setjmp_impl(jmp_buf env)
        {
            (void)env;  // Suppress unused parameter warning
            return 0;
        }
        asm(".global _setjmp\n\t"
            ".set _setjmp, _setjmp_impl");
    }

    #endif
#endif
