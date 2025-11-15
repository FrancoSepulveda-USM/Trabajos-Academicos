<!DOCTYPE html>
<html>
<body>


<?php
require 'conexion.php';
require 'funciones_checkin.php';
//Va Revisando la BD y va mostrando todas las habitaciones disponibles en el intervalo de fechas
$fecha_inicio = $_POST['fecha_inicio'];
$fecha_final = $_POST['fecha_final'];
$habitacion = intval($_POST['habitacion']);
$disponibles = validar_disponibilidad($fecha_inicio,$fecha_final,$habitacion);

$sql = "SELECT Tipo FROM habitaciones WHERE N_habitacion = ".$habitacion."";
$resultado = mysqli_query($conexion, $sql);
$filas=mysqli_fetch_assoc($resultado);
while(mysqli_next_result($conexion)){;}

if($disponibles){
    echo '<script>';
    echo 'var mensaje = "La habitacion '.$habitacion.' del tipo '.ucfirst($filas["Tipo"]).' NO esta disponible en las fechas indicadas, intente en otra fecha u otra habitacion";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "formulario_checkin.php"; };';  
    echo '</script>'; 
}else{
    echo '<script>';
    echo 'var mensaje = "La habitacion ' .$habitacion. ' del tipo '.ucfirst($filas["Tipo"]).' SI esta disponible entre las fechas ' .$fecha_inicio. ' y '.$fecha_final.' ! ";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "formulario_checkin.php"; };';  
    echo '</script>';       
}

?> 

</body>
</html>