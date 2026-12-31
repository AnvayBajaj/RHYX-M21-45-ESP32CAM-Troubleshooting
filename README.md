# RHYX M21-45 ESP32-CAM Camera Not Working: Compatibility and RGB565 Troubleshooting
Troubleshooting and experimental fixes for RHYX M21-45 camera modules used with AI-Thinker ESP32-CAM boards, including RGB565 configuration, Arduino compilation errors, and Wi-Fi camera streaming.
Please Note:

This code is an experimental workaround for the RHYX M21-45 camera.

It is mainly designed to open the camera webpage. Special effects, LED intensity controls, and other features might not work properly.

If the camera image looks blurry, simply reload the webpage and check whether the image improves.

Not all RHYX M21-45 modules are guaranteed to work with this code.


# RHYX M21-45 ESP32-CAM Troubleshooting

This repository documents troubleshooting attempts and experimental fixes for the RHYX M21-45 camera module used with the AI-Thinker ESP32-CAM.

## The Problem

When using the RHYX M21-45 camera module with the ESP32-CAM CameraWebServer example, users may encounter:

- Camera initialization failures
- Camera configuration problems
- Compilation and linker errors
- Wi-Fi hotspot connection issues
- Camera webpage not loading
- Missing camera controls or face-recognition features

This repository collects troubleshooting information and possible solutions.

## Hardware

- Board: AI-Thinker ESP32-CAM
- Camera module marking: RHYX M21-45
- Development environment: Arduino IDE
- Camera sensor chip: Not yet verified

**Important:** RHYX M21-45 is a module marking. The actual camera sensor must be identified before compatibility can be confirmed.
##Guidelines 
How to Use This Code

Open Arduino IDE on your computer.

Install the ESP32 by Espressif Systems board package from Boards Manager.

Download the code from this GitHub repository by clicking Code → Download ZIP.

Extract the ZIP file and open CameraWebServer.ino in Arduino IDE. Keep all supporting files in the same sketch folder.

Go to Tools → Board and select AI Thinker ESP32-CAM.

Connect your ESP32-CAM to your computer using a USB programmer or ESP32-CAM-MB adapter.

If using a USB-to-serial programmer, connect GPIO0 to GND to enter flashing mode.

Select the correct COM Port under Tools.

Click Upload.

Once uploading finishes, disconnect GPIO0 from GND (if connected) and press RESET.

Open Serial Monitor and set the baud rate to 115200.

On your phone, open Wi-Fi settings and connect to:

Wi-Fi Name: ESP32-CAM
Password: 12345678

Open your phone's browser and enter:

http://192.168.4.1

If the camera and web server initialize successfully, the ESP32-CAM camera interface will appear.

Note: This code uses an experimental RGB565 configuration for the RHYX M21-45 camera. Compatibility is not guaranteed for every module.
## Experimental Camera Configuration

One configuration worth testing is:

```cpp
config.pixel_format = PIXFORMAT_RGB565;
config.frame_size = FRAMESIZE_QVGA;
config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
config.fb_count = 1;
```

This uses RGB565 capture at 320 × 240 resolution.

**Warning:** This configuration is experimental. It has not been confirmed to resolve every RHYX M21-45 camera problem.

## Fixing a Compilation Error

### Error

```text
undefined reference to `setupLedFlash(int)'
collect2.exe: error: ld returned 1 exit status
```

### Possible Fix

If you do not need the flash LED, remove the call:

```cpp
#if defined(LED_GPIO_NUM)
  setupLedFlash(LED_GPIO_NUM);
#endif
```

Also remove the unused declaration:

```cpp
void setupLedFlash(int pin);
```

This resolves the missing function reference when no implementation is linked.

## Running ESP32-CAM as a Wi-Fi Hotspot

Instead of connecting to a router, the ESP32-CAM can create its own Wi-Fi network.

Example:

```cpp
WiFi.mode(WIFI_AP);

WiFi.softAP(
    "ESP32-CAM",
    "12345678"
);

Serial.println(WiFi.softAPIP());
```

The default access point address is normally:

http://192.168.4.1

A working camera HTTP server must also be started for the webpage to load.

## Camera Web Server

The standard ESP32 CameraWebServer example contains supporting files such as:

- CameraWebServer.ino
- camera_pins.h
- app_httpd.cpp
- camera_index.h

The web server may need RGB565-to-JPEG conversion for browser streaming.

## Face Detection and Recognition

Some ESP32 CameraWebServer versions disable face recognition on the original ESP32 because of performance limitations.

The availability of face detection and face enrollment depends on the ESP32 board, firmware, camera sensor, and available memory.

## Troubleshooting Checklist

1. Check that the ESP32-CAM receives stable power.
2. Verify that the camera ribbon cable is properly connected.
3. Select the correct board in Arduino IDE.
4. Check the camera pin definitions.
5. Open Serial Monitor at 115200 baud.
6. Record any camera initialization error codes.
7. Verify that PSRAM is detected.
8. Test camera capture before troubleshooting HTTP streaming.
9. Verify the camera sensor identity.

## Current Status

This repository documents an ongoing investigation.

The RGB565 configuration is a proposed workaround, not a verified universal fix.

Contributions, test results, sensor identification information, and pull requests are welcome.

## Contributing

If you have the same camera module, please open an issue and include:

- ESP32 board model
- Camera module markings
- Arduino ESP32 core version
- Camera sensor identification, if available
- Complete Serial Monitor output
- Whether PSRAM is detected
- Camera initialization error code
- Configuration tested
- Whether image capture or streaming works

Please remove Wi-Fi passwords and other private information before posting logs.
