#include "password_gen.h"

#include <stdlib.h>

#include <string.h>  // strlen, strcat
#include <stdio.h>   // FILE, fopen, fseek, ftell, fclose, fread
#include <stdlib.h>  // malloc, free

// --------- Internal helpers ---------

// Secure RNG wrapper
static bool secure_random_bytes(unsigned char *buffer, size_t length);


#ifdef _WIN32

#include <windows.h>
#include <bcrypt.h>
static bool secure_random_bytes(unsigned char *buffer, size_t length)
{
    NTSTATUS status = BCryptGenRandom(
        NULL,              // default RNG algorithm
        buffer,
        (ULONG)length,
        BCRYPT_USE_SYSTEM_PREFERRED_RNG
    );
    return (status == 0);  // STATUS_SUCCESS == 0
}

#elif defined(__APPLE__)

#include <Security/SecRandom.h>
static bool secure_random_bytes(unsigned char *buffer, size_t length)
{
    return SecRandomCopyBytes(kSecRandomDefault, length, buffer) == 0;
}

#else

#include <fcntl.h>
#include <unistd.h>
static bool secure_random_bytes(unsigned char *buffer, size_t length)
{
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) return false;

    ssize_t result = read(fd, buffer, length);
    close(fd);

    return (result == (ssize_t)length);
}

#endif

// Charset builder from flags
static char* build_charset_from_flags(struct password_flags_t flags, size_t *out_length)
{
    const char *lower_case_chars  = "abcdefghijklmnopqrstuvwxyz";
    const char *upper_case_chars  = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *number_chars      = "0123456789";
    const char *special_chars     = "!@#$%^&*()-_=+[]{};:,.<>?/_+";

    size_t total_len = 0;
    if (flags.lower)  total_len += strlen(lower_case_chars);
    if (flags.upper)  total_len += strlen(upper_case_chars);
    if (flags.number) total_len += strlen(number_chars);
    if (flags.special)total_len += strlen(special_chars);

    if (total_len == 0) {
        *out_length = 0;
        return NULL;
    }

    char *charset = malloc(total_len + 1);
    if (!charset) {
        *out_length = 0;
        return NULL;    
    }
    charset[0] = '\0';

    if (flags.lower)   strcat(charset, lower_case_chars);
    if (flags.upper)   strcat(charset, upper_case_chars);
    if (flags.number)  strcat(charset, number_chars);
    if (flags.special) strcat(charset, special_chars);

    *out_length = total_len;
    return charset;
}

// Charset reader from file
static char *read_charset_from_file(const char *filepath, size_t *out_length)
{
    FILE *file = fopen(filepath, "r");
    if (!file) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (file_size <= 0) {
        fclose(file);
        return NULL;
    }

    char *buffer = malloc(file_size + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }

    size_t read_size = fread(buffer, 1, file_size, file);
    buffer[read_size] = '\0';
    fclose(file);

    *out_length = read_size;
    return buffer;
}

// Generate password
static char *generate_password(size_t length, const char *charset, size_t charset_length)
{
    if (length < 8 || length > 128) {
        return NULL; // enforce safe limits
    }

    if (!charset || charset_length == 0) {
        return NULL;
    }

    char *password = malloc(length + 1);
    if (!password) {
        return NULL;
    }

    for (size_t i = 0; i < length; i++) {
        unsigned char byte;
        if (!secure_random_bytes(&byte, 1)) {
            free(password);
            return NULL;
        }
        password[i] = charset[byte % charset_length];
    }
    password[length] = '\0';
    return password;
}

// --------- Public API ---------

API char* generate_password_from_flags(size_t length, struct password_flags_t flags)
{
    if (length < 8 || length > 128) {
        return NULL; // enforce safe limits
    }

    size_t charset_length = 0;
    char *charset = build_charset_from_flags(flags, &charset_length);
    if (!charset || charset_length == 0) {
        return NULL;
    }

    char *password = generate_password(length, charset, charset_length);
    free(charset);
    return password;
}

API char* generate_password_from_file(size_t length, const char *filepath)
{
    if (length < 8 || length > 128) {
        return NULL; // enforce safe limits
    }

    size_t charset_length = 0;
    char *charset = read_charset_from_file(filepath, &charset_length);
    if (!charset || charset_length == 0) {
        return NULL;
    }

    char *password = generate_password(length, charset, charset_length);
    free(charset);
    return password;
}

// Caller must free() the returned string when done