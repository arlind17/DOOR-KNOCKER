#include <Servo.h>
#include <WiFiS3.h>

char ssid[] = "wifi";
char pass[] = "password";

Servo myServo;
WiFiServer server(80);


void setup() {
  // put your setup code here, to run once:
  myServo.attach(7);
  Serial.begin(9600);
  delay(2000);
  Serial.println("SETUP STARTED");
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.print("WiFi module not detected!");
    while (true);
  }

  Serial.print("Connecting to Wifi...");

  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }

  Serial.println("");
  Serial.println("Connected!");

  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Web Server
  server.begin();
  Serial.println("Web server started.");

}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String request = client.readStringUntil('\r');
    client.flush();

    Serial.println(request);

   if (request.indexOf("GET /knock ") >= 0) {

      myServo.write(180);
      delay(250);
      myServo.write(100);
      delay(500);

      // Respond to the browser
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/plain");
      client.println("Connection: close");
      client.println();
      client.println("Knock");
  }

  else {

      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/html");
      client.println("Connection: close");
      client.println();

      client.println("<!DOCTYPE html>");
      client.println("<html>");

      client.println("<head>");
      client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");

      client.println("<style>");

      client.println("body { font-family: Arial; text-align: center; margin-top: 100px; background: #f2f2f2; }");

      client.println("button { padding: 30px 70px; font-size: 35px; font-weight: bold; background: #e63946; color: white; border: none; border-radius: 20px; cursor: pointer; }");

      client.println("button:active { background: #a4161a; }");

      client.println("</style>");
      client.println("</head>");

      client.println("<body>");

      client.println("<h1>Door Knocker</h1>");

      client.println("<button onclick=\"fetch('/knock')\">KNOCK</button>");

      client.println("<p>What is it this time? Lunch? Dinner? Getting a Walmart order? Whatever it is, knock on the door!</p>");

      client.println("</body>");
      client.println("</html>");
    }

    // Close connection
    delay(1);
    client.stop();
  }
}

  // put your main code here, to run repeatedly
