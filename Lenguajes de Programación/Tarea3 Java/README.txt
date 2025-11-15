Nombre: Franco Antonio Sepúlveda Bello

Paralelo: 200

Aclaración: Hay algunos getters y setters que no se usaron pero igualmente los puse porque el enunciado de la
tarea mencionaba que se debian hacer para todos los atributos.

Supuestos: El usuario escoge correctamente las opciones pedidas por terminal.

Características:
-El mapa es redondo, o sea si estas al final del mapa y te mueves hacia la derecha, el 
jugador se va a la primera casilla del mapa.

-El mapa es de tamaño 15. 

-El juego dura 3 rondas.

-Si te encuentras con un enemigo solo puedes pelear con el, no se puede sobrepasar. 
Tener en cuenta que el enemigo siempre ataca al jugador, sin importar si justo antes fue eliminado o no.

-Al encontrarse con la terminal, esta se puede sobrepasar, lo que posiciona al jugador al otro lado de la terminal, o tambien se puede comprar en ella.

-Si el jugador quiere sobrepasar la terminal pero justo al otro lado hay un enemigo, debe eliminar al enemigo para poder pasar hacia el otro lado.

Makefile:
	-make(o make all): Compila todos los archivos .java y ejecuta el programa.
	
	-make comp: Compila todos los archivos.java.
	
	-make run: Ejecuta el programa Ultrajava (antes deben estar compilados los archivos.java)
	
	-make clean: Limpia los archivos generados por la compilacion, es decir, los .class
	
Compilado en javac 11.0.23
Version java: java 11.0.23 2024-04-16 LTS
Version Ubuntu: Ubuntu 22.04.4 LTS
