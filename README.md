# Falling Fruit forager

This forager is an extension of the Falling Fruit finder and a physical interface for [Falling Fruit](https://fallingfruit.org), a collaborative map platform displaying locations of edible plants and free food in publicly accessible spaces. The ESP32 fetches location and distance data from the [Falling Fruit API](https://petstore.swagger.io/?url=https://fallingfruit.org/api/0.3/openapi.yml#/) and displays information about the nearest entries to the user, relative to the user's location. A SG90 servo motor then turns the servo horn to point to the corresponding cardinal direction that the plant is in. Newly, waving your hand in front of an ultrasonic distance sensor toggles the display between Entry mode and View mode.


https://github.com/user-attachments/assets/7e87f1bc-a9ad-42a1-adc8-5ad506b0ed88


### Controls:
- Left / lower button (GPIO0): shows next entry (ordered in increasing physical distance from the user)
- Right / upper button (GPIO35): shows previous entry
- Potentiometer: scrolls entry down / up
- Distance sensor: waving a hand within 10 cm toggles the display between Entry mode and View mode

#### Entry mode
Displays one location entry at a time, which may include multiple types of fruit. For each fruit, displays name, scientific name, and notes (if available). If the entries cannot all fit on the screen at once, the potentiometer can be used to scroll down.

#### View mode
Displays pixel art drawing (!) of the first fruit entry for that location. Only a select number of fruits have associated pixel art, so this may not display for every entry. The png files for these images can be previewed in `images/pngs`!

<img width="240" height="80" alt="blackberry" src="https://github.com/user-attachments/assets/9d63069f-4203-41ae-adcf-01e169bb47d7" />
<img width="240" height="80" alt="rosemary" src="https://github.com/user-attachments/assets/56431aa6-d20d-47af-ae84-3a6cf23c79c1" />
<img width="240" height="80" alt="blueberry" src="https://github.com/user-attachments/assets/f8fe6ee8-a045-47fb-ba20-b9fe24446f02" />
<img width="240" height="80" alt="pawpaw" src="https://github.com/user-attachments/assets/b0ef3dee-9012-4890-9f46-fed2ddf77d86" />
<img width="240" height="80" alt="wineberry" src="https://github.com/user-attachments/assets/6c3313c7-fc90-4e2f-b8c6-713a8fbf8ca2" />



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
I made this enclosure with cardboard, an Hmart paper bag, paint, and a dream. I didn't go into it with a specific design in mind -- since I had changed many things last minute, my enclosure plans had changed as well, and I was mainly concerned about the functionality. I simply wanted everything to fit together first, so I began by tracing the breadboard, measuring the cardboard, and cutting it to see its fit. I used an interior cardboard base to lift up the breadboard to match the height of the servo motor and distance sensor, and then I used painted strips of the paper bag for the front. 

The servo horn was previously 3d printed and modeled in Onshape.

<img width="403.2" height="302.4" alt="IMG_7801" src="https://github.com/user-attachments/assets/6a12cd12-41ce-40ab-977e-0d694ff74784" />
<img width="403.2" height="302.4" alt="IMG_7803" src="https://github.com/user-attachments/assets/d318de59-0f60-4861-91b9-d39006b97203" />
<img width="403.2" height="302.4" alt="IMG_7802" src="https://github.com/user-attachments/assets/c6f04da0-c921-452f-8aa4-cd49be64a582" />
<img width="403.2" height="302.4" alt="IMG_7810" src="https://github.com/user-attachments/assets/637d6bd1-4881-4289-9586-3b5494df797b" />

I wanted to paint the whole thing in silver, to match the [predecessor](https://github.com/sleepyheadmp3/falling-fruit-finder) of this project. As I decorated, I thought it would look nice to have bright accents in the form of mechanical components like latches, so I added the orange. I think it's super fun and really liked how it turned out!

<img width="403.2" height="302.4" alt="IMG_7818" src="https://github.com/user-attachments/assets/dd552935-f22d-41ff-913c-31ea753d5314" />
<img width="403.2" height="302.4" alt="IMG_7824" src="https://github.com/user-attachments/assets/60d64e89-1af3-4768-b2d1-56efbb6c6d74" />


Wiring
---
- Potentiometer:
  - Left prong to ground
  - Right prong to 3v
  - Middle prong to Pin `36`
- Ultrasonic distance sensor:
  - `Gnd` to ground
  - `Vcc` to 5v rail
  - `Echo` to Pin `38`
  - `Trig` to Pin `33`
- Servo motor:
  - `GND` (brown) to ground
  - `5V` (red) to 3v rail
  - `Signal (PWM)` (orange) to Pin `2`

<img width="504" height="342" alt="forager_fzz" src="https://github.com/user-attachments/assets/c46ae785-5f04-4701-ace8-0ce1d4890ac6" />
<img width="428.4" height="571.2" alt="IMG_3291" src="https://github.com/user-attachments/assets/634ad7a0-4619-4c73-8788-3f57bdf3a618" />


Setup
---
1) ``git clone`` this repo and open ``falling-fruit-forager.ino`` in Arduino
2) Install library dependencies listed above
3) Obtain an API key from the Google Maps Geolocation API by following the steps [here](https://developers.google.com/maps/documentation/geolocation/intro)
4) Edit line 19 in ``falling-fruit-forager.ino`` to include your own Google Maps API key
5) Edit lines 17 and 18 in ``falling-fruit-forager.ino`` to include your own WiFi credentials in the two strings

<img width="288" height="89" alt="Screenshot 2026-12-21 at 9 27 16 AM" src="https://github.com/user-attachments/assets/d7e840f6-6cfb-47b8-a283-44a8832887c6" />


   
6) Compile and upload ``falling-fruit-forager.ino`` to the ESP32!


<img width="672" height="504" alt="IMG_7831" src="https://github.com/user-attachments/assets/4b3831a0-6d89-4b50-9a0c-564ea3a7f74a" />








