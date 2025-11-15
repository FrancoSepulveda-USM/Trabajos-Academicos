<?php
require 'conexion.php';
function set_checkout($calificacion,$id_reserva,$monto,$fecha_egreso,$monto_tours){
    global $conexion; 
    $query = "UPDATE reserva SET reserva.Calificacion = '$calificacion', reserva.Monto_pagado = '$monto', reserva.Fecha_final = '$fecha_egreso', reserva.Total_tours = '$monto_tours' WHERE reserva.id_reserva = '$id_reserva'";
    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
        return FALSE;
    }else{
        return TRUE;        
    }    
}

function calcular_monto($id_reserva, $fecha_egreso){
    global $conexion;
    $query = "SELECT habitaciones.Tipo , habitaciones.Precio, reserva.Fecha_inicial, habitaciones.N_habitacion ,DATEDIFF(\"".$fecha_egreso."\" ,reserva.Fecha_inicial) as delta FROM habitaciones , reserva WHERE ((reserva.id_reserva = ".$id_reserva.") AND (habitaciones.N_habitacion = reserva.N_habitacion))";
    $resultado = mysqli_query($conexion,$query);
    $filas=mysqli_fetch_assoc($resultado);?>
    <table>
    <thead>
        <tr>
        <th>Numero habitacion</th>
        <th>Tipo</th>
        <th>Fecha ingreso</th>
        <th>Fecha egreso</th>
        <th>Cantidad de dias</th>
        <th>Valor diario</th>
        </tr>
    </thead>
    <tbody>  
        <tr>
            <td><?php echo $filas['N_habitacion']." " ?></td>
            <td><?php echo $filas['Tipo']." " ?></td>
            <td><?php echo $filas['Fecha_inicial']." "; ?></td>
            <td><?php echo $fecha_egreso." "; ?></td>
            <td><?php echo $filas['delta']." "; $dias = $filas['delta']; ?></td>
            <td><?php echo $filas['Precio']." "; $precio = $filas['Precio']; ?></td><br>
        </tr>
    </tbody>
    </table>
        
<?php return ($dias*$precio);}


function eliminar_tours($id_reserva){
    global $conexion;
    $query = "DELETE FROM reserva_tour WHERE reserva_tour.id_reserva = ".$id_reserva." ;";
    $resultado = mysqli_query($conexion,$query);
    while(mysqli_next_result($conexion)){;}
    if(!$resultado){
        echo"Error al ejecutar el procedimiento ". mysqli_error($conexion);
        return FALSE;
    }else{
        return TRUE;        
    }

}




$calificacion = $_POST['calificacion'];
$fecha_egreso = $_POST['fecha_egreso'];

if(!empty($_POST['monto_total'])){
    $id_reserva = $_POST['id_reserva'];
    $monto_total = $_POST['monto_total'];
    $total_tours = $_POST['total_tours'];
    if(eliminar_tours($id_reserva) && set_checkout($calificacion,$id_reserva,$monto_total,$fecha_egreso,$total_tours)){
        echo '<script>';
        echo 'var mensaje = "Se realizo el CHECKOUT correctamente";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkout.php"; };';  
        echo '</script>';
    }else{
        echo '<script>';
        echo 'var mensaje = "No se pudo realizar el CHECKOUT, por favor intente nuevamente";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkout.php"; };';  
        echo '</script>';
    }

}else{
    $habitacion = $_POST['habitacion'];
    $query = "SELECT reserva.id_reserva FROM reserva WHERE ((\"".$fecha_egreso."\" BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final) AND (reserva.N_habitacion = ".$habitacion." ) AND (reserva.Validez = 1))";
    $resultado = mysqli_query($conexion,$query);
    $filas=mysqli_fetch_assoc($resultado);
    while(mysqli_next_result($conexion)){;}

    if(empty($filas['id_reserva'])){
        echo '<script>';
        echo 'var mensaje = "Datos incongruentes, ingrese nuevamente";';
        echo 'alert(mensaje);';  
        echo '{ window.location.href = "formulario_checkout.php"; };';  
        echo '</script>';
    }else{
        $id_reserva = $filas['id_reserva'];
        $query = "CALL tours_checkout( ".$id_reserva." , \"".$fecha_egreso."\")";
        $resultado2 = mysqli_query($conexion,$query);
        $total_tours = 0;
        ?><h1>Detalle estadia</h1>
                <table>
                <thead>
                    <tr>
                        <th>Nombre</th>
                        <th>Precio</th>
                    </tr>
                </thead>
                <tbody>   
                <?php
                while($filas2=mysqli_fetch_assoc($resultado2)){
                        ?>
                        <tr>
                            <td><?php echo $filas2['Nombre']." " ?></td>
                            <td><?php echo $filas2['Precio']." "; $total_tours +=$filas2['Precio']; ?></td>
                        </tr>
                        <?php 
                    }
                while(mysqli_next_result($conexion)){;} 
                    }
                        ?>
                </tbody>
                </table>
                <?php 
                $total_habitacion = calcular_monto($id_reserva,$fecha_egreso);
                echo "<br> El total a pagar en tours es ".$total_tours . " CLP";  
                echo"<br> El total a pagar por el uso de la habitacion es ". $total_habitacion." CLP<br>";
                echo"<br> TOTAL ". ($total_habitacion+ $total_tours)." CLP<br>";

                ?>




    <form action="<?=$_SERVER['PHP_SELF']?>" method = "POST" >
        <input type="hidden" name="calificacion" value="<?php echo $calificacion ?>">
        <input type="hidden" name="fecha_egreso" value="<?php echo $fecha_egreso; ?>">
        <input type="hidden" name="id_reserva" value="<?php echo $id_reserva ?>">
        <input type="hidden" name="monto_total" value="<?php echo ($total_habitacion+ $total_tours) ?>">
        <input type="hidden" name="total_tours" value="<?php echo $total_tours ?>">
        <button type = "submit">Checkout</button><br><br>
        <button type = "submit" formaction="formulario_checkout.php">Volver</button>
    </form>  

<?php } ?>