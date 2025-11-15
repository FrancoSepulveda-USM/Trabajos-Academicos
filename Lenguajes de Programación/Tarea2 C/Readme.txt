Nombre: Franco Antonio Sepúlveda Bello

Paralelo: 200

Para implementar las io's de entrada y salida se definieron dos variables externas globales en Io.h, donde una representa a la io de entrada y otra a la io de salida. Tambien, en Mundo.c, se definio una variable global entera llamada 'uno' a la que se le asigno el valor 1, esta simulará las copias infinitas de el valor 1 para la Io de entrada.

Para el usuario las posiciones del mundo partiran desde 1, es decir, la primera casilla del mundo(io de entrada) se encuentra en la posicion 1, la segunda casilla en la posicion 2, la tercera casilla en la posicion 3 y asi para las demas. 

Makefile: Los comandos de make deben hacerse en la carpeta donde se encuentran los codigos junto con el makefile. El archivo ejecutable tendrá el nombre "FactoryOfNumbers"
-Para compilar y generar el archivo se debe poner "make" por la terminal.
-Para compilar, generar y ejecutar el archivo se debe poner el comando "make run", el archivo se ejecuta con valgrind --leak.check=full para revisar si hubo fuga de memoria.
-Para eliminar los .o resultantes y el archivo de ejecucion se debe poner "make clean"

Compilado en gcc (Ubuntu 11.4.0-1ubuntu1~22.04) version 11.4.0 y valgrind-3.18.1.
