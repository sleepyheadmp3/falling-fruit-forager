#include "TFT_eSPI.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include <TinyGPS++.h>
#include <ESP32Servo.h>
#include <Arduino.h>
#include <WifiLocation.h>
#include "SR04.h"
#include <map>
#include "images/rosemary.h"
#include "images/pawpaw.h"
#include "images/wineberry.h"
#include "images/blackberry.h"
#include "images/blueberry.h"

const char* ssid = "";
const char* password = "";
const char* googleApiKey = "";

#define BUTTON_LEFT 0
#define BUTTON_RIGHT 35
#define PIN_SG90 2
#define POT_PIN 36
#define TRIG_PIN 33
#define ECHO_PIN 38

#define PWM_FREQ_HZ   50 // PWM signal frequency required for sg90 servos
#define PULSE_MIN_US  500 
#define PULSE_MAX_US  2400
#define PERIOD_US     (1000000UL / PWM_FREQ_HZ)

volatile bool leftButtonPressed = false;
volatile bool rightButtonPressed = false;
bool isView;
double lat;
double lng;
int curr = 0;
String currType = "";
long lastDist;
JSONVar responseJSON;

// stored scroll states
JSONVar cachedTypes;
String cachedFooter;
int contentHeight = 0;
int lastScrollY = 0;

TFT_eSPI tft = TFT_eSPI();
HTTPClient http;
Servo servo;
WifiLocation location (googleApiKey);
SR04 sr04 = SR04(ECHO_PIN,TRIG_PIN);

// fruit entry name, header file name
std::map<String, const uint16_t*> imgPresets = {
                              {"Rosemary", rosemary},
                              {"Japanese wineberry", wineberry},
                              {"paw-paw", pawpaw},
                              {"Blueberry", blueberry},
                              {"Blackberry", blackberry},
                              {"Dewberry", blackberry},
                              {"Black raspberry", blackberry}};


void setup() {
  Serial.begin(115200);

  ESP32PWM::allocateTimer(0);
  servo.setPeriodHertz(PWM_FREQ_HZ);
  servo.attach(PIN_SG90, PULSE_MIN_US, PULSE_MAX_US);

  tft.init();
  tft.setRotation(1);  // landscape mode
  tft.fillScreen(TFT_BLACK);

  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_LEFT), pressedLeftButton, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_RIGHT), pressedRightButton, FALLING);

  // connect to wifi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print("Attempting to connect to WPA SSID: ");
    Serial.println(ssid);
    Serial.print("Status = ");
    Serial.println(WiFi.status());
  }

  Serial.println("Connected to WiFi network!");
  setClock ();

  // get gps location
  int locStatus = -1;
  
  while (locStatus != 0) {
    location_t loc = location.getGeoFromWiFi();
    lat = loc.lat;
    lng = loc.lon;
    Serial.print("Location: ");
    Serial.print(String(lat, 7));
    Serial.print(",");
    Serial.println(String(lng, 7));
    Serial.print("Accuracy: ");
    Serial.println(String (loc.accuracy));
    Serial.print("Result: ");
    Serial.print(location.wlStatusStr(location.getStatus()));
    locStatus = location.getStatus();
  }

  // get location list from API
  String locUrl = "https://fallingfruit.org/api/0.3/locations";
  String bounds = "?bounds=" + String(lat - 0.5, 6) + "%2C" + String(lng - 0.5, 6) + "|" +
                  String(lat + 0.5, 6) + "%2C" + String(lng + 0.5, 6) + 
                  "&center=" + String(lat, 6) + "," + String(lng, 6);
  String locParams = "&muni=true&invasive=false&limit=100&offset=0&photo=false&count=false";

  http.begin(locUrl + bounds + locParams);
  http.addHeader("Accept", "application/json");
  http.addHeader("x-api-key", "AKDJGHSD");

  if (http.GET() == 200) {
    String response = http.getString();
    responseJSON = JSON.parse(response);

    if (JSON.typeof(responseJSON) == "undefined") {
      Serial.println("Parsing input failed!");
      return;
    }

    if (responseJSON.length() == 0) {
      tft.setTextSize(2);
      tft.print("No fruit nearby!");
      return;
    }

    http.end();
    fetchEntry(curr);
  }
  else {
    http.end();
    Serial.println("GET failed!");
  }

  isView = false;
}


// Set time via NTP, as required for x.509 validation
// from WifiLocation/googleLocation
void setClock () {
    configTime (0, 0, "pool.ntp.org", "time.nist.gov");

    Serial.print ("Waiting for NTP time sync: ");
    time_t now = time (nullptr);
    while (now < 8 * 3600 * 2) {
        delay (500);
        Serial.print (".");
        now = time (nullptr);
    }
    struct tm timeinfo;
    gmtime_r (&now, &timeinfo);
    Serial.print ("\n");
    Serial.print ("Current time: ");
    Serial.print (asctime (&timeinfo));
}


