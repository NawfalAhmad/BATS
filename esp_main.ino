#include <WiFi.h>
#include <HTTPClient.h>
#include <TinyGPS++.h>

TinyGPSPlus gps;
HardwareSerial GPSSerial(1);
HardwareSerial SIMSerial(2);
String device_id = "bus_001";
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASS";
String serverUrl = "http://YOUR_SERVER_IP:8000/api/telemetry/";
String attendanceUrl = "http://YOUR_SERVER_IP:8000/api/attendance/";
int gpsRx = 16;
int gpsTx = 17;
int simRx = 26;
int simTx = 27;
bool simInited = false;
void setup(){
  GPSSerial.begin(9600, SERIAL_8N1, gpsRx, gpsTx);
  SIMSerial.begin(9600, SERIAL_8N1, simRx, simTx);
  Serial.begin(115200);
  WiFi.begin(ssid,password);
  int tries=0;
  while(WiFi.status()!=WL_CONNECTED && tries<20){ delay(500); tries++; }
}
void loop(){
  while(GPSSerial.available()){
    char c = GPSSerial.read();
    gps.encode(c);
  }
  if(gps.location.isValid()){
    double lat = gps.location.lat();
    double lon = gps.location.lng();
    String payload = "{\"device_id\":\""+device_id+"\",\"lat\":"+String(lat,6)+",\"lon\":"+String(lon,6)+"}";
    if(WiFi.status()==WL_CONNECTED){
      HTTPClient http;
      http.begin(serverUrl);
      http.addHeader("Content-Type","application/json");
      int code = http.POST(payload);
      http.end();
    } else {
      sendViaSIM(payload,serverUrl);
    }
  }
  handleBarcode();
  delay(3000);
}
void sendViaSIM(String p,String url){
  if(!simInited){ initSIM(); }
  SIMSerial.print("AT+HTTPTERM\r");
  delay(200);
  SIMSerial.print("AT+HTTPINIT\r");
  delay(200);
  SIMSerial.print("AT+HTTPPARA=\"CID\",1\r");
  delay(200);
  SIMSerial.print("AT+HTTPPARA=\"URL\",\""+url+"\"\r");
  delay(200);
  SIMSerial.print("AT+HTTPPARA=\"CONTENT\",\"application/json\"\r");
  delay(200);
  SIMSerial.print("AT+HTTPDATA="+String(p.length())+",10000\r");
  delay(200);
  SIMSerial.print(p);
  delay(200);
  SIMSerial.print("AT+HTTPACTION=1\r");
  delay(4000);
  SIMSerial.print("AT+HTTPTERM\r");
  delay(200);
}
void initSIM(){
  SIMSerial.print("AT\r");
  delay(200);
  SIMSerial.print("AT+CPIN?\r");
  delay(500);
  SIMSerial.print("AT+SAPBR=3,1,\"CONTYPE\",\"GPRS\"\r");
  delay(300);
  SIMSerial.print("AT+SAPBR=3,1,\"APN\",\"YOUR_APN\"\r");
  delay(300);
  SIMSerial.print("AT+SAPBR=1,1\r");
  delay(2000);
  simInited = true;
}
void handleBarcode(){
  if(Serial.available()){
    String s = Serial.readStringUntil('\n');
    s.trim();
    if(s.length()>2){
      String payload = "{\"device_id\":\""+device_id+"\",\"barcode\":\""+s+"\"}";
      if(WiFi.status()==WL_CONNECTED){
        HTTPClient http;
        http.begin(attendanceUrl);
        http.addHeader("Content-Type","application/json");
        int code = http.POST(payload);
        http.end();
      } else {
        sendViaSIM(payload,attendanceUrl);
      }
    }
  }
}
