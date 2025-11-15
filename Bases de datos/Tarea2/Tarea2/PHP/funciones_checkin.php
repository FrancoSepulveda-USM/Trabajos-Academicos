<?php
require 'conexion.php';
//numero es el numero de habitacion

//Si no esta disponible retorna True, si esta disponible False
function validar_disponibilidad($fecha_inicial,$fecha_final,$numero){
    global $conexion;
    $query = "CALL Revisar_disponibilidad(\"".$fecha_inicial."\",\"".$fecha_final."\",".$numero.")";
    $resultado = mysqli_query($conexion,$query);  
    $filas=mysqli_fetch_assoc($resultado); 
    while(mysqli_next_result($conexion)){;}
    
    if($filas['num_reservas'] != 0){
        return TRUE;
    }else{
        return FALSE;
    }


}



function habitacion_tipo($num,$tipo){
    global $conexion;
    $query = "Select count(*) as cantidad from habitaciones where (habitaciones.N_habitacion = " .$num. " and habitaciones.Tipo = \"".$tipo."\");";
    $resultado = mysqli_query($conexion,$query);
    $filas=mysqli_fetch_assoc($resultado); 
    while(mysqli_next_result($conexion)){;}
    if($filas['cantidad']==0){
        return FALSE;
    }else{
        return TRUE;
    }
    
}

function reservar_habitacion($fecha_inicial,$fecha_final,$numero,$rut){
    global $conexion;
    $query = "CALL Insercion_reservas( ".$rut.",\"".$fecha_inicial."\",\"".$fecha_final."\",".$numero.")";
    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
    }else{
        echo '<script>';
        echo 'var mensaje = "Se realizo el CHECKIN correctamente";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkin.php"; };';  
        echo '</script>';
    }
    //mysqli_close($conexion);
    return ;
}

?>