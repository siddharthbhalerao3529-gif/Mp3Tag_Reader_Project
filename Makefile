var = $(patsubst %c , %o , $(wildcard *.c))
a.out : $(var)
	gcc -o $@ $^
clean :
	rm *.o  *.out