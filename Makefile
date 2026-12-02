ifeq ($(shell uname -s),Darwin)
	CFLAGS = -I/opt/homebrew/include -L/opt/homebrew/lib
else
	CFLAGS =
endif

build:
	gcc -o shutto main.c $(CFLAGS) -lraylib -Wall

install:
	mv shutto /usr/local/bin/

uninstall:
	rm /usr/local/bin/shutto