void fetchEntry(int index) {
  // parse singular chosen entry
  JSONVar entry = responseJSON[index];

  String id = String(entry["id"]);
  double entryLng = (double)(entry["lng"]);
  double entryLat = (double)(entry["lat"]);
  JSONVar type_ids = entry["type_ids"];
  
  double distance  = TinyGPSPlus::distanceBetween(lat, lng, entryLat, entryLng);
  double degrees = TinyGPSPlus::courseTo(lat, lng, entryLat, entryLng);
  int direction = (int)((degrees + 45.0) / 90.0) % 4;

  int angles[4] = {90, 0, 180, 135};
  String cardinals[4] = {"north", "east", "south", "west"};

  // get plant type info
  JSONVar types = JSON.parse("[]");
  String typeUrl = "https://fallingfruit.org/api/0.3/types/";
  
  for (int t = 0; t < type_ids.length(); t++) {
    http.begin(typeUrl + String((int)type_ids[t]));
    http.addHeader("Accept", "application/json");
    http.addHeader("x-api-key", "AKDJGHSD");

    if (http.GET() != 200) {
      http.end();
      continue;
    }

    String type_response = http.getString();
    JSONVar typeJSON = JSON.parse(type_response);
    types[t] = typeJSON;
    http.end();
  }

  // display each plant type
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextWrap(true, false);
  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  tft.println("you're near a ...");
  tft.println();
  
  for (int i = 0; i < types.length(); i++) {
    String name = String(types[i]["common_names"]["en"][0]);
    String scientific_name = String(types[i]["scientific_names"][0]);
    String notes = String(types[i]["notes"]);

    if (i == 0) {
      currType = name;
    }

    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.println(name + "!");
    tft.setTextSize(1);
    tft.setTextColor(TFT_GREEN);
    tft.println("(" + scientific_name + ")");
    tft.println(notes);
    tft.println();
  }

  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  String printed = "";
  if (distance > 1000) {
    distance = distance / 1000;
    printed = String(distance) + "km " + cardinals[direction] + " ^_^";
  }
  else {
    printed = String(distance) + "m " + cardinals[direction] + " ^_^";
  }
  tft.println(printed);

  // move servo motor according to direction
  servo.write(angles[direction]);

  // cache current screen
  cachedTypes = types;
  cachedFooter = printed;
  contentHeight = tft.getCursorY();
  lastScrollY = 0;
}


// in view mode, displays pixel art of the first fruit @ that location
void displaySprite(String type) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_ORANGE);

  if (imgPresets.find(type) != imgPresets.end()) {
    tft.setCursor(0, 0);
    tft.println("wow!");
    tft.print("a ");
    tft.setTextColor(TFT_WHITE);
    tft.println(type + "!");
    tft.pushImage(0, 50, 240, 80, imgPresets[type]);
  }
  else {
    tft.setCursor(0, tft.height() / 2 - 15);
    tft.println("no image available");
    tft.print(":(");
  }
}


// scrolls by shifting curr entry by offset
void drawEntryScrolled(int offset) {
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, -offset);
  tft.setTextWrap(true, false);
  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  tft.println("you're near a ...");
  tft.println();

  for (int i = 0; i < cachedTypes.length(); i++) {
    String name = String(cachedTypes[i]["common_names"]["en"][0]);
    String scientific_name = String(cachedTypes[i]["scientific_names"][0]);
    String notes = String(cachedTypes[i]["notes"]);

    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.println(name + "!");
    tft.setTextSize(1);
    tft.setTextColor(TFT_GREEN);
    tft.println("(" + scientific_name + ")");
    tft.println(notes);
    tft.println();
  }

  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  tft.println(cachedFooter);
}


// maps pot value to scroll offset
// 0 -> 4095: scrolled further down
void scroll(int potVal) {
  static float smoothed = -1;
  static int lastStep = 0;

  if (smoothed < 0) {
    smoothed = potVal;
    lastStep = potVal / 100;
  }
  // filter ADC noise
  smoothed = smoothed * 0.8f + potVal * 0.2f;

  // preset to 100 pot values per step
  int step = (int)smoothed / 100;
  if (step == lastStep) {
    return;
  }

  int d = step - lastStep;
  lastStep = step;

  int maxScroll = contentHeight - tft.height();
  if (maxScroll <= 0) {
    return;
  }

  // preset to 8 pixel shift per step
  int newScroll = constrain(lastScrollY + d * 8, 0, maxScroll);
  if (newScroll != lastScrollY) {
    drawEntryScrolled(newScroll);
    lastScrollY = newScroll;
  }
}


void pressedLeftButton() {
  leftButtonPressed = !isView;
}


void pressedRightButton() {
  rightButtonPressed = !isView;
}


void loop() {     
  long sensorDist = sr04.Distance();
  long diff = lastDist - sensorDist;

  // toggle mode only when obj enters close range
  // diff > 0 (+10 buffer) only when sensorDist < lastDist
  if (sensorDist <= 10 && diff > 10) {
    isView = !isView;
    if (isView) {
      displaySprite(currType);
    }
    else {
      fetchEntry(curr);
    }
  }

  if (!isView) {
    // entry state
    if (leftButtonPressed) {
      curr = (curr - 1 + responseJSON.length()) % responseJSON.length();
      fetchEntry(curr);
      delay(250);
      leftButtonPressed = false;
    }

    if (rightButtonPressed) {
      curr = (curr + 1 + responseJSON.length()) % responseJSON.length();
      fetchEntry(curr);
      delay(250);
      rightButtonPressed = false;
    }

    int potVal = analogRead(POT_PIN);
    scroll(potVal);
  }

  lastDist = sensorDist;
  delay(100);
}
