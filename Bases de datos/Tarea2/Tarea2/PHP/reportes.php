<!DOCTYPE html>
<html>
<?php
require 'conexion.php';
$query = "SELECT * FROM reportes";
$resultado = mysqli_query($conexion,$query);
while(mysqli_next_result($conexion)){;}
?>    
<body>
<h1>Reportes por habitacion </h1><br>
                <table>
                <thead>
                    <tr>
                        <th>Numero habitacion</th>
                        <th>Tipo</th>
                        <th>Fecha checkout</th>
                        <th>Calificacion</th>
                        <th>Monto tours</th>
                    </tr>
                </thead>
                <tbody>   
                <?php
                while($filas=mysqli_fetch_assoc($resultado)){
                        ?>
                        <tr>
                            <td><?php echo $filas['N_habitacion']." ";?></td>
                            <td><?php echo $filas['Tipo']." " ;?></td>
                            <td><?php echo $filas['Fecha_final']." " ;?></td>
                            <td><?php echo $filas['Calificacion']." " ;?></td>
                            <td><?php echo $filas['Total_tours']." " ;?></td>

                        </tr>
                        <?php 
                    }
                    
                        ?>
                </tbody>
                </table>

<br><br>
<form method = "POST" >
    <button type = "submit" formaction="index.php">Volver</button>
</form>  

</body>
</html>