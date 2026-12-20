# Falling Fruit forager

This forager is an extension of the Falling Fruit finder and a physical interface for [Falling Fruit](https://fallingfruit.org), a collaborative map platform displaying locations of edible plants and free food in publicly accessible spaces. The ESP32 fetches location and distance data from the [Falling Fruit API](https://petstore.swagger.io/?url=https://fallingfruit.org/api/0.3/openapi.yml#/) and displays information about the nearest entries to the user, relative to the user's location. A SG90 servo motor then turns the servo horn to point to the corresponding cardinal direction that the plant is in. Newly, waving your hand in front of an ultrasonic distance sensor toggles the display between Entry mode and View mode.

https://github.com/user-attachments/assets/8c99414c-5af2-40a1-bf6e-dfb3cdf71729


### Controls:
- Left / lower button (GPIO0): shows next entry (ordered in increasing physical distance from the user)
- Right / upper button (GPIO35): shows previous entry
- Potentiometer: scrolls entry down / up
- Distance sensor: waving a hand within 10 cm toggles the display between Entry mode and View mode

#### Entry mode
Displays one location entry at a time, which may include multiple types of fruit. For each fruit, displays name, scientific name, and notes (if available). If the entries cannot all fit on the screen at once, the potentiometer can be used to scroll down.

#### View mode
Displays pixel art drawing (!) of the first fruit entry for that location. Only a select number of fruits have associated pixel art, so this may not display for every entry. The png files for these images can be previewed in `images/pngs`!


Requirements
---
**Software:**
- TTGO T-Display driver [(CHXXX)](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html)
- Arduino 2.3.10 (may support lower)
  - [ESP 32 library](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
  - TFT_eSPI library by Bodmer
  - ESP32Servo library by Kevin Harrington
  - TinyGPSPlus library by Mikal Hart
  - WifiLocation library by Germán Martín
- Onshape (or other CAD software)

**Hardware:**
- LILYGO ESP32 TTGO T-Display, with headers soldered
- Servo motor (SG90 microservo)
- ELEGOO HC-SR04 Ultrasonic Distance Sensor
- Potentiometer
- Breadboard
- Jumper cables and wires


Enclosure
---
The servo horn was custom modeled, based off of the servo horn from Lab 4. I altered the design in Onshape to make the arrow longer and more stylized, similar to the directional arrows beneath weather vanes (primarily for aesthetic appeal). The 3D model for the enclosure was pre-provided. For the decoration, I used acrylic paint and drew inspiration from the many gingko tree entries near my own location.

<img width="407" height="305" alt="servo_horn_stl" src="https://github.com/user-attachments/assets/e184f3b9-8e3c-4940-8d61-c72dc4e34e17" />
<img width="358" height="345" alt="stand_stl" src="https://github.com/user-attachments/assets/52b0c317-39dd-4646-95c5-5c4e0e0b85fa" />
<img width="806" height="604" alt="stand_front" src="https://github.com/user-attachments/assets/ac1c6efd-5a71-4f07-923a-6237e26f4b67" />


Wiring
---
- Servo motor:
  - `GND` (brown) to `G`
  - `5V` (red) to `5V`
  - `Signal (PWM)` (orange) to Pin `27`

<img width="806" height="604" alt="wiring" src="https://github.com/user-attachments/assets/70592653-1547-4e7d-9f83-38228ca448d6" />


Setup
---
1) ``git clone`` this repo and open ``falling-fruit-forager.ino`` in Arduino
2) Install any library dependencies listed above
3) Obtain an API key from the Google Maps Geolocation API by following the steps [here](https://developers.google.com/maps/documentation/geolocation/intro)
4) Edit line 13 in ``falling-fruit-forager.ino`` to include your own Google Maps API key
5) Edit lines 11 and 12 in ``falling-fruit-forager.ino`` to include your own WiFi credentials in the two strings


<img width="284" height="180" alt="credentials" src="https://github.com/user-attachments/assets/6290ea1b-22cf-4cdc-b377-3821f7ac7a19" />


   
6) Compile and upload ``falling-fruit-forager.ino`` to the ESP32!



https://github.com/user-attachments/assets/8220155e-ac84-4090-8702-5bb3e361e285



