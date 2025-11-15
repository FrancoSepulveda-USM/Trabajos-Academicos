<?php
require 'funciones_checkin.php';
$rut_cliente = $_POST['rut'];
$fecha_inicio = $_POST['fecha_inicio'];
$fecha_final = $_POST['fecha_final'];
$numero_habitacion = $_POST['habitacion'];

$fecha_inicio_nueva = $_POST['fecha_inicio_nueva'];
$fecha_final_nueva = $_POST['fecha_final_nueva'];
$habitacion_nueva = $_POST['habitacion_nueva'];


if(empty($habitacion_nueva)){
    $habitacion_nueva = $numero_habitacion;
}

//id del registro a modificar
$query = "CALL Get_idReserva(".$rut_cliente.",\"".$fecha_inicio."\",\"".$fecha_final."\",".$numero_habitacion.");";
$resultado = mysqli_query($conexion,$query);
$filas=mysqli_fetch_assoc($resultado); 
$id_reserva = $filas["id"];
while(mysqli_next_result($conexion)){;}

$query2 = "CALL Disponibilidad_update(".$habitacion_nueva.",\"".$fecha_inicio_nueva."\",\"".$fecha_final_nueva."\");";
$resultado2 = mysqli_query($conexion,$query2);
$filas2=mysqli_fetch_assoc($resultado2); 
$id_reserva2 = $filas2["id"];
$cantidad = $filas2["num_reservas"];
while(mysqli_next_result($conexion)){;}



if(($cantidad == 0) || ($cantidad==1 && $id_reserva == $id_reserva2)){
    $query = "CALL Update_reserva(".$id_reserva.",\"".$fecha_inicio_nueva."\",\"".$fecha_final_nueva."\",".$habitacion_nueva.");";
    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
    }else{
        echo '<script>';
        echo 'var mensaje = "Se MODIFICO satisfactoriamente.";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkin.php"; };';  
        echo '</script>';
    }
}else{
    echo"La habitacion no esta disponible, intente en otras fechas o visualice la disponibilidad en esa fecha";
    //header("Location: editar_cliente.php?rut=$rut_cliente");
}

?>
<form method="POST">
    <input type="hidden" name="rut" value="<?php echo $rut_cliente; ?>">
    <button type="submit" formaction="editar_cliente.php">Volver</button> <br>    
</form> 