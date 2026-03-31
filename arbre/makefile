CC = gcc
CFLAGS = -W -Wall -Werror

prog: test_arbre.o arbre.o hash_x86_64.o list_x86_64.o tab_dynamique.o sequence.o
		$(CC) test_arbre.o arbre.o hash_x86_64.o list_x86_64.o tab_dynamique.o sequence.o -o prog -lm


test_arbre.o : test_arbre.c arbre.h
				$(CC) -c $(CFLAGS) test_arbre.c

tab_dynamique.o : tab_dynamique.c tab_dynamique.h
			$(CC) -c $(CFLAGS) tab_dynamique.c 

sequence.o : sequence.c sequence.h
			$(CC) -c $(CFLAGS) sequence.c

arbre.o : arbre.c arbre.h
			$(CC) -c $(CFLAGS) arbre.c

clean : 
		rm -f test_arbre.o arbre.o sequence.o tab_dynamique.o prog
