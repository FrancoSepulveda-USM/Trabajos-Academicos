carpeta_deportistas = archivos_deportes

all: program.o
	./program
	
program.o: 
	g++ -o program Main.cpp Funciones.hpp
	
run:
	./program

clean: 
	rm -r $(carpeta_deportistas)
	rm -r Olimpicos

clean-all: 
	rm -f program 
	make clean
