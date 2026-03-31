CC = gcc
CFLAGS = -W -Wall -Werror
prog: test_sequence.o sequence.o hash_x86_64.o list_x86_64.o
		$(CC) test_sequence.o sequence.o hash_x86_64.o list_x86_64.o -o prog -lm

test_sequence.o : test_sequence.c sequence.h
				$(CC) -c $(CFLAGS) test_sequence.c

sequence.o : sequence.c sequence.h
			$(CC) -c $(CFLAGS) sequence.c 
clean : 
		rm -f test_sequence.o sequence.o prog