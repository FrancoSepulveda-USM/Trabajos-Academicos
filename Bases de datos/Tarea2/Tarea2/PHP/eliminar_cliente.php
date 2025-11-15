<!DOCTYPE html>
<html lang="en">
</head>
<body>
<?php
require 'conexion.php';

$rut_cliente = $_POST['rut'];
$fecha_inicio = $_POST['fecha_inicio'];
$fecha_final = $_POST['fecha_final'];
$numero_habitacion = $_POST['habitacion'];

$query = "CALL Get_idReserva(".$rut_cliente.",\"".$fecha_inicio."\",\"".$fecha_final."\",".$numero_habitacion.");";
$resultado = mysqli_query($conexion,$query);
$filas=mysqli_fetch_assoc($resultado); 
$id_reserva = $filas["id"];
while(mysqli_next_result($conexion)){;}
if(empty($id_reserva)){
    echo '<script>';
    echo 'var mensaje = "Datos incongruentes, ingrese nuevamente";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "formulario_checkin.php"; };';  
    echo '</script>';
}else{
    $query = "CALL Eliminar_cliente(".$id_reserva.");";
    mysqli_query($conexion,$query);
    echo '<script>';
    echo 'var mensaje = "Reserva ELIMINADA correctamente";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "formulario_checkin.php"; };';  
    echo '</script>';
}

?>

</body>
</html>