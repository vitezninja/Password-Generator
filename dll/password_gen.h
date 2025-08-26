#ifndef PASSWORD_GEN_H
#define PASSWORD_GEN_H

#include <stdbool.h>
#include <stddef.h>

#ifdef _WIN32
    #ifdef BUILDING_PASSWORD_GEN
        #define API __declspec(dllexport)
    #else
        #define API __declspec(dllimport)
    #endif
#else
    #ifdef BUILDING_PASSWORD_GEN
        #define API __attribute__((visibility("default")))
    #else
        #define API
    #endif
#endif

// --------- Structs ---------
struct password_flags_t {
    bool lower;
    bool upper;
    bool number;
    bool special;
};

API char* generate_password_from_flags(size_t length, struct password_flags_t flags);

/**
 * When using generate_password_from_file(), the charset is taken directly from the file contents (including whitespace and newlines).
 */
API char* generate_password_from_file(size_t length, const char *filepath);

#endif // PASSWORD_GEN_H