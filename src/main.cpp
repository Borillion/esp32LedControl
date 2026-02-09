#include <WiFi.h>
#include <WebServer.h>
#include "index.h"
#include "credentials.h"

WebServer server(80);

// Pin Definitions
#define PIN_CHAN_1 16 // LDD Channel 1
#define PIN_CHAN_2 17 // LDD Channel 2
#define PIN_CHAN_3 5 // LDD Channel 3
#define PIN_FAN_PWM 19 // FAN PWM Control

// Frequency Resolution
const int RES_8BIT = 8;
const int PWM_FREQ = 500; // 500 Hz PWM Frequency

// LED Channels
const int CH_LED_1 = 0;
const int CH_LED_2 = 1;
const int CH_LED_3 = 2;
const int CH_FAN   = 3;

// Default Brightness and Fan Speed
int pVal_CH1 = 0;
int pVal_CH2 = 0;
int pVal_CH3 = 0;
int pVal_FAN = 0;

// Server Handlers
void handleRoot() {
    server.send(200, "text/html", html_page);
}

void getSlider() {
    String response = String(pVal_CH1) + "," + 
                     String(pVal_CH2) + "," + 
                     String(pVal_CH3) + "," + 
                     String(pVal_FAN);
    server.send(200, "text/plain", response);
}

void handlePWM() {
    if (server.hasArg("PWM1_val")) {
        pVal_CH1 = server.arg("PWM1_val").toInt();
        ledcWrite(CH_LED_1, pVal_CH1);
    }
    if (server.hasArg("PWM2_val")) {
        pVal_CH2 = server.arg("PWM2_val").toInt();
        ledcWrite(CH_LED_2, pVal_CH2);
    }
    if (server.hasArg("PWM3_val")) {
        pVal_CH3 = server.arg("PWM3_val").toInt();
        ledcWrite(CH_LED_3, pVal_CH3);
    }
    if (server.hasArg("PWM4_val")) {
        pVal_FAN = server.arg("PWM4_val").toInt();
        ledcWrite(CH_FAN, pVal_FAN);
    }
    
    server.send(200, "text/plain", "OK");
}

// TODO: Add more handlers for MQTT sunrise/sunset, etc.

void setup() {
    // 1. System Initialization
    Serial.begin(115200);
    delay(1000); // Allow serial buffer to clear

    Serial.println("\n--- WiFi Initialization ---");
    
    // 2. Performance Settings
    WiFi.mode(WIFI_STA);      // Station Mode Only (No AP)
    WiFi.setSleep(false);     // Disable power saving to prevent handshake packet loss
    
    // 3. Clean Slate
    WiFi.disconnect(true);
    delay(100);
    WiFi.mode(WIFI_STA);
    
    Serial.printf("Connecting to SSID: %s\n", ssid);
    
    // 4. Start Connection
    unsigned long start_time = millis();
    WiFi.begin(ssid, password);

    // 5. Connection Loop with Time Tracking
    unsigned long last_print_time = 0;
    
    while (WiFi.status() != WL_CONNECTED) {
        unsigned long current_time = millis();
        unsigned long elapsed_seconds = (current_time - start_time) / 1000;

        // Check if 5 seconds have passed since the last print
        if (elapsed_seconds > 0 && elapsed_seconds % 5 == 0 && (current_time - last_print_time) > 1000) {
            Serial.printf("Status: %d | Time Elapsed: %lu seconds\n", WiFi.status(), elapsed_seconds);
            last_print_time = current_time; // Debounce to prevent multiple prints in the same second
        }
        
        // Safety Breakout (45 seconds)
        if (elapsed_seconds > 45) {
            Serial.println("\n--- Error: Connection Timeout (>45s) ---");
            return;
        }
    }

    // 6. Success Output
    Serial.println("\n--- Connected Successfully ---");
    Serial.print("Total Time: ");
    Serial.print((millis() - start_time) / 1000.0);
    Serial.println(" seconds");
    Serial.print("Assigned IP: ");
    Serial.println(WiFi.localIP());

    // 7. Configure the leds and fan timers
    ledcSetup(CH_LED_1, PWM_FREQ, RES_8BIT);
    ledcSetup(CH_LED_2, PWM_FREQ, RES_8BIT);
    ledcSetup(CH_LED_3, PWM_FREQ, RES_8BIT);
    ledcSetup(CH_FAN, PWM_FREQ, RES_8BIT);

    // 8. Attach the channels to the GPIO pins
    ledcAttachPin(PIN_CHAN_1, CH_LED_1);
    ledcAttachPin(PIN_CHAN_2, CH_LED_2);
    ledcAttachPin(PIN_CHAN_3, CH_LED_3);
    ledcAttachPin(PIN_FAN_PWM, CH_FAN);

    // 9. Init the pins to default values
    ledcWrite(CH_LED_1, pVal_CH1);
    ledcWrite(CH_LED_2, pVal_CH2);
    ledcWrite(CH_LED_3, pVal_CH3);
    ledcWrite(CH_FAN, pVal_FAN);

    // 10. Setup Web Server Routes
    server.on("/", handleRoot);
    server.on("/setPWM", handlePWM);
    server.on("/getSlider", getSlider);

    server.begin();
    Serial.println("\n--- Server Listening on Port 80 ---");
}


void loop() {
      server.handleClient();
}