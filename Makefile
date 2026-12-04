.PHONY: clean, all

all: lab3

clean:
	rm -rf lab3 *.o 

lab3: main.o deque.o sort.o input.o test.o 
	gcc main.o deque.o sort.o input.o test.o -o lab3

main.o: main.c deque.h sort.h input.h test.h
	gcc -c main.c

deque.o: deque.c deque.h
	gcc -c deque.c

sort.o: sort.c sort.h deque.h
	gcc -c sort.c

input.o: input.c input.h deque.h
	gcc -c input.c

test.o: test.c test.h sort.h deque.h
	gcc -c test.c