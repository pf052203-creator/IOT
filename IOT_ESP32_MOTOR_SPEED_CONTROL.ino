#include <WiFi.h>
#include <WebServer.h>

// Replace with your network credentials
const char *ssid = "mohan";
const char *password = "malla123";

// Define motor pins
const int motorPin1 = 27;   // IN1 (Motor A)
const int motorPin2 = 26;   // IN2 (Motor A)
const int enablePin = 25;   // ENA (Motor A)

// Create an instance of the web server
WebServer server(80);

void setup() {
  // Initialize serial monitor for debugging
  Serial.begin(115200);
  delay(1000);  // Allow time for Serial monitor to open

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password); // Connect to WiFi

  // Wait for Wi-Fi connection with a timeout of 20 seconds
  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - startAttemptTime >= 20000) { // 20 seconds timeout
      Serial.println("\nFailed to connect to WiFi.");
      return; // Stop trying to connect
    }
  }

  // If connected successfully
  Serial.println("\nConnected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());  // Print the IP address

  // Initialize motor pins
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(enablePin, OUTPUT);

  // Start the web server
  server.on("/", HTTP_GET, handleRoot);
  server.on("/forward", HTTP_GET, handleForward);
  server.on("/reverse", HTTP_GET, handleReverse);
  server.on("/stop", HTTP_GET, handleStop);
  server.on("/speed", HTTP_GET, handleSpeed);

  server.begin();
}

void loop() {
  server.handleClient();  // Handle web requests
}

