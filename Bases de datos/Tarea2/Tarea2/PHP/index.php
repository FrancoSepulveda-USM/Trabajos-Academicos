<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>La diversion HOTEL</title>
</head>
<body>
    <h1>LA DIVERSION HOTEL</h1><br>
    <h3>Revisa nuestras habitaciones</h3>
    <form action = "formulario_checkin.php" method = "POST" >
        <button type = "submit">Reserva</button>
    </form> 
    <img src = "imagenes/hotel.png" width = "250"/>

    <h3>Realiza actividades con nosotros</h3>
    <form action = "formulario_tours.php" method = "POST" >
        <button type = "submit">Ver tours</button>
    </form>  

    <h3>Fin del servicio</h3>
    <form action = "formulario_checkout.php" method = "POST" >
        <button type = "submit">Check out</button>
    </form> 

    <h3>Reportes habitaciones</h3>
    <form action = "reportes.php" method = "POST" >
        <button type = "submit">Ver aca</button>
    </form> 


</body>
</html>