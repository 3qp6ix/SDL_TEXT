CC = gcc

SRC = main.c $(wildcard src/*.c)

INCLUDE = -I./include -IC:/Libraries/SDL2/include

LIBDIR = -LC:/Libraries/SDL2/lib

LIBS = -lmingw32 -lSDL2main -lSDL2

TARGET = main.exe

all:
	$(CC) ${SRC} ${INCLUDE} ${LIBDIR} ${LIBS} -o ${TARGET} -mwindows