// Handle the root page - HTML interface
void handleRoot() {
  String html = "<html><body style='background-color: #f5f5f5; text-align: center;'>";
  html += "<h2 style='font-family: Arial, sans-serif; color: #333;'>DC Motor Control</h2>";
  html += "<button onclick=\"location.href='/forward'\" style='background-color: #4CAF50; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Forward</button><br><br>";
  html += "<button onclick=\"location.href='/reverse'\" style='background-color: #FF9800; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Reverse</button><br><br>";
  html += "<button onclick=\"location.href='/stop'\" style='background-color: #F44336; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Stop</button><br><br>";
  html += "<h3 style='font-family: Arial, sans-serif; color: #333;'>Speed Control</h3>";
  html += "<input type='range' min='0' max='255' value='128' id='speed' onchange='updateSpeed(this.value)' style='width: 80%; margin-top: 20px;'><br>";
  html += "<p style='font-family: Arial, sans-serif; color: #333; font-size: 20px;'>Speed: <span id='speedValue'>128</span></p>";
  html += "<script>";
  html += "function updateSpeed(val) {";
  html += "  document.getElementById('speedValue').innerText = val;";
  html += "  fetch('/speed?s=' + val)";  // Send the new speed to the server via AJAX
  html += "    .then(response => response.text())";
  html += "    .then(data => console.log(data))";
  html += "    .catch(error => console.error('Error:', error));";
  html += "}";
  html += "</script>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

// Handle forward direction
void handleForward() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  Serial.println("Motor Moving Forward");

  // Send the user back to the main page with the updated status
  String html = "<html><body style='background-color: #f5f5f5; text-align: center;'>";
  html += "<h2 style='font-family: Arial, sans-serif; color: #333;'>DC Motor Control</h2>";
  html += "<p style='font-family: Arial, sans-serif; color: #4CAF50; font-size: 20px;'>Motor Moving Forward</p>";
  html += "<button onclick=\"location.href='/forward'\" style='background-color: #4CAF50; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Forward</button><br><br>";
  html += "<button onclick=\"location.href='/reverse'\" style='background-color: #FF9800; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Reverse</button><br><br>";
  html += "<button onclick=\"location.href='/stop'\" style='background-color: #F44336; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Stop</button><br><br>";
  html += "<h3 style='font-family: Arial, sans-serif; color: #333;'>Speed Control</h3>";
  html += "<input type='range' min='0' max='255' value='128' id='speed' onchange='updateSpeed(this.value)' style='width: 80%; margin-top: 20px;'><br>";
  html += "<p style='font-family: Arial, sans-serif; color: #333; font-size: 20px;'>Speed: <span id='speedValue'>128</span></p>";
  html += "<script>";
  html += "function updateSpeed(val) {";
  html += "  document.getElementById('speedValue').innerText = val;";
  html += "  fetch('/speed?s=' + val)";  // Send the new speed to the server via AJAX
  html += "    .then(response => response.text())";
  html += "    .then(data => console.log(data))";
  html += "    .catch(error => console.error('Error:', error));";
  html += "}";
  html += "</script>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

// Handle reverse direction
void handleReverse() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
  Serial.println("Motor Moving Reverse");

  // Send the user back to the main page with the updated status
  String html = "<html><body style='background-color: #f5f5f5; text-align: center;'>";
  html += "<h2 style='font-family: Arial, sans-serif; color: #333;'>DC Motor Control</h2>";
  html += "<p style='font-family: Arial, sans-serif; color: #FF9800; font-size: 20px;'>Motor Moving Reverse</p>";
  html += "<button onclick=\"location.href='/forward'\" style='background-color: #4CAF50; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Forward</button><br><br>";
  html += "<button onclick=\"location.href='/reverse'\" style='background-color: #FF9800; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Reverse</button><br><br>";
  html += "<button onclick=\"location.href='/stop'\" style='background-color: #F44336; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Stop</button><br><br>";
  html += "<h3 style='font-family: Arial, sans-serif; color: #333;'>Speed Control</h3>";
  html += "<input type='range' min='0' max='255' value='128' id='speed' onchange='updateSpeed(this.value)' style='width: 80%; margin-top: 20px;'><br>";
  html += "<p style='font-family: Arial, sans-serif; color: #333; font-size: 20px;'>Speed: <span id='speedValue'>128</span></p>";
  html += "<script>";
  html += "function updateSpeed(val) {";
  html += "  document.getElementById('speedValue').innerText = val;";
  html += "  fetch('/speed?s=' + val)";  // Send the new speed to the server via AJAX
  html += "    .then(response => response.text())";
  html += "    .then(data => console.log(data))";
  html += "    .catch(error => console.error('Error:', error));";
  html += "}";
  html += "</script>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

// Handle stop
void handleStop() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  analogWrite(enablePin, 0);  // Turn off PWM to stop motor
  Serial.println("Motor Stopped");

  // Send the user back to the main page with the updated status
  String html = "<html><body style='background-color: #f5f5f5; text-align: center;'>";
  html += "<h2 style='font-family: Arial, sans-serif; color: #333;'>DC Motor Control</h2>";
  html += "<p style='font-family: Arial, sans-serif; color: #F44336; font-size: 20px;'>Motor Stopped</p>";
  html += "<button onclick=\"location.href='/forward'\" style='background-color: #4CAF50; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Forward</button><br><br>";
  html += "<button onclick=\"location.href='/reverse'\" style='background-color: #FF9800; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Reverse</button><br><br>";
  html += "<button onclick=\"location.href='/stop'\" style='background-color: #F44336; color: white; padding: 10px 20px; font-size: 18px; border: none; cursor: pointer;'>Stop</button><br><br>";
  html += "<h3 style='font-family: Arial, sans-serif; color: #333;'>Speed Control</h3>";
  html += "<input type='range' min='0' max='255' value='128' id='speed' onchange='updateSpeed(this.value)' style='width: 80%; margin-top: 20px;'><br>";
  html += "<p style='font-family: Arial, sans-serif; color: #333; font-size: 20px;'>Speed: <span id='speedValue'>128</span></p>";
  html += "<script>";
  html += "function updateSpeed(val) {";
  html += "  document.getElementById('speedValue').innerText = val;";
  html += "  fetch('/speed?s=' + val)";  // Send the new speed to the server via AJAX
  html += "    .then(response => response.text())";
  html += "    .then(data => console.log(data))";
  html += "    .catch(error => console.error('Error:', error));";
  html += "}";
  html += "</script>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

// Handle speed control
void handleSpeed() {
  String speed = server.arg("s");
  int speedValue = speed.toInt();
  
  if (speedValue >= 0 && speedValue <= 255) {
    analogWrite(enablePin, speedValue);  // Set motor speed using PWM
    Serial.print("Motor Speed Set to: ");
    Serial.println(speedValue);
  }
  server.send(200, "text/plain", "Speed Set");
}
