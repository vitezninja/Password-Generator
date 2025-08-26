.DEFAULT_GOAL := all
.PHONY: all clean

# Compiler & flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11 -L./dll

# Detect OS (Windows native CMD sets OS to Windows_NT)
UNAME_EXISTS := $(shell command -v uname 2> NUL)

ifeq ($(UNAME_EXISTS),)
	UNAME_S := Unknown
else
	UNAME_S := $(shell uname -s 2>/dev/null || echo Unknown)
endif

ifeq ($(OS),Windows_NT)
    HOST_OS := windows

	# Handle Git Bash / MSYS2 / MinGW
	ifneq (,$(findstring MINGW,$(UNAME_S)))
		HOST_OS := msys
	else ifneq (,$(findstring MSYS,$(UNAME_S)))
		HOST_OS := msys
	endif
else
    ifeq ($(UNAME_S),Linux)
        HOST_OS := linux
    else ifeq ($(UNAME_S),Darwin)
        HOST_OS := macos
    else
        HOST_OS := unknown
    endif
endif

ifeq ($(HOST_OS),unknown)
    $(warning Unknown host OS: build might not work properly)
endif

# Platform-specific settings
ifeq ($(HOST_OS),windows)
	OUTPUT_EXTENSION ?= exe
    LIBS = -lbcrypt
    LIBEXT = dll
    LIBIMP = dll/libpassword_gen.a
    LIBDEF = dll/password_gen.def
else ifeq ($(HOST_OS),msys)
	OUTPUT_EXTENSION ?= exe
    LIBS = -lbcrypt
    LIBEXT = dll
    LIBIMP = dll/libpassword_gen.a
    LIBDEF = dll/password_gen.def
else ifeq ($(HOST_OS),linux)
    OUTPUT_EXTENSION ?= out
    LIBS =
    LIBEXT = so
else ifeq ($(HOST_OS),macos)
    OUTPUT_EXTENSION ?= out
    LIBS =
    LIBEXT = dylib
else
    OUTPUT_EXTENSION ?= out
    LIBS =
    LIBEXT = so
endif

# Sources
LIBSRC = dll/password_gen.c
LIBOBJ = $(LIBSRC:.c=.o)
LIBNAME = password_gen
LIBSHARED = lib$(LIBNAME).$(LIBEXT)

TESTSRC = main.c
TESTOBJ = $(TESTSRC:.c=.o)
TESTEXE = psw.$(OUTPUT_EXTENSION)

# Build rules
all: $(LIBSHARED) $(TESTEXE)

# Build shared lib
ifeq ($(HOST_OS),windows)
$(LIBSHARED): $(LIBOBJ)
	$(CC) -shared -o $@ $^ -Wl,--out-implib,$(LIBIMP) -Wl,--output-def,$(LIBDEF) $(LIBS)
else
$(LIBSHARED): $(LIBOBJ)
	$(CC) -shared -o $@ $^ $(LIBS)
endif

# Build object for DLL
$(LIBOBJ): $(LIBSRC)
	$(CC) $(CFLAGS) -DBUILDING_PASSWORD_GEN -c $< -o $@

# Build test program
$(TESTEXE): $(TESTOBJ) $(LIBSHARED)
	$(CC) $(CFLAGS) -o $@ $(TESTOBJ) -L. -l$(LIBNAME) $(LIBS)

# Clean
clean:
ifeq ($(HOST_OS),windows)
	-del /Q *.o 2>nul || rm -f *.o
	-del /Q dll\*.o dll\*.def dll\*.a 2>nul || rm -f dll/*.o dll/*.def dll/*.a
else
	@rm -f *.o dll/*.o dll/*.def dll/*.a dll/*.so dll/*.dylib
endif