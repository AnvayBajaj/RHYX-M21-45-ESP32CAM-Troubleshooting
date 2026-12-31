#include "esp_camera.h"
#include <WiFi.h>

// =====================================
// CAMERA MODEL
// =====================================

#define CAMERA_MODEL_AI_THINKER

#include "camera_pins.h"

// =====================================
// ESP32-CAM ACCESS POINT SETTINGS
// =====================================

const char* ap_ssid = "ESP32-CAM";
const char* ap_password = "12345678";

// =====================================
// FUNCTION DECLARATIONS
// =====================================

void startCameraServer();

// Flash LED disabled.
// No setupLedFlash() required.

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  Serial.println("Starting ESP32-CAM...");

  // =====================================
  // CAMERA CONFIGURATION
  // =====================================

  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  // Camera Data Pins
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

  // Camera Control Pins
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;

  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;

  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  // Camera Clock
  config.xclk_freq_hz = 20000000;

  // =====================================
  // RHYX M21-45 CAMERA SETTINGS
  // =====================================

  // RGB565 format instead of JPEG
  config.pixel_format = PIXFORMAT_RGB565;

  // QVGA resolution (320x240)
  config.frame_size = FRAMESIZE_QVGA;

  // =====================================
  // FRAME BUFFER SETTINGS
  // =====================================

  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

  // Automatically detect PSRAM
  if (psramFound()) {

    Serial.println("PSRAM Found!");

    config.fb_location = CAMERA_FB_IN_PSRAM;

  } else {

    Serial.println("PSRAM Not Found!");

    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  config.fb_count = 1;

  // Not used for RGB565 capture
  config.jpeg_quality = 12;

  // =====================================
  // INITIALIZE CAMERA
  // =====================================

  Serial.println("Initializing Camera...");

  esp_err_t err = esp_camera_init(&config);

  if (err != ESP_OK) {

    Serial.printf(
      "Camera initialization failed: 0x%x\n",
      err
    );

    return;
  }

  Serial.println("Camera initialized successfully!");

  // =====================================
  // SENSOR SETTINGS
  // =====================================

  sensor_t *s = esp_camera_sensor_get();

  if (s == nullptr) {

    Serial.println("Camera sensor not detected!");

    return;
  }

  // OV3660-specific settings
  if (s->id.PID == OV3660_PID) {

    s->set_vflip(s, 1);
    s->set_brightness(s, 1);
    s->set_saturation(s, -2);
  }

  // Set resolution
  s->set_framesize(s, FRAMESIZE_QVGA);

  // =====================================
  // START WIFI ACCESS POINT
  // =====================================

  Serial.println("Starting WiFi hotspot...");

  WiFi.mode(WIFI_AP);

  bool apStarted = WiFi.softAP(
    ap_ssid,
    ap_password
  );

  if (!apStarted) {

    Serial.println("Failed to start WiFi hotspot!");

    return;
  }

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32-CAM HOTSPOT STARTED");
  Serial.println("==============================");

  Serial.print("WiFi Name: ");
  Serial.println(ap_ssid);

  Serial.print("WiFi Password: ");
  Serial.println(ap_password);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // =====================================
  // START CAMERA WEB SERVER
  // =====================================

  Serial.println("Starting camera web server...");

  startCameraServer();

  Serial.println();
  Serial.println("Camera Web Server Started!");

  Serial.print("Open Browser: http://");
  Serial.println(WiFi.softAPIP());

  Serial.println("==============================");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {
  delay(10000);
}
