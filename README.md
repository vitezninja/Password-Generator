# Password Generator Library

A simple **cross-platform C library** for generating cryptographically secure passwords.  
Supports **Windows (DLL)**, **Linux (.so)**, and **macOS (.dylib)**.

## Features

- Generate random passwords with options:
  - Lowercase letters
  - Uppercase letters
  - Numbers
  - Special characters
- Generate random passwords from a character set read from a file
- Cryptographically secure random number generation:
  - Windows: `BCryptGenRandom`
  - Linux: `/dev/urandom`
  - macOS: `SecRandomCopyBytes`
- Fully cross-platform, usable as a **DLL or shared library**
- Easy to integrate into your own C projects

## File Structure
```
.  
├── dll/ # Source and built shared library  
│   ├── password_gen.c  
│   └── password_gen.h  
├── .gitignore  
├── LICENCE  
├── main.c # Example test program  
├── Makefile # Build script  
└── README.md
```

## Building

### Linux/macOS

```bash
make
```

- Builds the shared library (.so on Linux, .dylib on macOS) in dll/
- Builds the test program psw.out

### Windows (MSYS2 / MinGW)

```bash
make
```

- Builds password_gen.dll in dll/
- Builds the test program psw.exe

### Using the Library

Include the header in your project:

```c
#include "password_gen.h"
```

Example:

```c
#include "password_gen.h"
#include <stdio.h>

int main() {
    struct password_flags_t flags = {true, true, true, true};
    char *pw = generate_password_from_flags(12, flags);

    if (pw) {
        printf("Generated password: %s\n", pw);
        free(pw);
    } else {
        printf("Failed to generate password\n");
    }

    return 0;
}
```

- Windows: Make sure password_gen.dll is in the same folder as your executable or in PATH.  
- Linux/macOS: Link against the shared library with -L./dll -lpassword_gen.

### Building and Running the Example

```bash
make
./psw.out        # Linux/macOS
psw.exe          # Windows
```

## License

MIT License – free to use, modify, and distribute.