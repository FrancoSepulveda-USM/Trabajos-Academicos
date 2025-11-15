<!DOCTYPE html>
<html>
    <head>
        <title>Reserva Habitacion</title>
    </head>
<body>
    <h1>Reserve la habitacion</h1> 

<br><h2>Habitacion Single</h2>
<!--IMAGEN HABITACION --> 

<img src = "imagenes/habitacion_simple1.png" width = "250"/>
<table style = "border: 2px solid black">
    <tr>
        <td>Precio:</td>
        <td>100000 CLP</td>
    </tr>
</table>
<form action = "checkin_single.php" method = "POST" >
    <p>Ingrese el rut del huesped al que esta asignado la habitacion (SIN PUNTOS NI NUMERO VERIFICADOR)</p>
    <label for = "rut">Rut </label>
    <input required id = "rut" name = "rut" placeholder="Ej: 01234567"><br>
    <label for = "numero_habitacion">Habitacion </label>
    <input required id = "numero_habitacion" name = "numero_habitacion" > <br>
    <p>Seleccione fecha</p>
    <label for = "fecha_inicio">Fecha inicial </label>
    <input required type="date" id = "fecha_inicio" name = "fecha_inicio" > <br>
    <label for = "fecha_final">Fecha final </label>
    <input required type="date" id = "fecha_final" name = "fecha_final" > <br> 

  
    <button type = "submit">Tomar</button>
</form>  

<br><h2>Habitacion Double</h2>
<img src = "imagenes/habitacion_doble1.png" width = "250"/>
<!--IMAGEN HABITACION --> <br>
<table style = "border: 2px solid black">
    <tr>
        <td>Precio:</td>
        <td>150000 CLP</td>
    </tr>
</table>
<form action = "checkin_double.php" method = "POST" >
    <p>Ingrese el rut del huesped al que esta asignado la habitacion (SIN PUNTOS NI NUMERO VERIFICADOR)</p>
    <label for = "rut">Rut </label>
    <input required id = "rut" name = "rut" placeholder="Ej: 01234567"><br>
    <label for = "numero_habitacion">Habitacion </label>
    <input required id = "numero_habitacion" name = "numero_habitacion" > <br>        
    <p>Seleccione fecha</p>
    <label for = "fecha_inicio">Fecha inicial </label>
    <input required type="date" id = "fecha_inicio" name = "fecha_inicio" > <br>
    <label for = "fecha_final">Fecha final </label>
    <input required type="date" id = "fecha_final" name = "fecha_final" > <br> 
    <button type = "submit">Tomar</button>
</form>  

<br><h2>Habitacion King</h2>
<img src = "imagenes/habitacion_King2.png" width = "250"/>
<!--IMAGEN HABITACION --> <br> 
<table style = "border: 2px solid black">
    <tr>
        <td>Precio:</td>
        <td>200000 CLP</td>
    </tr>
</table>
<form action = "checkin_king.php" method = "POST" >
    <p>Ingrese el rut del huesped al que esta asignado la habitacion (SIN PUNTOS NI NUMERO VERIFICADOR)</p>
    <label for = "rut">Rut </label>
    <input required id = "rut" name = "rut" placeholder="Ej: 01234567"><br>
    <label for = "numero_habitacion">Habitacion </label>
    <input required id = "numero_habitacion" name = "numero_habitacion"> <br>        
    <p>Seleccione fecha</p>
    <label for = "fecha_inicio">Fecha inicial </label>
    <input required type="date" id = "fecha_inicio" name = "fecha_inicio" > <br>
    <label for = "fecha_final">Fecha final </label>
    <input required type="date" id = "fecha_final" name = "fecha_final" > <br> 
    <button type = "submit">Tomar</button>
</form> 

<br><h2>Checkear disponibilidad</h2>

<form action = "disponibles.php" method = "POST" >
    <h3>Por habitacion</h3>
    <label for = "habitacion"> </label>
    <input required id = "habitacion" name = "habitacion" placeholder="Numero de habitacion"><br>
    <label for = "fecha_inicio">Fecha inicial </label>
    <input required type="date" id = "fecha_inicio" name = "fecha_inicio" > <br>
    <label for = "fecha_final">Fecha final </label>
    <input required type="date" id = "fecha_final" name = "fecha_final" > <br>  
    <button type = "submit">Revisar disponibilidad</button>
</form> 

<br><h2>Opciones del cliente</h2>
<p>Modifique o elimine informacion del cliente</p>
<form method="POST">
    <p>Ingrese el rut del huésped al que está asignada la habitación (SIN PUNTOS NI NÚMERO VERIFICADOR)</p>
    <label for="rut">Rut:</label>
    <input required id="rut" name="rut" placeholder="Ej: 01234567">
    <button type="submit" formaction="editar_cliente.php">Modificar</button>
</form>
<br><br>
<form method = "POST" >
    <button type = "submit" formaction="index.php">Volver</button>
</form>

</body>
</html>


