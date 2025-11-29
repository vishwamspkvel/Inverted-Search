search.out : main.o create.o display.o hash.o save.o search.o update.o
		gcc -o search.out main.o create.o display.o hash.o save.o search.o update.o

main.o : main.c inverted_search.h
	    gcc -c main.c -o main.o

create.o : create.c inverted_search.h
	    gcc -c create.c -o create.o

display.o : display.c inverted_search.h
	    gcc -c display.c -o display.o

hash.o : hash.c inverted_search.h
	    gcc -c hash.c -o hash.o
    
save.o : save.c inverted_search.h
	    gcc -c save.c -o save.o

search.o : search.c inverted_search.h
	    gcc -c search.c -o search.o

update.o : update.c inverted_search.h
	    gcc -c update.c -o update.o

clean :
		rm *.o search.out
