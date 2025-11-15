Nombres: Franco Sepúlveda ; Felipe Duran
Paralelo: 201, 200
--------------------------------------------------------------------------------------------------------------------------------------
## ⚙️ Requerimientos del Sistema
Para la correcta ejecución y visualización del proyecto, se requieren los siguientes componentes de software:

* **Servidor Local:** XAMPP (versión 8.2.12 o superior) [cite: 52]
* **Lenguaje de Scripting:** PHP (versión 8.2.12 o superior) [cite: 52]
* **Gestor de Base de Datos:** MySQL (incluido en XAMPP)

--------------------------------------------------------------------------------------------------------------------------------------
## 📚 Descripción del Proyecto

El proyecto es un sistema de gestión para un hotel que permite la administración de **reservas de habitaciones** y **tours**. Controla la disponibilidad de las habitaciones, gestiona el proceso de **check-in** y **checkout** (estableciendo la validez de la reserva), calcula los costos totales de la estadía (hospedaje + tours), y permite la generación de reportes históricos.

--------------------------------------------------------------------------------------------------------------------------------------

Indicaciones: 
Para importar la base de datos debe primero crear una base de datos y ahí recién importar. Se recomienda que la base de datos se llame "hotel" ya que ese es el nombre puesto en la conexión hecha en los archivos php. Si le pone otro nombre a la base de datos, puede cambiar el nombre en "conexión.php".
La ruta de la pagina web es Tarea2/PHP
Para que cada tour tenga una imagen asociada, se debe guardar la imagen en la carpeta "imágenes" con el nombre indicado en los supuestos.

Supuestos: 
	-Solo usar imágenes en formato .png
	-El nombre de las fotos de los tours debe respetar la escritura de sus nombres en la base de datos
	(EJ: Para el tour "Volcan Osorno" poner la imagen con el nombre "VolcanOsorno.png").
	-Se ingresa correctamente el nombre del tour a la hora de inscribir a un cliente(respetando el tipado
	de lo mostrado en pantalla).
	-La fecha de inicio siempre debe ser menor a la de termino a la hora de hacer checkin.
	-La persona no intentara reservar el mismo tour(misma fecha y mismo nombre) mas de 1 vez, en caso de hacerlo se registraran dos reservas de tours
	y por ende se cobrara dos veces a la hora de realizar el checkout.
	-La fecha inicial de una reserva de habitación no puede ser igual a la fecha final de otra reserva de la misma habitación. Es decir, si una 
	habitación se reserva hasta la fecha 2024-05-19, no se puede reservar esa misma habitación con fecha inicial 2024-05-19.
	-Las reservas tienen que ser de una cantidad de dias mayor a uno. No sirven reservas donde el cliente llega y se va el mnismo dia(esto también significa que no se puede hacer el checkout el mismo dia que inicio la reserva).


Procedimientos: 
	-Consultar_rut: 
	Parametros-> rut_cliente(int)
	Descripcion-> A partir de el rut del cliente se seleccionan todas las reservas que este tiene.

	-Disponibilidad_update: 
	Parámetros-> numerodehabitacion(int), fechainicial(date), fechafinal(date) 
	Descripcion-> Lo que hace es contar cuantas reservas activas hay para la habitación entregada entre la fecha inicial y la fecha final pasada por 
	argumento y aparte entrega 1 id de esas reservas. 	

	-Eliminar_cliente: 
	Parametros-> id(int)
	Descripcion-> Se encarga de eliminar la reserva de la habitación junto con los tours reservados asociados a esa reserva.

	-Get_idReserva:
	Parametros-> rut_ingresado(int), F_Inicial_ingresada(date), F_Final_ingresada(date), num_ingresado(int)
	Descripcion-> Entrega el id de la reserva asociada al rut, numero de habitación, fecha inicial y fecha inicial pasada por parámetro. 

	-Get_idReserva_habitacion:
	Parametros-> fecha_ingresada(date), habitacion_ingresada(int)
	Descripcion-> Entrega el id de la reserva de la habitación a partir del numero y la fecha ingresada por parámetro.

	-Get_tours: 
	Parametros-> rut_ingresado(int)
	Descripcion-> Entrega los tours reservados por el cliente a partir de su rut.

	-Insercion_reservas:
	Parametros-> rut_cliente(int), F_inicial(date), F_final(date), num(int)
	Descripcion-> Inserta un nuevo registro en la tabla de reservas con los valores del rut, fecha inicial, fecha final y numero de habitación pasados por parámetros.

	-Revisar_disponibilidad:
	Parametros-> F_inicial(date), F_final(date), Num(int)
	Descripcion-> Cuenta la cantidad de reservas hechas para la habitación de numero Num entre las fechas F_inicial y F_final.

	-Update_reserva: 
	Parametros-> id_ingresado(int), fecha_inicial_ingresada(date), fecha_final_ingresada(date), num_ingresado(int)
	Descripcion-> Modifica la reserva actualizando el numero de habitación, fecha inicial y fecha final.

	-tours_checkout
	Parametros->id_ingresado(int), fecha_ingresada(date)
	Descripcion-> Entrega los tours que hizo determinado cliente con el hotel, se identifica la reserva con el id_ingresado y la fecha_ingresada hace referencia
	a la fecha en que hizo el checkout el cliente. Permite que en caso de que un cliente haga checkout antes de lo estimado no se le cobren los tours a los que
	no pudo asistir.


