<!DOCTYPE html>
<html>
    <head>
        <title>Tours</title>
    </head>
<body>
    <h1>Tours</h1><br>
<form action = "tour_disponibles.php" method = "POST" >
    <button type = "submit">Revisar disponibilidad</button><br><br>
</form>  

<h2>Dar de baja un paseo</h2>
<form action = "eliminar_tour.php" method = "POST" >
    <p>Ingrese el numero de habitacion y una fecha donde el cliente se encontrara en el hotel</p>
    <label for = "numero_habitacion"> </label>
    <input required id = "numero_habitacion" name = "numero_habitacion" placeholder="Numero de habitacion" > <br>    
    <label for = "fecha">Fecha</label>
    <input required type="date" id = "fecha" name = "fecha" > <br>  
    <button type = "submit">Ver Tours</button> <br><br>
</form>  

<form method = "POST" >
    <button type = "submit" formaction="index.php">Volver</button>
</form> 

</body>
</html>