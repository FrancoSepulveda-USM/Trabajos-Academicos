<!DOCTYPE html>
<html>
<?php
require 'conexion.php';
require 'funciones_tour.php';

$numero_habitacion = $_POST['numero_habitacion'];
$fecha = $_POST['fecha'];

if(!empty($_POST['id_eliminar'])){
    $id_reserva_tour = $_POST['id_eliminar'];
    bajar_cliente($id_reserva_tour);
    //header("Location: formulario_tours.php");
}else{
    $query = "SELECT reserva.id_reserva FROM reserva WHERE ((\"".$fecha."\" BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final) AND (reserva.N_habitacion = ".$numero_habitacion." ) AND (reserva.Validez = 1))";
    $resultado = mysqli_query($conexion,$query);
    $filas=mysqli_fetch_assoc($resultado);
    while(mysqli_next_result($conexion)){;}

    if(empty($filas['id_reserva'])){
        echo "La fecha no concuerda con su habitacion";
    }else{
        $id_reserva = $filas['id_reserva'];
        $query = "SELECT DISTINCT tours.id_tour, tours.Nombre, reserva_tour.id_reserva_tour,tours.Fecha , tours.Precio FROM tours, reserva , reserva_tour WHERE ( (tours.id_tour = reserva_tour.id_tour) AND (reserva_tour.id_reserva = ".$id_reserva ."))";
        $resultado2 = mysqli_query($conexion,$query);
        $filas2=mysqli_fetch_assoc($resultado2);
        while(mysqli_next_result($conexion)){;}
        if(empty($filas2['id_tour'])){
            echo "El cliente no esta inscrito en tours";
        }else{?>
            <table>
            <thead>
                <tr>
                    <th>Id de la reserva</th>
                    <th>Nombre</th>
                    <th>Fecha</th>
                    <th>Precio</th>
                </tr>
            </thead>
            <tbody>
            <h2>Horarios</h2><br>   
            <?php
            $resultado3 = mysqli_query($conexion,$query);
            while($filas3=mysqli_fetch_assoc($resultado3)){
                    ?>
                    <tr>
                        <td><?php echo $filas3['id_reserva_tour']." " ?></td>
                        <td><?php echo $filas3['Nombre']." " ?></td>
                        <td><?php echo $filas3['Fecha']." " ?></td>
                        <td><?php echo $filas3['Precio']." " ?></td>
                    </tr>
                    <?php }
                    while(mysqli_next_result($conexion)){;}}}
                    ?>
            </tbody>
            </table>
            <br><h2>Eliminar</h2>
            <form action="<?=$_SERVER['PHP_SELF']?>" method = "POST" >
                <input type="hidden" name="fecha" value="<?php echo $fecha; ?>">
                <input type="hidden" name="numero_habitacion" value="<?php echo $numero_habitacion; ?>">
                <label for = "id_eliminar">Id  </label>
                <input id = "id_eliminar" name = "id_eliminar" placeholder="Id de reserva"><br> 
                <button type = "submit">Eliminar</button>
            </form>  
        <?php }?>
        <br><br>
        <form>
            <button type = "submit" formaction="formulario_tours.php">Volver</button>
        </form>
    </html>