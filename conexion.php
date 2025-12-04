<?php
$servername = "localhost";
$username = "root";
$password = "";
$dbname = "DTH";

$conn = new mysqli($servername, $username, $password, $dbname);

if ($conn->connect_error) {
    die("Error en la conexion: " . $conn->connect_error);
}

if (isset($_GET["temp"]) && isset($_GET["hum"])) {

    $temp = $_GET["temp"];
    $hum = $_GET["hum"];

    date_default_timezone_set('America/Mexico_City');
    $fecha = date("Y-m-d");
    $hora = date("H:i:s");

    $sql = "INSERT INTO datos_sensor (temperatura, humedad, fecha, hora)
            VALUES ('$temp', '$hum', '$fecha', '$hora')";

    if ($conn->query($sql) === TRUE) {
        echo "Dato insertado correctamente";
    } else {
        echo "Error: " . $conn->error;
    }
} else {
    echo "Faltan datos: envía temp y hum";
}

$conn->close();
?>