Objetivos = FactoryOfNumbers.o Mundo.o Robot.o Manufactura.o
Dependencias = Io.h Manufactura.h Robot.h Mundo.h
CFlags = -Wall -g -pedantic

all: program

program: $(Objetivos)
	gcc $(CFlags) -o FactoryOfNumbers $(Objetivos)

FactoryOfNumbers.o: FactoryOfNumbers.c $(Dependencias)
	gcc $(CFlags) -c FactoryOfNumbers.c

Mundo.o: Mundo.c Mundo.h Io.h
	gcc $(CFlags) -c Mundo.c

Robot.o: Robot.c $(Dependencias)
	gcc $(CFlags) -c Robot.c

Manufactura.o: Manufactura.c Manufactura.h
	gcc $(CFlags) -c Manufactura.c

clean: 
	rm -f FactoryOfNumbers $(Objetivos)

#Ejecucion del programa
run: program 
	valgrind --leak-check=full ./FactoryOfNumbers
