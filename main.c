#include "dll/password_gen.h"

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

int main()
{
    // ask for length
    char input_buffer[16];
    printf("Enter a password length (8-128): ");
    if(!fgets(input_buffer, sizeof(input_buffer), stdin)) return 1;
    int password_length = atoi(input_buffer);
    if (password_length < 8 || password_length > 128) 
    {
        printf("Invalid password length. Please enter a length between 8 and 128.\n");
        return 1;
    }
    printf("Password length set to: %d\n", password_length);

    struct password_flags_t flags = { 
        .lower = true, 
        .upper = false, 
        .number = false, 
        .special = false 
    };

    // options
    printf("Use uppercase characters (y/n): ");
    if(!fgets(input_buffer, sizeof(input_buffer), stdin)) return 1;
    if (input_buffer[0] == 'y' || input_buffer[0] == 'Y')
    {
        flags.upper = true;
        printf("Uppercase characters will be used.\n");
    }
    else if (input_buffer[0] == 'n' || input_buffer[0] == 'N')
    {
        flags.upper = false;
        printf("Uppercase characters will not be used.\n");
    }
    else
    {
        printf("Invalid input. Please enter 'y' or 'n'.\n");
        return 1;
    }
    input_buffer[0] = '\0';

    printf("Use numbers (y/n): ");
    if(!fgets(input_buffer, sizeof(input_buffer), stdin)) return 1;
    if (input_buffer[0] == 'y' || input_buffer[0] == 'Y')
    {
        flags.number = true;
        printf("Number characters will be used.\n");
    }
    else if (input_buffer[0] == 'n' || input_buffer[0] == 'N')
    {
        flags.number = false;
        printf("Number characters will not be used.\n");
    }
    else
    {
        printf("Invalid input. Please enter 'y' or 'n'.\n");
        return 1;
    }
    input_buffer[0] = '\0';

    printf("Use special characters (y/n): ");
    if(!fgets(input_buffer, sizeof(input_buffer), stdin)) return 1;
    if (input_buffer[0] == 'y' || input_buffer[0] == 'Y')
    {
        flags.special = true;
        printf("Special characters will be used.\n");
    }
    else if (input_buffer[0] == 'n' || input_buffer[0] == 'N')
    {
        flags.special = false;
        printf("Special characters will not be used.\n");
    }
    else
    {
        printf("Invalid input. Please enter 'y' or 'n'.\n");
        return 1;
    }

    char *password = generate_password_from_flags(password_length, flags);
    if (password)
    {
        printf("Generated password: %s\n", password);
        free(password);
    }
    else
    {
        printf("Failed to generate password.\n");
    }
    fgetc(stdin);

    return 0;
}