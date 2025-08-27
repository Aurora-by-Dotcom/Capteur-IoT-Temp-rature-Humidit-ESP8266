#include<ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

const char* ssid = "wif name";
const char* password = "wifi password";

#define DHTPIN D4
#define DHTTYPE DHT22
DHT dht (DHTPIN , DHTTYPE); 

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(2000);
  WiFi.begin(ssid, password);
  Serial.print("Connexion au WiFi ...");
  while ( WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n Connecté");
  Serial.println("Adresse IP : ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if(client){
    Serial.println("Client connecté");
    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();
    if (isnan(temp) || isnan (humidity)){
      Serial.println("Erreur de lecture du capteur DHT22");
    }else{
      Serial.print("Température :");
      Serial.print(temp);
      Serial.println("C");
      Serial.print("Humidité :");
      Serial.print(humidity);
      Serial.println("%");
    }
    delay(2000);
    client.println("<!DOCTYPE html><html><head><meta charset='UTF-8'>"
      "<title>DHT22 - Température et Humidité</title>"
      "<style>"
      "body { font-family: Arial, sans-serif; background: #f0f0f0; display: flex; justify-content: center; align-items: center; height: 100vh;}"
      ".container { background: #ffffff; padding: 30px 50px; border-radius: 15px; box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1); text-align: center; }"
      "h1 { color: #333; }"
      "p { font-size: 1.5em; margin: 10px 0; color: #555; }"
      "</style></head><body>"
      "<div class='container'>"
      "<h1>Données du capteur DHT22</h1>"
      "<p><strong>Température :</strong> "
    );
    client.print(temp);
    client.println(" &deg;C</p><p><strong>Humidité :</strong> ");
    client.print(humidity);
    client.println(" %</p></div></body></html>");

    delay(1000);
    client.stop();
  }

}
