> [!NOTE]  
> This project is both on [codeberg](https://codeberg.org/aikhae/ESP32-Timelapse) and [github](https://github.com/LarvenStein/ESP32-Timelapse). [Codeberg](https://codeberg.org/aikhae/ESP32-Timelapse) is considerd the main repo, it mirrors to github every 8 hours.
> [Visit the codeberg repo](https://codeberg.org/aikhae/ESP32-Timelapse)

# ESP32-Timelapse

Create crappy timelapses with your ESP32-cam

> [!WARNING]
> This project is not well tested. If something about this sucks or something is broken, open an issue :)

## What you'll need

- ESP32-Cam
- MicroSD card
- Computer with `PlatformIO` set up.

## How to set up

1. Flash the firmware on the esp
2. Build and flash the filesystem image
3. Connect to the open wifi network named `ESP32-Timelapse-Setup`
4. Navigate to the ip of the esp (from my experience `192.168.4.1`)
   - You can see the ip in network properties -> gateway / dns server
     ![A screenshot of gnome network properties of the network 'ESP32-Timelapse-Setup'. The DNS ip (192.168.4.1) is highlighted](https://media.eike.in/data/esp32-timelapse/nwprops-screenshot.png)
5. Configure your wifi settings under the `Wifi` tab.
6. Set up your timelapse under the `Capture Settings` tab.
7. When you are done recording, you can view the captures and compile a timelapse unter the `Timelapse` tab.

### Here is a video walkthrough if my wording is too poor

[[Video link](https://media.eike.in/esp32-timelapse/tutorial-esp32cam.webm)]

## Libraries / things used

- [esp32-camera](https://registry.platformio.org/libraries/espressif/esp32-camera)
- [ESPAsyncWebServer](https://registry.platformio.org/libraries/mathieucarbou/ESPAsyncWebServer)
- [NTPClient](https://registry.platformio.org/libraries/arduino-libraries/NTPClient)
- [ArduinoJson](https://registry.platformio.org/libraries/bblanchon/ArduinoJson)
- [Alpine.js](https://alpinejs.dev/)
