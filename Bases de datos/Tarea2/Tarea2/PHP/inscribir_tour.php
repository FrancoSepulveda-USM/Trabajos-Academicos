<?php
require 'conexion.php';
require 'funciones_tour.php';

$rut_cliente = $_POST['rut'];
$numero_habitacion = $_POST['numero_habitacion'];
$fecha = $_POST['fecha'];
$tour = $_POST['nombre-tour'];

$query = "SELECT reserva.id_reserva FROM reserva WHERE ((\"".$fecha."\" BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final) AND (reserva.N_habitacion = ".$numero_habitacion." ) AND (reserva.rut = ".$rut_cliente."))";
$resultado = mysqli_query($conexion,$query);
$filas=mysqli_fetch_assoc($resultado);
while(mysqli_next_result($conexion)){;}

$query = "SELECT tours.id_tour FROM tours WHERE ((\"".$fecha."\"= tours.Fecha) AND (tours.Nombre = \"".$tour." \"))";
$resultado2 = mysqli_query($conexion,$query);
$filas2=mysqli_fetch_assoc($resultado2);
while(mysqli_next_result($conexion)){;}

if(empty($filas2['id_tour'])){
    //echo "Los datos ingresados no corresponden, ingresar nuevamente";
    echo '<script>';
    echo 'var mensaje = "Los datos ingresados no corresponden, ingresar nuevamente";';
    echo 'alert(mensaje);';  
    echo '{ window.location.href = "tour_disponibles.php"; };';  
    echo '</script>';
}else{
    if(empty($filas['id_reserva'])){
        echo '<script>';
        echo 'var mensaje = "La fecha no concuerda con la estadia del cliente";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "tour_disponibles.php"; };';  
        echo '</script>';
    }else{
        $id_reserva = $filas['id_reserva'];
        $id_tour = $filas2['id_tour'];
        inscribir_cliente($id_tour, $id_reserva);
    }
}



?>