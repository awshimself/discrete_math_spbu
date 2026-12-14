CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
EXEEXT = .exe
endif

.PHONY: all test

all: demo$(EXEEXT)

demo$(EXEEXT): main.c combinatorics.c combinatorics.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) main.c combinatorics.c $(LDLIBS) -o $@

tests$(EXEEXT): tests.c combinatorics.c combinatorics.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) tests.c combinatorics.c $(LDLIBS) -o $@

test: tests$(EXEEXT)
	./tests$(EXEEXT)
