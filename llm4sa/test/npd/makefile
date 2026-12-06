BASE_DIR	:= $(shell pwd)

SRC		:= npd.c

CC		:= gcc
CXX		:= g++
AR		:= ar
CFLAGS		?=
CFLAGS		+= -g -O3 -Wall -Wno-backslash-newline-escape -Wno-pragma-once-outside-header -Wno-writable-strings
ASAN		:= -fsanitize=address
TSAN		:= -fsanitize=thread

all:
	$(CC) -c $(CFLAGS) $(SRC) -o npd

clean:
	rm npd
