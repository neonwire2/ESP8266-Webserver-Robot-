//Z.I and Neonwire
//LOLIN D1 Mini Clone L289N Wifi-controlled Car
#include <ESP8266WiFi.h> //Include WIFI Library


int state = 4;
char on = LOW;
char off = HIGH;


const char* networkName = "**********"; //Pswrd and SSID
const char* networkPswrd = "**********";


WiFiServer server(80);


/*
Wire D5 to IN1, wire D6 to IN2, wire D1 to IN3 and wire D2 to IN4.
If using L298N, wire D7 to ENA and D3 to ENB.
You may use a USB-C for power but make sure the Arduino's ground pin is connected to the motor driver's ground.
Comment out the required lines if you are using a MX1508.
*/


void setup() {
  Serial.begin(9600);
  pinMode(D5, OUTPUT);  //IN 1 (Motor 1)
  pinMode(D6, OUTPUT);  //IN 2 (Motor 1)
  pinMode(D7, OUTPUT);  //ENA for L298N, comment this out if using MX1508
  pinMode(D1, OUTPUT);  //IN 3 (Motor 2)
  pinMode(D2, OUTPUT);  //IN 4 (Motor 2)
  pinMode(D3, OUTPUT);  //ENB for L298N, comment this out if using MX1508
  //All pins low
  digitalWrite(D5, LOW);
  digitalWrite(D6, LOW);
  digitalWrite(D7, LOW); //comment this out if using MX1508
  digitalWrite(D1, LOW);
  digitalWrite(D2, LOW);
  digitalWrite(D3, LOW);//comment this out if using MX1508


  //Access wifi by scanning and accessing SSID with password
  Serial.print("Accessing Wifi");
  WiFi.begin(networkName, networkPswrd);
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
    Serial.println("Wifi Connected");
    server.begin();
    Serial.println("Server Started");


    Serial.println("IP: "); //Print IP
    Serial.print(WiFi.localIP());
  }


}


void loop() {
  WiFiClient client = server.available(); //While the server has nothing, do nothing
  if (!client){
    return;
  }
  Serial.println("Idle...");
  while(!client.available()){
    delay(1);
  }
 
  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();


  //Controls for pins
  //You may swap, edit or modify pins based on the direction the motors are spinning or the motor driver.
  if(request.indexOf("/LEFT") != -1)
  { //Go Left
    digitalWrite(D5, HIGH); //One motor spins one way, the other spins in reverse
    digitalWrite(D6, LOW);
    digitalWrite(D1, LOW);
    digitalWrite(D2, HIGH);
    analogWrite(D7, 200);//comment this out if using MX1508
    analogWrite(D3, 200);//comment this out if using MX1508
    Serial.println("Going left");
    state = 1;
  }
  if(request.indexOf("/RIGHT") != -1)
  { //Go Right
    digitalWrite(D5, LOW); //Inverse of left
    digitalWrite(D6, HIGH);
    digitalWrite(D1, HIGH);
    digitalWrite(D2, LOW);
    analogWrite(D7, 200);//comment this out if using MX1508
    analogWrite(D3, 200);//comment this out if using MX1508
    Serial.println("Going right");
    state = 2;
  }
  if(request.indexOf("/FORWARDS") != -1)
  { //Go Forwards
    digitalWrite(D5, LOW); //Both motors spin the same way
    digitalWrite(D6, HIGH);
    digitalWrite(D1, LOW);
    digitalWrite(D2, HIGH);
    analogWrite(D7, 200);//comment this out if using MX1508
    analogWrite(D3, 200);//comment this out if using MX1508
    Serial.println("Going forward");
    state = 3;
  }
  if(request.indexOf("/STOP") != -1)
  { //Stop
    digitalWrite(D5, LOW); //All motors set to low
    digitalWrite(D6, LOW);
    digitalWrite(D1, LOW);
    digitalWrite(D2, LOW);
    analogWrite(D7, 0);//comment this out if using MX1508
    analogWrite(D3, 0);//comment this out if using MX1508
    Serial.println("Stopping");
    state = 4;
  }
  if(request.indexOf("/BACKWARDS") != -1)
  { //Go Backwards
    digitalWrite(D5, HIGH); //Inverse of forwards
    digitalWrite(D6, LOW);
    digitalWrite(D1, HIGH);
    digitalWrite(D2, LOW);
    analogWrite(D7, 200);//comment this out if using MX1508
    analogWrite(D3, 200);//comment this out if using MX1508
    Serial.println("Going backwards");
    state = 5;
  }


  //HTML and CSS
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");
  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println("<head>");
  client.println("<title>Controller</title>");
  client.println("<style> .center {display: flex; justify-content: center; align-items: center; height: 300px; font-size: 40px;} .button1 {font-size: 30px}</style>");
  client.println("</head>");
  client.print("<body>");
  client.print("<h1>ROBOT CONTROLLER</h1>");
  switch (state){
    case 1:
      client.println("<h3>GOING LEFT</h3>");
      break;
    case 2:
      client.println("<h3>GOING RIGHT</h3>");
      break;
    case 3:
      client.println("<h3>GOING FORWARD</h3>");
      break;
    case 4:
      client.println("<h3>STOPPED</h3>");
      break;
    case 5:
      client.println("<h3>GOING BACKWARDS</h3>");
      break;
    default:
      break;
  }
  client.println("<div class=\"center\"><a href=\"/FORWARDS\"\"><button style=\"height:300px;width:300px\" class=\"all button1\">GO FORWARD</button></a></div>");
  client.println("\n <div class=\"center\"><p><a href=\"/LEFT\"\"><button style=\"height:300px;width:300px\" class=\"all button1\">GO LEFT</button></a>");
  client.print("<a href=\"/STOP\"\"><button style=\"height:300px;width:300px\" class=\"all button1\">STOP</button></a>");
  client.print("<a href=\"/RIGHT\"\"><button style=\"height:300px;width:300px\" class=\"all button1\">GO RIGHT</button></a></p></div>");
  client.println("<div class=\"center\"><a href=\"/BACKWARDS\"\"><button style=\"height:300px;width:300px\" class=\"all button1\">GO BACKWARD</button></a></div>");
  client.print("</body>");
  client.print("</html>");
}

