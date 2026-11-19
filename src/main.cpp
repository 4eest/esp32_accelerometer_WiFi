#include <Arduino.h>
// WiFi Library for access point mode
#include <WiFi.h>

const char *ssid = "team29-ESP32-Access-Point";
const char *password = "team29isawesome";
NetworkServer server(80);

struct sensorData {
  float ax;
  float ay;
  float az;
  float gx;
  float gy;
  float gz;
};

struct usrData {
  bool calibrated;
  bool calibrate;
  bool reset;
};

struct uC {
  bool calibrated;
  bool calibrate;
  bool reset;
}

void checkclient(NetworkClient client);
void setup();
void senddata(struct sensorData *data);
void receivedata(struct usrData *user);

void loop() {
  struct sensorData data;
  struct usrData user;
  struct uC uC;
  data.ax = 1.0;
  data.ay = 2.0;
  data.az = 3.0;
  data.gx = 4.0;
  data.gy = 5.0;
  data.gz = 6.0;
  uC.calibrated = true;
  uC.calibrate = false;
  uC.reset = false;

  NetworkClient client = server.accept(); // listen for incoming clients
  if(client) {
    senddata(&data);
    receivedata(&user);
  }

}

// put function definitions here:
void checkclient(NetworkClient client) {
  if (client) { // if you get a client,
      Serial.println("New Client."); // print a message out the serial port
      String currentLine = ""; // make a String to hold incoming data from the client
      while (client.connected()) { // loop while the client's connected
        if (client.available()) { // if there's bytes to read from the client,
          char c = client.read(); // read a byte, then
          Serial.write(c); // print it out the serial monitor
          currentLine += c; // add it to the end of the currentLine
          if (c == '\n') { // if the byte is a newline character

            // if the current line is blank, you got two newline characters in a row.
            // that's the end of the client HTTP request, so send a response:
            if (currentLine.length() == 2) {
              // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
              // and a content-type so the client knows what's coming, then a blank line:
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:text/html");
              client.println("Connection: close");
              client.println();

              // the content of the HTTP response follows the header:
              client.print("<!DOCTYPE html><html><body>");
              client.print("<h1>ESP32 Access Point</h1>");
              client.print("<p>Click <a href=\"/\">here</a> to refresh.</p>");
              client.print("</body></html>");

              // The HTTP response ends with another blank line:
              client.println();
              break;
            } else { // if you got a newline, then clear currentLine:
              currentLine = "";
            }
          } else if (c != '\r') { // if you got anything else but a carriage return character,
            currentLine += c; // add it to the end of the currentLine
          }
        }
      }
      // close the connection:
      client.stop();
      Serial.println("Client Disconnected.");
      Serial.println("");
  }
}

void setup() {
  Serial.begin(115200);
  // Connect to Wi-Fi network with SSID and password
  Serial.print("Setting AP (Access Point)…");
  // Remove the password parameter, if you want the AP (Access Point) to be open
  WiFi.softAP(ssid, password);
  Serial.println(" done.");
  Serial.print("Access Point IP address: ");
  Serial.println(WiFi.softAPIP());
  server.begin();
}