CC = gcc
CFLAGS = -Wall -Wextra -g -Icommon -pthread

all: master/master tests/echo_test

master/master: master/master.c
				$(CC) $(CFLAGS) -o $@ $<

tests/echo_test: tests/echo_test.c common/network.c
				$(CC) $(CFLAGS) -o $@ $^

clean:
				rm -f master/master tests/echo_test

.PHONY: all clean