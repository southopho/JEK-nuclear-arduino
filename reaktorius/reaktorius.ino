#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>

#define REACTPOR_ROD_1_PIN 22
#define REACTPOR_ROD_2_PIN 23

#define CONNECTION_TIMEOUT 10

// --- Setup ---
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

  inp reactor_rod_1 = inp(REACTPOR_ROD_1_PIN, "reactor_rod_1");
  inp reactor_rod_2 = inp(REACTPOR_ROD_2_PIN, "reactor_rod_2");

  void update_all() {
    this->reactor_rod_1.update();
    this->reactor_rod_2.update();
  }
};

void setup() {
  pinMode(REACTPOR_ROD_1_PIN, INPUT);
  pinMode(REACTPOR_ROD_2_PIN, INPUT);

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

// --- Main Loop ---
void loop() {
  i_vals.update_all();

  delay(300);
}
