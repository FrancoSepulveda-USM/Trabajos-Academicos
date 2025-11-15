Integrantes: Franco Sepulveda, Felipe Duran

Paralelo: 201 

Debe ingresar la entrada inicial manualmente, K es el bit más significativo y L el menos significativo.

Sin importar la entrada, una vez llega al estado final(15) se devuelve al estado numero 12, 
generándose así un loop indefinidinadamente. El loop seria el siguiente: 12, 13, 14, 15, 12, 13, ....

Lo anteriormente mencionado no tiene implicancia alguna sobre la entrada y el camino hasta llegar al 15. 
Es decir, se genera la secuencia esperada y posterior a esto se entra en el loop mencionado. 

Se utilizó un Mux 2:1 que escoge entre la etapa inicial y la etapa siguiente, el funcionamiento del mux trata sobre que inicialmente escogerá el estado inicial y luego solo se eligen las etapas siguientes. De esta forma se puede realizar la secuencia correctamente y se arregla el problema de pasar todo el tiempo el mismo estado inicial a los flip flops.

Versión:  
	Logisim 2.7.1