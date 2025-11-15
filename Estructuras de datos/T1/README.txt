Franco Sepulveda, Paralelo: 200 
Cinthya Magdalena, Paralelo: 200
Bastian Torres, Paralelo: 200

Descripción General:
El programa está compuesto por dos archivos fuente principales en C++, que trabajan en conjunto para generar una baraja de cartas, almacenarla en formato binario y luego repartir las cartas a los jugadores según el juego seleccionado (Póker, Canasta o Brisca).

Archivo 1: Parte1_CrearBaraja.cpp
Genera una baraja de 52 cartas con número, palo y color.
Almacena esta baraja en un archivo binario (baraja.dat).

Archivo 2: Parte2_JuegoCartas
Lee el archivo baraja.dat.
Pide al usuario el tipo de juego y número de jugadores.
Crea un archivo de texto (por ejemplo Poker4.txt) y reparte cartas de forma aleatoria a cada jugador.
Muestra por consola la cantidad total de cartas rojas y negras repartidas.

Archivos compilados correctamente en la distro linux ~Ubuntu~ | Ubuntu 22.04.2 LTS
>>>Linea de comando de compilación archivo 1: g++ Parte1_CrearBaraja.cpp -o CrearBaraja -Wall

>>>Archivo 1 ejecutado por la instruccion: ./CrearBaraja

>>>Linea de comando de compilación archivo 2: g++ Parte2_JuegoCartas.cpp -o JuegoCartas -Wall

>>>Archivo 2 ejecutado por la instruccion: ./JuegoCartas