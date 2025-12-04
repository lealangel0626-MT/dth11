#include <WiFi.h>
#include <HTTPClient.h>
#include "DHTesp.h"

DHTesp dht;

const int pinDHT = 4;  //aqui le decimos en que pin esta conectado el cable de datos del sensor al esp32

//datos internet
const char* name = "IZZI-0EF5";
const char* password = "CDMYUTZZ2M2M";

void setup() {
  Serial.begin(115200);

  //dth11 inicio
  dht.setup(pinDHT, DHTesp::DHT11);

  Serial.println("Conectando al WiFi...");
  WiFi.begin(name, password);

  //conectandose 
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  // LEER SENSOR
  TempAndHumidity datos = dht.getTempAndHumidity();

  float temperatura = datos.temperature;
  float humedad = datos.humidity;

  //esto muestra el estado del sensor es decir si funciona correctamento o no
  Serial.println("Estado del sensor: " + String(dht.getStatusString()));

  //mostramos los datos
  Serial.println("Temperatura: " + String(temperatura) + " °C");
  Serial.println("Humedad: " + String(humedad) + " %");
  Serial.println("----------------");

  //aqui enva datos solo si hay wifi
  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;
//aqui agregamos nuetsra ip de la laptop mediante un hhtp para mandar los datos ala BD
    String url = "http://192.168.0.87/conexion.php?temp=" 
                 + String(temperatura) + "&hum=" + String(humedad);

    http.begin(url);
    int codigo = http.GET();

    if (codigo > 0) {
      Serial.println("Servidor respondio:");
      Serial.println(http.getString());
    } else {
      Serial.println("Error al enviar datos");
    }

    http.end();
  }

  delay(60000);//60 segundos
}
