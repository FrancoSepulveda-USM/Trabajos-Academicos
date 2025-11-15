<!DOCTYPE html>
<html>
<body>
<?php
require 'funciones_checkin.php';//funciones para validar la disponibilidad e inscribir

$rut_cliente = $_POST['rut'];
$fecha_inicio = $_POST['fecha_inicio'];
$fecha_final = $_POST['fecha_final'];
$numero_habitacion = $_POST['numero_habitacion'];
$tipo = "double";

if(!habitacion_tipo($numero_habitacion, $tipo)){
    echo '<script>';
    echo 'var mensaje = "La habitacion pertenece a otra categoria";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "formulario_checkin.php"; };';  
    echo '</script>';
}else{
    if (validar_disponibilidad($fecha_inicio,$fecha_final,$numero_habitacion)){
        echo '<script>';
        echo 'var mensaje = "La habitacion no esta disponible, intente en otras fechas o visualice la disponibilidad en esa fecha";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkin.php"; };';  
        echo '</script>';
    }else{
        reservar_habitacion($fecha_inicio,$fecha_final,$numero_habitacion,$rut_cliente);
    }
}


?>
</body>
</html>