//Code by Vignesh from Vignesh Softwares

#include <string>
#include <vector>
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

#define WIFI_SSID "SSID_NAME"
#define WIFI_PASSWORD "SSID_PASSWORD"
#define API_KEY "API_KEY"
#define DATABASE_URL "DB_URL"

boolean signUpOk = false;
std::vector<String> timings;
String CURRENT_TIME = "";
bool isPM = false;
int latency = 0;

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800);
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  //WiFi Connection
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  if (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  //Current Time Updating Configuration
  timeClient.begin();

  //Firebase Login
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  fbdo.setBSSLBufferSize(2048, 2048);

  if (Firebase.signUp(&config, &auth, "", "")) {
    signUpOk = true;
  }

  config.token_status_callback = tokenStatusCallback;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  loadTimings();
}

void loop() {
  // put your main code here, to run repeatedly:

  //Spontaneous CURRENT TIME updation
  getCurrentTime();

  //Spontaneous Continues Checking
  for (String TIME : timings) {
    if (TIME == CURRENT_TIME) {
      alarm();
      break;
    }
  }

  delay(latency * 1000);
}

void loadTimings() {
 if (Firebase.ready()) {
    String parentKey = "/timings";

    if (Firebase.RTDB.getJSON(&fbdo, parentKey)) {
        FirebaseJson &json = fbdo.jsonObject();

        String jsonStr;
        json.toString(jsonStr, true);

        size_t len = json.iteratorBegin();
        String key;
        String value;
        int type = 0;
        
        FirebaseJsonData jsonData;

        for (size_t i = 0; i < len; i++) {
          json.iteratorGet(i, type, key, value);
          
          json.get(jsonData, key); 
          
          if (jsonData.success) {
            timings.push_back(jsonData.stringValue.c_str());
          }
        }
        json.iteratorEnd();
      
    }
  }
}

void getCurrentTime() {
  timeClient.update();
  CURRENT_TIME = "";

  int currentHour = timeClient.getHours();
  if (currentHour > 12) {
    isPM = true;
    currentHour -= 12;
  }
  CURRENT_TIME.concat(currentHour);
  CURRENT_TIME.concat(":");

  int currentMinute = timeClient.getMinutes();
  CURRENT_TIME.concat(currentMinute);

  latency = 60 - timeClient.getSeconds();
  CURRENT_TIME.concat(isPM ? "PM" : "AM");
}

void alarm() {
  Serial.println(CURRENT_TIME);
}
