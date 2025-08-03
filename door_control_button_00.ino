#include <UIPEthernet.h>
#include <ArduinoHttpClient.h>
#include "utility/logging.h"

EthernetClient client;

int port = 80;
int buttonState = 0;
const int buttonPin = 2;  
const int ledPin =  4;
const int net_state =  5; 
unsigned long next;
char serverAddress[] = "192.168.1.249";  // server address


void setup() {
  
  pinMode(ledPin, OUTPUT);
  pinMode(net_state, OUTPUT);
  pinMode(buttonPin, INPUT);
  Serial.begin(115200);
  uint8_t mac[6] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05};
  //uint8_t ip[4] = {192, 169, 1, 248};
  //uint8_t dns[4] = {192, 168, 1, 254};
  //uint8_t gateway[4] = {192, 168, 1, 254};
 
  IPAddress ip ( 192, 169, 1, 248);
  IPAddress gateway ( 192, 168,  1, 254);
  IPAddress dns  (192, 168, 1, 254);
  //IPAddress serverip (192, 168, 254, 50);
  
  Ethernet.init(3); Serial.println("cs pin");
 // Ethernet.begin(mac, ip, dns, gateway);
  Ethernet.begin(mac);
  //Serial.println("Initiliazed");
  Serial.print(("localIP: "));
  Serial.println(Ethernet.localIP());
  Serial.print(("subnetMask: "));
  Serial.println(Ethernet.subnetMask());
  Serial.print(("gatewayIP: "));
  Serial.println(Ethernet.gatewayIP());
  Serial.print(("dnsServerIP: "));
  Serial.println(Ethernet.dnsServerIP());
  next = 0;
}
HttpClient client1 = HttpClient(client, serverAddress, port);


void loop() {

  buttonState = digitalRead(buttonPin);
  if (buttonState == HIGH) {
    digitalWrite(ledPin, HIGH);
    Serial.println("making GET request");
    client1.get("/n");
    int statusCode = client1.responseStatusCode();
    String response = client1.responseBody();
    Serial.print("Status code: ");
    Serial.println(statusCode);
    Serial.print("Response: ");
    Serial.println(response);
    delay(1000);
    digitalWrite(ledPin, LOW);
    
    }
}
