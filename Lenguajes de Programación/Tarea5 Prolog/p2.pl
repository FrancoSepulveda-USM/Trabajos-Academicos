% Resumen: Recibe dos puntos y calcula la ditancia Manhattan entre ellos.
%
% Parametros: - punto(X,Y): Primer punto.
%	      - punto(A,B): Segundo punto.
%	      - R: Valor de retorno.
%
distManhattan(punto(X,Y),punto(A,B),R):-
		EX = abs(X-A),
		EY= abs(Y-B),
		R is EX+EY.

% Resumen: Caso de minDistManhattan cuando se pasa una lista vacia, retorna inf.
%
% Parametros: - punto(_,_): Punto P, en este caso no importa el valor de las coordenadas.
%	      - []: Lista vacia.
%	      - R: valor de retorno.
%
minDistManhattan(punto(_,_),[],R):-
		R = inf,
		!.

% Resumen: Recibe el punto P y la lista L con un solo punto, por lo que solo calcula la
%	   distancia Manhattan entre ambos.
%
% Parametros: - punto(X,Y): Punto P con sus coordenadas.
%	      - [P2]: P2 es un punto, entonces es una lista con un solo elemento(el punto).
%	      - R: Valor de retorno.
%
minDistManhattan(punto(X,Y),[P2],R):-
		distManhattan(punto(X,Y),P2, R), !.

% Resumen: Recibe el punto P y la lista L, mediante recursion y llamadas a el predicado
%	   distManhattan se encarga de calcular la distancia entre el punto P y cada punto
%	   presente en la lista, esto hasta recorrer toda la lista, retorna la
%	   menor distancia calculada.
%
% Parametros: - punto(X,Y): Punto P con sus coordenadas.
%	      - [P2|Resto]: Lista con los puntos.
%	      - R: Valor de retorno.
%
minDistManhattan(punto(X,Y),[P2|Resto],R):-
		distManhattan(punto(X,Y),P2, R1),
		minDistManhattan(punto(X,Y),Resto, R2),
		minimo(R1,R2,R), !.

% Resumen: Retorna el minimo entre dos numeros, caso en que el primer numero es menor o igual al segundo.
%
% Parametros: - X: Primer numero.
%	      - Y: Segundo numero.
%	      - R: Valor de retorno.
%
minimo(X,Y,R):- X =< Y , R is X, !.

% Resumen: Retorna el minimo entre dos numeros, caso en que el segundo numero es menor al primero.
%
% Parametros: - X: Primer numero.
%	      - Y: Segundo numero.
%	      - R: Valor de retorno.
%
minimo(X,Y,R):- Y < X, R is Y, !.





