<?php
//Se dejo en un archivo para hacerlo menos tedioso en caso de  
//cambiar el nombre de alguno de los componentes

$conexion = mysqli_connect("localhost","root","","hotel");

if (!$conexion) {
    die("Error al conectar a la base de datos: " . mysqli_connect_error());
} 

?>