Integrantes: Franco Sepulveda, Felipe Duran
Paralelo: 201 

Estructura de datos usada:

	Struct Estado: Este struct representará el estado del juego, este struct estará en la memoria compartida para que cada jugador pueda acceder a el mazo de robar 
	y a la pila de descarte, permitiendo un flujo de programa correcto.Los campos mas importantes son: 
		*Mazo de cartas a robar
		*Carta que está en la pila de descarte
		*Pids de los jugadores
		*Los campos restante están explicados en el archivo "Funciones.hpp". 

	Struct Carta: Struct que representará a una carta, esta posee color, numero y tipo.
		*Color toma valores de: 
			-1->Para cartas especiales que no tienen color 
			0->verde 
			1->rojo 
			2->amarillo  
			3->azul.
		*Tipo es booleano, toma el valor 0 para cartas numéricas, 1 para cartas especiales.
		*Numero corresponde al numero de la carta, cuando es carta especial toma un valor especificado en el archivo "Funciones.hpp".  


Lógica de ejecución del programa: 
	
	*Se crean todas las cartas en un vector y luego se mezclan para que queden desordenadas, luego con las primeras 29 cartas resultantes de la mezcla, se procede a repartir
	7 cartas para cada jugador (creados con 4 forks) y la carta restante se utiliza para ponerla como carta inicial en la pila de descarte, el mazo restante será utilizado
	para robar cuando los jugadores no tengan ninguna jugada posible.

	*El jugador que comienza siempre es el usuario(jugador 0), seguido por los 3 bots. Al usuario en cada turno se le mostrarán las cartas que posee en su mano y se le preguntara por 
	la terminal cual carta desea jugar, siempre y cuando tenga una jugada posible en base a la carta que está en la pila de descarte. En caso de que no tenga ninguna jugada, 
	procederá a robar una carta del mazo, si la carta sacada le sirve, puede escoger si la quiere tirar o no.
	
	*En el caso de los bots, también se mostraran la mano de cada jugador por la terminal, y estos siempre jugarán la primera carta que les sirva. Es decir, si en la pila de 
	descarte está 	la 	carta roja con el numero 2, y el bot tiene primero una carta amarilla con el numero 2 y luego tiene una carta roja con el numero 8, este tirará la carta
	amarilla de numero 2 ya que es la primera que aparece en su mano. Si no tienen jugada posible, roban una carta del mazo de robar, si la carta robada le sirve, la tiran, 
	en caso contrario se pasa al siguiente jugador.

	*El juego terminará una vez que algún jugador quede con 0 cartas en su mano, quedando como ganador, o si el mazo de robar se acaba(queda con 0 cartas), en este caso, el ganador
	será el jugador que quede con la menor cantidad de cartas en el momento en que se acaben las cartas del mazo de robar.     


Características del programa:

	*En cada turno de cada jugador se muestra por terminal la carta en la pila de descarte y la mano del jugador. Para el jugador que corresponde al usuario se le pregunta por terminal 
	la carta que desea jugar (en caso de que tenga alguna que le sirva).
	
	*El juego acaba cuando un jugador quede con 0 cartas en su mano, ese jugador sería el ganador, o cuando el mazo de cartas a robar quede con 0 cartas, en ese caso el ganador sería el jugador 
	que en ese momento tenga la menor cantidad de cartas en su mano.
	
	*La pila de descarte es una carta, ya que consideramos que lo único importante de la pila de descarte es mostrar la última carta jugada por alguno de los jugadores por lo que la pila 	
	de descarte cambia en cada turno y corresponderá a la última carta jugada.
	
	*La mano de cada jugador corresponde a un vector del tipo Carta, de esta forma se agiliza el proceso de robar("push_back") o tirar una carta("erase").
	
	*El mazo de robar que se encuentra en el campo "mazo" dentro del struct "Estado" es un arreglo del tipo carta. Al ser un arreglo fijo no provoca problemas en la memoria compartida, cosa
	que si se utilizara un vector no se podria garantizar un manejo correcto de la memoria compartida.


Funcionamiento cartas especiales:

	*Salto: Se puede utilizar cuando la carta en la pila de descarte tiene el mismo color o si la última carta en la pila de descarte también es una carta de salto. Cuando es usada, 
	se salta el turno del siguiente jugador.
	
	*Cambio de sentido:  Se puede utilizar cuando la carta en la pila de descarte tiene el mismo color o si la última carta en la pila de descarte es una carta de cambio de sentido.
	Cuando es usada, cambia la dirección del juego.
	
	*Roba dos: Se puede utilizar cuando la carta en la pila de descarte tiene el mismo color o si la última carta en la pila de descarte es una carta de roba dos. Cuando es usada,
	el siguiente jugador robará 2 cartas y aparte se saltará su turno.
	
	*Comodín: Se puede utilizar en cualquier momento. Cuando es usada se cambia el color para el siguiente turno. Si el jugador que la usa es el usuario, se le pregunta por terminal cual 	
	color escoge, en el caso de los bots estos escogen un color aleatorio. Las opciones de color a elegir son: 0->verde, 1->Rojo, 2->Amarillo y 3->Azul.
	
	*Comodín Roba cuatro: Se puede utilizar en cualquier momento. Cuando es usada el siguiente jugador roba 4 cartas y aparte se saltará su turno. Si el jugador que la usa es el usuario,
	se le pregunta por terminal cual color escoge, en el caso de los bots estos escogen un color aleatorio. Las opciones de color a elegir son: 0->verde, 1->Rojo, 2->Amarillo y 3->Azul.

	Supuestos:
	
		*Cabe recalcar que las cartas de roba 2 y roba 4 no son acumulativas, por lo que si un jugador tira una, el siguiente jugador deberá robar si o si y se saltará su turno.
		
		*Al jugador que puede jugar, siguiente al saltado por un roba 2. Se le da unicamente la opcion de jugar una carta del color correspondiente, es decir, no se puede tirar
		en la pila un roba 2 sobre otro. Esto solo ocurre con el roba 2.


Forma de ejecutar:
	
	Aclaración: Es importante que compile y ejecute el programa con el README.txt en el mismo directorio ya que este archivo es utilizado para la creación de la memoria compartida, si 	se ejecuta sin un readme en la misma carpeta eso puede verse reflejado como un problema en el manejo de memoria a la hora de ejecutar el programa con valgrind.

	Dentro del directorio en el que se encuentran los archivos ejecutar los siguientes comandos: 
		make all: Compila y corre el programa
		
		make run: Solo corre el ejecutable

		make val: Ejecuta el programa con valgrind.
		
		make clean: Elimina el archivo ejecutable.


Archivos Utilizados:

	Main.cpp: Codigo principal que ejecuta el programa.
	Funciones.hpp: Codigo con todas las funciones y structs utilizados por el programa principal.


Versiones en donde fue probado: 

	Ubuntu 24.04 LTS
	g++ (Ubuntu 13.2.0-23ubuntu4) 13.2.0
	
	Ubuntu 22.04.4 LTS
	g++ (Ubuntu 13.1.0-8ubuntu1~22.04) 13.1.0