#include <Arduino.h>
#include <secrets.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal.h>

#define SEND 36

boolean buttonPressed = false;

#define RS 33
#define EN 25
#define D4 26
#define D5 27
#define D6 14
#define D7 12

LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);

void send(){
  buttonPressed = true;
}

void resetInterrupts(){
  buttonPressed = false;
}

void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
 
  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("B-B-B-B-BOI");
  delay(1500);
  attachInterrupt(SEND, send, RISING);

  int dots = 0;
  while (WiFi.status() != WL_CONNECTED) {
    dots++;
    String message = "Connecting";
    for(int i = 0; i < dots % 4; i++){
      message+=".";
    }
    delay(200);
    
    lcd.print(message);
  }

  lcd.print("Connected!");
  delay(200);
}

void loop() {
  if(WiFi.status()== WL_CONNECTED && buttonPressed){
      lcd.print("Checking if player is online");
      HTTPClient http;

      String serverPath = "https://lichess.org/api/users/status?ids=holtzwizard";
      
      // Your Domain name with URL path or IP address with path
      http.begin(serverPath.c_str());
      
      // If you need Node-RED/server authentication, insert user and password below
      //http.setAuthorization("REPLACE_WITH_SERVER_USERNAME", "REPLACE_WITH_SERVER_PASSWORD");
      
      // Send HTTP GET request
      int httpResponseCode = http.GET();
      
      if (httpResponseCode>0) {
        lcd.print("HTTP Response code: ");
        lcd.setCursor(0,1);
        lcd.print(httpResponseCode);
        lcd.setCursor(0,0);
        String payload = http.getString();
        // lcd.println(payload);
      }
      else {
        lcd.print("Error code: ");
        lcd.setCursor(0,1);
        lcd.print(httpResponseCode);
        lcd.setCursor(0,0);
      }
      // Free resources
      http.end();
    }
    else if (WiFi.status() != WL_CONNECTED){
      lcd.print("WiFi Disconnected");
    }

    resetInterrupts();
}