Views: 
	-ocupados: Muestra todas las reservas que estén en un estado valido, es decir todas las ocupadas. Se basa en la 	
	tabla reservas y su componente "Validez", la que indica si es una reserva vigente o no (en otras palabras se ve 
	si se hizo el checkout por cada reserva). 

	-checkout: Muestra todas las reservas que ya han hecho checkout(con todos sus atributos). Se basa en la tabla reservas 
	y su componente "Validez", la que indica si es una reserva vigente o no.

	-reportes: Muestra todas las reservas que ya han hecho checkout(solo con los atributos requeridos) Se basa en la tabla
	reservas y su componente "Validez", la que indica si es una reserva vigente o no. En este caso muestra Monto pagado por tours
	(Monto_tours), numero de la habitación (N_habitacion), fecha en que se realizo el checkout(Fecha_final), calificación 
	ingresada en la reserva (Calificacion).


Triggers: 
	-valido: Cuando se ingresa una reserva se setea su validez en 1 (La reserva es valida y por ende la habitación estará ocupada
	en las fechas que indique el registro). 

	-set_validez: Hace lo mismo que el anterior pero con la inserción de las reservas de los tours.

	-disponibles: Cuando se agrega la calificación y monto_total al registro en reserva, se establece su Validez en 0,
	lo cual indicaría que esa reserva pasa a no ser valida, debido a que se hizo el checkout.
	
	
--------------------------------------------------------------------------------------------------------------------------------------
Tablas:

habitaciones: Guarda todas las habitaciones del hotel con los siguientes atributos:

	-N_habitacion(int) {PK}: Numero de la habitacion
	-Tipo(string): Tipo de la habitación("single", "double" o "king")
	-Precio(int): Precio de la habitación.


reserva: Contiene todas las reservas de habitaciones hechas, tanto las activas como las historicas(Reservas de habitaciones a las 
		que ya se les hizo el checkout). Tiene los 	siguientes atributos:

	-id_reserva(int) {PK}: Identificador de la reserva. **AUTO INCREMENTAL**
	-N_habitacion(int) <FK>: Numero de la habitación reservada.
	-rut(int): Rut del cliente al que se le reservo la habitación.
	-Fecha_inicial(date): Fecha del inicio de la reserva.
	-Fecha_final(date): Fecha en la que termina la reserva.
	-Validez(bool): Es un indicador el cual si es 1 significa que la reserva es valida, es decir, la habitación asociada a la reserva 
					esta ocupada y por tanto no esta disponible(en las fechas indicadas en la misma reserva), si validez es 0 significa 
					que a la habitación reservada ya se le hizo el checkout, por lo que queda guardada como una reserva historica. 
					Cabe recalcar que Validez inicialmente es 1 y pasa a ser 0 cuando se hace el checkout de la reserva.
	-Calificación(int): Calificación que se le da a la habitación reservada una vez se hace el checkout. Cabe recalcar que este atributo
						inicialmente es nulo y solo se otorga cuando se hace checkout, toma valores del 1 al 10.
	-Monto_pagado(int): Es el costo total de la estadia en el hotel, contando los días de hospedaje, el tipo de habitación y la cantidad
						de tours que el cliente realizó. Cabe recalcar que este atributo inicialmente es nulo y solo se otorga cuando se hace checkout.
	-Total_tours(int): Es el costo total de los tours que hizo el cliente durante el hospedaje. Cabe recalcar que este atributo inicialmente
						es nulo y solo se otorga cuando se hace checkout.


reserva_tour: Tabla que almacena las reservas de los tours asociados a las habitaciones reservadas. Tiene los siguientes atributos:

	-id_reserva_tour(int) {PK}: Identificador de la reserva del tour. **AUTO INCREMENTAL**
	-id_reserva(int) <FK>: id de la reserva que agendo del tour. A traves de el se obtiene la habitación a la que se le reservó el tour y rut del cliente.
	-id_tour(int) <FK>: Tour reservado.
	-validez_tour(bool): Indica si el tour esta valido o no. (FINALMENTE ESTE ATRIBUTO NO LO UTILIZAMOS EN LA IMPLEMENTACION)
	
	
tour: Guarda todos los tours que realiza el hotel con los siguientes atributos:

	-id_tour(int) {PK}: Identificador del tour. **AUTO INCREMENTAL**
	-Nombre(string): Nombre del tour.
	-Lugar(string): Lugar en donde se realiza el tour.
	-Transporte(string): Transporte en que se hace el tour.
	-Fecha(date): Fecha en la que se realiza el tour.
	-Precio(int): Precio del tour.
--------------------------------------------------------------------------------------------------------------------------------------

**Para Ejecutar la Página Web:**

1. **Iniciar el Servidor:** Abra el panel de control de XAMPP e inicie los servicios de **Apache** y **MySQL**.
2. **Acceder a la Ruta:** En su navegador, ingrese la siguiente dirección: **http://localhost/Tarea2/PHP**

--------------------------------------------------------------------------------------------------------------------------------------

Versión: 
	XAMPP 8.2.12
	php 8.2.12