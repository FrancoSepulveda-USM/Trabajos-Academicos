Integrantes: Franco Sepulveda, Felipe Duran
Paralelo: 201, 200

Se importa la query en mysql y esta se ejecuta en su totalidad, despues de esto ya quedan listas todas las tablas. 
Si tiene creada una base de datos con el nombre "tarea3" entonces puede cambiar las 2 primeras líneas de la consulta, 
quedando create database X y use X, donde X es el nombre que se estime conveniente.

En caso de no querer indexar el atributo carrera de la tabla extranjeros, omitir esa parte de la query(Esta consulta se 
encuentra en la parte final por lo mismo) 

Una vez importada la base de datos, se recomienda utilizar la opcion: Database->Reverse Engineer. Esto para visualizar graficamente
el modelo relacional obtenido a partir de la definicion del diseño fisico. 

Explicacion diseño físico:
	Se agregan ids a ambas entidades auxiliares, tanto a universidad_chileno_cartavideo y extranjero_asignatura. Lo mencionado 
	se realizó para no perder la cardinalidad con opcionalidad que tienen con asignatura y universidad. A su vez se agregan 
	las siguientes condiciones en las tablas: 

	-universidad_chileno_cartavideo: “Id_Est” e “Id_Universidad” únicos en su conjunto, eso provocará no tener redundancia en los registros 
	-extranjero_asignatura: “Id_Est” e “Id_Asi” únicos en su conjunto, eso provocará no tener redundancia en los registros 
	Esa unicidad se logra a través de la sentencia UNIQUE KEY.

Explicación índices:
	Decidimos indexar mediante el método bitmap el atributo carrera de la tabla extranjeros, esto con el fin de realizar 
	consultas más rápidas a la hora de consultar alumnos según la carrera. Creemos que esto sería eficiente ya que 
	segmentaria a los alumnos extranjeros según ese criterio, el cual nosotros creemos que sería un filtro recurrente a la 
	hora de realizar consultas a la BD. Otros atributos que creemos que podrían ser útiles serían los créditos de las asignaturas 
	y el promedio de notas(promNotas) de estudiantes chilenos(chileno_cartavideo).


Version: 
	MySQL Workbench 8.0.36 community 