Integrantes: Franco Sepulveda, Felipe Duran

Paralelo: 201 


Supuestos:

	-El tablero siempre va a tener el doble de filas que columnas
	-El largo introducido para el tablero sera siempre menor igual a 40
	-No se van a digitar coordenadas fuera del tablero
	-Los numeros en hexadecimal no son recibidos en el formato que inica con "0x"
	-En caso de acceder a una posicion sin barco no se realiza nada, lo mismo ocurre en caso 
	de acertar en posicion pero no en base numerica. 
	

Logica global del programa: 

	Inicialmente pide al usuario por entrada estandar que se digite tanto dimension del tablero como cantidad de naves
	presentes en el mismo. Una vez realizado esto se entra en el bucle que es el encargado de la ejecucion del juego, mientras 
	queden naves en el tablero se ejecutara el mismo. Por cada turno se visualiza el mapa y se consultan tanto base numerica como posicion 
	a la que se desea acceder, una vez se extraen estos datos se evalua que los digitos sean validos respecto a su base. Luego de la verificacion
	del numero en caso de ser correcto se transforman a decimal(de no ser valido se pasa al siguiente turno), para despues acceder 
	a la posicion resultante en el tablero(de ser coincidente la base numerica con el tipo de nave se reemplaza con un "0", en caso de 
	no corresponder se pasa al siguiente turno). 


Funciones a implementar:

-verificar_tablero(tablero, largo):
	Recibe el tablero y su largo y va iterando sobre el para comprobar si quedan posiciones pendientes 
	En el caso de encontrar una ´X´ , ´Y´ o ´Z´ retornara falso
	De no encontrar ninguna de esas letras, retornara True y por ende se continuara con el juego
	Esta funcion se usa como condicion para la continuidad del juego, en caso de tornarse falsa se detiene el mismo
	
-convertir(columna, fila, opcion):
	Recibe la pocision a la que se quiere acceder y la opcion(base numerica que en que se encuentran)
	Esta funcion sirve para modularizar las funciones de conversion a las otras bases numericas ya que segun la opcion 
	que reciba es la funcion que empleara(ya sea conversion de binario, octal o hexadecimal a decimal)

-verificar_match(tablero , fila , columna , opcion):
	Recibe la matriz, la posicion (en decimal) y la base numerica con la que se ingreso la misma originalmente, 
	si la base numerica ingresada es igual a la base asociada a la letra de la posicion, esta se sobreescribe con un ´0´

-transformar_hexadecimal(hexa_x , hexa_y):
	Recibe la posicion que se quiere transformar, crea un diccionario con las letras correspondientes a la base hexadecimal
	y se les dan sus respectivos valores, luego cada 	coordenada(x e y) se recorre digito por digito y se van convirtiendo
	a el numero decimal, se crearon dos variables, a una se le dara la coordenada x convertida a decimal
 	mientras que a la otra la coordenada y convertida a decimal.	

-transformar_octal(octal_x , octal_y):
	Recibe la posicion que se quiere transformar, crea dos variables que contendrán las coordenadas una vez convertidas
	a decimal y luego cada coordenada se recorre digito a 	digito para ir convirtiendo a el numero en decimal. Una vez
	finalizado se le da el valor en decimal de cada coordenada a las dos variables crreadas inicialmente. 
	
-transformar_binario(binario_x , binario_y):
	Recibe la posicion que se quiere transformar, crea dos variables que contendrán las coordenadas una vez convertidas a 
	decimal y luego cada coordenada se recorre digito a 	digito para ir convirtiendo a el numero en decimal. Una vez 
	finalizado se le da el valor en decimal de cada coordenada a las dos variables crreadas inicialmente.
	
-validar_numero(opcion , x , y)
	Recibe la base numerica ingresada y la respectiva posicion(sin transformar)
	Sirve para evaluar que el numero sea correcto respecto a la base numerica en cuestion. En otras palabras,
	que sea parte del rango de digitos permitidos por la misma(Ej: No tener un 2 en un numero en binario)


Version de Python: 3.12.1