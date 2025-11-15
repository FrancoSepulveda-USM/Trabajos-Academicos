% Resumen: Predicado utilizado para retornar el valor minimo de la lista, para eso la funcion
%          obtenerRango le pasa una lista ordenada de menor a mayor
%
% Parametros: - [A|_]: Lista ordenada que recibira.
%             - A: Valor de retorno.
%
minimo([A|_],A).

% Resumen: Recibe la lista con un solo elemento y retorna ese elemento.
%
% Parametros: - [A|[]]: Lista con un solo elemento.
%	      - A: Valor de retorno.
%
maximo([A|[]],A).

% Resumen: Recibe la lista ordenada desde obtenerRango y se llama recursivamente
%          pasando como argumento la cola de la lista con el fin de recorrerla
%          completamente y retornar el ultimo elemento de esta.
%
% Parametros: - [_|B]: Lista ordenada donde solo importa el valor de la cola.
%             - Max: Retorno de maximo
%
maximo([_|B],Max):- maximo(B,Max).

% Resumen: Alternativa de obtenerRango cuando una lista vacia es pasada como parametro,
%          devuelve 0 como retorno.
%
obtenerRango([],0):- !.

% Resumen: Alternativa de obtenerRango cuando una lista con solo 1 elemento es pasada como parametro,
%          devuelve 0 como retorno.
%
obtenerRango([_],0):- !.

% Resumen: Recibe una lista, la ordena de menor a mayor con el metodo sort y con esa lista ordenada
%          llama a los predicados maximo y minimo para obtener el numero Maximo y el numero Minimo,
%          finalmente la resta entre esas 2 variables se almacenan en la variable R,
%          retornando el valor resultante.
%
% Parametros: - L: Lista de los puntos de defensa.
%	      - R: Rango de esa lista.
%
obtenerRango(L,R):- sort(L,O),
                    maximo(O,MAX),
                    minimo(O,MIN),
                    R is MAX-MIN,
                    !.
