<?php
require 'funciones_tour.php';
include 'conexion.php';
$sql = "select * from tours";
$resultado = mysqli_query($conexion,$sql);
$sql = "select distinct tours.Nombre from tours";
$resultado2 = mysqli_query($conexion,$sql);
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tours</title>
</head>
<body>
<h2>Paseos disponibles</h2><br>   
<?php
while($filas=mysqli_fetch_assoc($resultado2)){
                ?>
                <tr>
                    <td><?php echo $filas['Nombre'] ?></td>
                    <td><?php $nombre= str_replace(" ","",$filas['Nombre']);$nombre = "imagenes/".$nombre.".png";?><br></td>
                    <img src = <?php echo $nombre?> width = "170"/><br><br><br>
                </tr>
                <?php }
                while(mysqli_next_result($conexion)){;}
                ?>
    <table>
        <thead>
            <tr>
                <th>Nombre del Tour</th>
                <th>Lugar</th>
                <th>Fecha</th>
                <th>Precio</th>
            </tr>
        </thead>
        <tbody>
        <h2>Horarios</h2><br>   
        <?php while($filas=mysqli_fetch_assoc($resultado)){
                ?>
                <tr>
                    <td><?php echo $filas['Nombre']." " ?></td>
                    <td><?php echo $filas['Lugar']." " ?></td>
                    <td><?php echo $filas['Fecha']." " ?></td>
                    <td><?php echo $filas['Precio']." " ?></td>
                </tr>
                <?php }
                while(mysqli_next_result($conexion)){;}
                ?>
        </tbody>
    </table>

<br><h2>Inscribete en un paseo</h2>
<form action = "Inscribir_tour.php" method = "POST" >
    <p>Ingrese el rut del huesped al que esta asignado la habitacion (SIN PUNTOS NI NUMERO VERIFICADOR)</p>
    <label for = "rut">Rut </label>
    <input required id = "rut" name = "rut" placeholder="Ej: 01234567"><br>
    <label for = "numero_habitacion">Habitacion </label>
    <input required id = "numero_habitacion" name = "numero_habitacion" placeholder=""> <br>        
    <label for = "fecha">Fecha</label>
    <input required type="date" id = "fecha" name = "fecha" > <br>
    <label for = "nombre-tour">Nombre tour </label>
    <input required id = "nombre-tour" name = "nombre-tour" placeholder=""> <br>    
    <button type = "submit">Tomar</button>
    <br><br>
</form>   
<form method = "POST" >  
    <button type = "submit" formaction="formulario_tours.php">Volver</button> 
</form>  
</body>
</html>