<h2>Checkout</h2>

<form action = "checkout.php" method = "POST" >
    <p>Ingrese el rut del huesped al que esta asignado la habitacion (SIN PUNTOS NI NUMERO VERIFICADOR)</p>
    <label for = "habitacion">Habitacion </label>
    <input required id = "habitacion" name = "habitacion" placeholder="Ej: 23"><br>
    <label for = "calificacion">Calificacion </label>
    <input required id = "calificacion" name = "calificacion" placeholder="Del 0 al 10"><br>
    <label for = "fecha_egreso">Fecha egreso </label>
    <input required type="date" id = "fecha_egreso" name = "fecha_egreso" > <br> 
    <button type = "submit">Ver Boleta</button><br><br>
    
</form> 

<form method = "POST" >
    <button type = "submit" formaction="index.php">Volver</button>
</form> 