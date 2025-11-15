Integrantes: Franco Sepulveda, Felipe Duran
Paralelo: 201 

Librerias usada:

	En cuantos a los threads se extendio la clase Thread (extends Thread) 
	Sobre los forks se uso fork/join a partir: de extends RecursiveTask<Character>

Lógica de ejecución del programa: 
	
	Mientras la matriz sea dividible en 4 cuadrantes se sigue separando en cuatro cuadrantes,
	dividiendo asi la ejecucion para repartir carga. Cuando la matriz sea lo suficientemente pequeña(4x4 o menos) se encuentra
	directamente la letra y se deja de dividir.
	
	Con el fin de lograr la comparacion mas justa posible se realizaron implementaciones a nivel
	de codigo lo mas similares posibles.
	
	En cuanto a la ejecucion, se separo en dos tipos de ejecucion posibles, controlandolas a traves de 
	"String []args" siendo 0 para ejecucion en tipo fork y 1 para threads. Por esto mismo, como se mostrara en
	el Makefile se realizan ambas ejecuciones de forma secuencial(forks primero y luego hebras) a traves del make.

	El resultado se dara a traves de dos .txt (ThreadsResults y ForksResults) en el directorio: Tarea3/Codigo 
	En estos se muestra la palabra encontrada y el tiempo medido con dos librerias distintas System.currentTimeMillis()
	y System.nanoTime(). En ese orden. Para el analisis se empleo la segunda debido a la precision que maneja.

Analisis planilla:
	En cuanto a los tiempos de ejecucion se vio un rendimiento mas optimo por parte de los forks en comparacion a 
	las hebras. Si bien en la grafica se ve una tendencia al alza de las hebras creemos que la muestra utilizada fue muy acotada
	por lo que no permite hacer predicciones del comportamiento en tamaños de matrices mas elevados. 
	Creemos que un testeo con volumenes de datos mayores la situacion podria ser distinta. Principalmente por el cambio de contexto
	de ambas metodologias, siendo la de procesos mas pesada. 
	Finalmente mencionar que podrian haberse hecho presentes limitaciones a nivel de la implementacion del presente lenguaje
	en cuanto a hebras y procesos.

Forma de ejecutar:
	Directorios: Tarea3/L3/Caso
				Tarea3-> Makefile, planilla y README
				L3    -> Archivos de codigo de forma: *.java
				Caso  -> Archivos de prueba de forma: code*
				
	Mencionar que el orden de los directorios es importante, por lo que es vital mantener el Makefile y archivos de prueba donde corresponde
	para garantizar el buen funcionamiento.

	Dentro del directorio en el que se encuentran los archivos ejecutar los siguientes comandos: 
		make all: Compila y corre el programa.
		
		make run: Solo ejecuta.

		make clean: Elimina los archivos de testeo presentes en Tarea3/Codigo/Caso.
		
		make clean-all: Elimina ejecutables, .txt de resultados y lo mencionado en "make clean".


Archivos Utilizados:

	Main.java: Codigo principal que ejecuta el programa.
	Forks.java: Codigo empleando la logica de division en forks (similar al de hebras).
	Threads.java: Codigo empleando la logica de division en hebras (similar al de forks).
	Matriz.java: Codigo donde se implemento la matriz usada para recorrer.

Versiones en donde fue probado: 

	Ubuntu 24.04 LTS
	javac 11.0.23
	
	Ubuntu 22.04.4 LTS
	javac 11.0.24
