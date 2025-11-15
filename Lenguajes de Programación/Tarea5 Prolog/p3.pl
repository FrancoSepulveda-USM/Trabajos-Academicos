camino(p11,p12).
camino(p12,p13).
camino(p13,p14).
camino(p14,p15).
camino(p15,p25).
camino(p25,m).
camino(p11,p21).
camino(p21,p31).
camino(p13,p23).
camino(p23, p33).
camino(p33,p34).
camino(p34,m).

% Resumen: Verifica si el nodo pasado por parametro corresponde a la
%          meta, devolviendo true en ese caso.
%
% Parametros: -X: Nodo del laberinto
%
verificar(X):- X=m,
               !.

% Resumen: Verifica si el nodo pasado por parametro esta conectado
%          directamente a la meta, retornan true en ese caso.
%
% Parametros: -X: Nodo del laberinto
%
verificar(X):- camino(X,m),
               !.

% Resumen: Verifica si desde el nodo pasado por parametro se puede
%          llegar a la meta, esto lo logra mediante recursion.
%
% Parametros: -X: Nodo del laberinto
%
verificar(X):- camino(X,Y),
               verificar(Y),
               !.
