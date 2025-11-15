<?php
require 'conexion.php';

function bajar_cliente($id_reserva_tour){
    global $conexion;
    $query = "DELETE FROM reserva_tour WHERE reserva_tour.id_reserva_tour = ". $id_reserva_tour ;
    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
    }else{
        echo '<script>';
        echo 'var aceptar = confirm("Se ELIMINO satisfactoriamente.");';
        echo 'if (aceptar) {';
        echo 'window.location.href = "formulario_tours.php";'; 
        echo '}';
        echo 'else {';
        echo 'window.location.href = "formulario_tours.php";'; 
        echo '}';
        echo '</script>';
    }
    return;
}

function inscribir_cliente($id_tour, $id_reserva){
    global $conexion;
    $query = "INSERT INTO reserva_tour (id_reserva , id_tour , validez_tour) VALUES ( ".$id_reserva." , ".$id_tour." , 1 )";

    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
    }else{
        echo '<script>';
        echo 'var mensaje = "Se RESERVO satisfactoriamente.";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_tours.php"; };';  
        echo '</script>';
    }
    return;
}

?>