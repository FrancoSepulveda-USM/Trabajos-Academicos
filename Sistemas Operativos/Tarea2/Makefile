all: program.o
	./program
	
program.o: 
	g++ -o program Main.cpp Funciones.hpp
	
run:
	./program
	
val:
	valgrind ./program

clean: 
	rm -r program

