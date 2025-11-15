<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Editar</title>
</head>
<script type="text/javascript">
    function ConfirmDelete(){
        var respuesta = confirm("Estas seguro que deseas eliminar tu reserva?");
        if(respuesta == true){
            return True;
        }
        else{
            return False;
        }
    }


</script>
<body>
    <h1>Editar Reserva</h1>
    <h2>Habitaciones reservadas</h2>

    <?php
        require 'conexion.php';
        $rut_cliente = $_POST['rut'];
        //A partir del rut se consiguen todas las reservas activas del cliente
        $query = "CALL Consultar_rut(".$rut_cliente.")";
        $resultado = mysqli_query($conexion,$query);
        //$filas=mysqli_fetch_assoc($resultado);
        //echo $filas['N_habitacion']; 
        //echo $filas['Fecha_inicial'];
        //echo $filas['Fecha_final'];
    ?>
            <table>
            <thead>
                <tr>
                    <th>Habitacion</th>
                    <th>Fecha inicial</th>
                    <th>Fecha final</th>
                    <th>Tipo</th>
                </tr>
            </thead>
            <tbody>
                <?php while($filas=mysqli_fetch_assoc($resultado)){
                ?>
                <tr>
                    <td><?php echo $filas['N_habitacion'] ?></td>
                    <td><?php echo $filas['Fecha_inicial'] ?></td>
                    <td><?php echo $filas['Fecha_final'] ?></td>
                    <td><?php echo $filas['Tipo'] ?></td>

                </tr>
                <?php }
                while(mysqli_next_result($conexion)){;}
                ?>
            </tbody>
        </table>
    <br><br>      
    <h2>Ingrese para modificar</h2>        
    <form method="POST">
        <input type="hidden" name="rut" value="<?php echo $rut_cliente; ?>">
        <p>Datos Actuales</p>
        <label for = "habitacion"> </label>
        <input id = "habitacion" name = "habitacion" placeholder="Numero de habitacion"><br>
        <label for = "fecha_inicio">Fecha inicial </label>
        <input type="date" id = "fecha_inicio" name = "fecha_inicio" > <br>
        <label for = "fecha_final">Fecha final </label>
        <input type="date" id = "fecha_final" name = "fecha_final" > <br>
        <button type="submit" formaction="eliminar_cliente.php" onclick="return ConfirmDelete()">Eliminar</button><br><br>
        <p>Nuevos Datos</p> 
        <input type="hidden" name="rut" value="<?php echo $rut_cliente; ?>">
        <label for = "habitacion_nueva"> </label>
        <input id = "habitacion_nueva" name = "habitacion_nueva" placeholder="Numero de habitacion"><br>
        <label for = "fecha_inicio_nueva">Fecha inicial </label>
        <input type="date" id = "fecha_inicio_nueva" name = "fecha_inicio_nueva" > <br>
        <label for = "fecha_final_nueva">Fecha final </label>
        <input type="date" id = "fecha_final_nueva" name = "fecha_final_nueva" > <br>   
        <!--<button type="submit" formaction="resultado_modificacion.php">Modificar</button> <br> <br><br> --> 
        <button type="submit" formaction="prueba_mod.php">Modificar</button>  <br> <br>
        <button type="submit" formaction="formulario_checkin.php">Volver</button> <br>    
    </form> 

</body>
</html>