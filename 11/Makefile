CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

TARGET = 11.bin

all: $(TARGET)

parser.tab.c parser.tab.h: parser.y
	bison -d -o parser.tab.c parser.y

lexer.yy.c: lexer.l parser.tab.h
	flex -o lexer.yy.c lexer.l

$(TARGET): main.c interpreter.c parser.tab.c lexer.yy.c hash.c
	$(CC) $(CFLAGS) -o $(TARGET) \
		main.c hash.c interpreter.c parser.tab.c lexer.yy.c

clean:
	rm -f $(TARGET) parser.tab.c parser.tab.h lexer.yy.c
