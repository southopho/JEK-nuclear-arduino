#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>

#define BLUE_BUTTON_PIN 13
#define RED_SQUARE_BUTTON_PIN 22
#define RESEVOIR_SELECTOR_1_PIN 25
#define RESEVOIR_SELECTOR_2_PIN 26
#define BIG_RED_BUTTON_PIN 27
#define VALVE_PIN 35
// #define LEVER_PIN

#define CONNECTION_TIMEOUT 10

const char *address = "http://95.216.164.138:3001/posts/";
const char *ssid = "moto_g22_2897";
const char *password = "eligijus";

class inp {
public:
  int val = -1;
  const int pin;
  const String id;
  const bool is_analog;

  inp(const int &&_pin, const String &&_id, const bool &&_is_analog = false)
    : pin(_pin), id(_id), is_analog(_is_analog) {}

  void update() {
    update_val(get_pin_val());
  }

  int get_pin_val() {
    if (this->is_analog) {
      return analogRead(this->pin);
    }
    return digitalRead(this->pin);
  }

  void update_val(const int &_val) {
    if (_val != val) {
      sync_val(_val);
    }

    this->val = _val;
  }

  void sync_val(const int &_val) {
    HTTPClient patch;

    patch.begin(address + this->id);  //HTTP
    patch.addHeader("Content-Type", "application/json");
    String command = "{\"pressed\": " + String(_val) + "}";
    patch.PATCH(command);
  }
};

class input_values {
public:

  inp blue_button = inp(BLUE_BUTTON_PIN, "blue_button");
  inp red_square_button = inp(RED_SQUARE_BUTTON_PIN, "red_square_button");
  inp resevoir_selector_1 = inp(RESEVOIR_SELECTOR_1_PIN, "resevoir_selector_1");
  inp resevoir_selector_2 = inp(RESEVOIR_SELECTOR_2_PIN, "resevoir_selector_2");
  inp big_red_button = inp(BIG_RED_BUTTON_PIN, "big_red_button");
  inp valve = inp(VALVE_PIN, "valve", true);
  // inp lever = inp(LEVER_PIN);

  void update_all() {
    this->blue_button.update();
    this->red_square_button.update();
    this->resevoir_selector_1.update();
    this->resevoir_selector_2.update();
    this->big_red_button.update();
    this->valve.update();
  }
};

input_values i_vals;

void setup() {
  pinMode(BLUE_BUTTON_PIN, INPUT);          // blue_button
  pinMode(RED_SQUARE_BUTTON_PIN, INPUT);    // red_square_button
  pinMode(RESEVOIR_SELECTOR_1_PIN, INPUT);  // resevoir_selector_1
  pinMode(RESEVOIR_SELECTOR_2_PIN, INPUT);  // resevoir_selector_2
  pinMode(BIG_RED_BUTTON_PIN, INPUT);       // big_red_button
  pinMode(VALVE_PIN, INPUT);                // valve

  Serial.begin(9600);
  delay(1000);

  WiFi.mode(WIFI_STA);  //Optional
  WiFi.begin(ssid, password);
  Serial.println("\nConnecting");
  int timeout_counter = 0;

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(200);
    timeout_counter++;
    if (timeout_counter >= CONNECTION_TIMEOUT * 5) {
      ESP.restart();
    }
  }

  Serial.println("\nConnected to the WiFi network");
  Serial.print("Local ESP32 IP: ");
  Serial.println(WiFi.localIP());
}


void loop() {
  i_vals.update_all();

  delay(300);
}
