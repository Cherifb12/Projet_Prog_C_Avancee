CC = gcc
CFLAGS = -W -Wall -Werror
prog: test_tab_dynamique.o tab_dynamique.o 
		$(CC) test_tab_dynamique.o tab_dynamique.o -o prog -lm

test_tab_dynamique.o : test_tab_dynamique.c tab_dynamique.h
				$(CC) -c $(CFLAGS) test_tab_dynamique.c

tab_dynamique.o : tab_dynamique.c tab_dynamique.h
			$(CC) -c $(CFLAGS) tab_dynamique.c 
clean : 
		rm -f test_tab_dynamique.o tab_dynamique.o prog