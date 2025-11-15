Integrantes: Franco Sepulveda, Felipe Duran
Paralelo: 201 

Logica de ejecucion del programa: 
	De forma general lo que ocurre es que se generan todos los directorios esperados, tanto de deportes, como categorias
	y medallas. Todas estas clasificaciones se encontraran dentro de una carpeta llamada "Olimpicos". Una vez creados todos 
	los directorios de interes se empiezan a recorrer todos los archivos pertenecientes a la carpeta con los .txt. De esta forma
	se lee cada archivo para armar la nueva ruta y asignarlo a la carpeta correspondiente. Tomamos como supuesto que no se agregaran mas 
	deportes ni clasificaciones, en caso de hacerse solo habria que agregar dichas ramas al mapeo inicial de directorios ya que la
	clasificacion se realiza de forma independiente a esto. 
	
Consideraciones:
	La carpeta Olimpicos tendra los directorios esperados, decidimos hacerlo de esa forma para que sea menos tedioso a la hora de 
	eliminar la carpeta y testear con mayor facilidad.
	
	Se tomo como supuesto que no siempre sera igual el nombre de la carpeta con los .txt, por lo que se pregunta al usuario mediante
	la entrada estandar (terminal).
	
	Debido a la forma de trabajar la distribucion (en los directorios) de los .txt, se asumen inputs correctos. 

Forma de uso: 
	Dentro del directorio en el que se encuentran los archivos ejecutar los siguientes comandos: 
		make all: Compila y corre el programa
		
		make run: Solo corre el ejecutable
		
		make clean: Elimina Olimpicos, la carpeta con los .txt
		
		make clean-all: Elimina Olimpicos, la carpeta con los .txt y el ejecutable
		
		(En caso de que la carpeta se llame distinto se puede cambiar la variable en el MAKEFILE)
		Se recomienda que cada vez que se ejecute una prueba nueva se ejecute make clean antes, para asi eliminar los directorios que ya
		no interesan. Debido a esto en cada ejecucion se debe incluir nuevamente la carpeta con los .txt
		
	A modo de resumen: 
		-Usar make all.
		-Revisar el resultado de las asignaciones en el directorio(Olimpicos).
		-Una vez revisado usar make clean. 
		-Volver a incluir la carpeta de deportistas. 
		-Usar make all o make run.

Archivos Utilizados:
	Main.cpp: Codigo principal que ejecuta el programa.
	Funciones.hpp: Codigo con todas las funciones utilizadas por el programa principal.

Versiones en donde fue probado: 
	Ubuntu 24.04 LTS
	g++ (Ubuntu 13.2.0-23ubuntu4) 13.2.0
	
	Ubuntu 22.04.4 LTS
	g++ (Ubuntu 13.1.0-8ubuntu1~22.04) 13.1.0
	