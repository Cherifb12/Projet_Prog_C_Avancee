CC = gcc
CFLAGS = -W -Wall -Werror

prog: test_affichage.o affichage.o 
		$(CC) test_affichage.o affichage.o -o prog -lm


test_affichage.o : test_affichage.c affichage.h
				$(CC) -c $(CFLAGS) test_affichage.c

affichage.o : affichage.c affichage.h
			$(CC) -c $(CFLAGS) affichage.c

clean : 
		rm -f test_affichage.o affichage.o  prog
