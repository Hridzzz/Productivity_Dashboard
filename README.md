<!-- Improved compatibility of back to top link: See: https://github.com/othneildrew/Best-README-Template/pull/73 -->
<a id="readme-top"></a>

<!-- ABOUT THE PROJECT -->
## About The Project

<table align="center">
  <tr>
    <td align="center"><img src="images/GIF2.gif" alt="ESP32 OLED Demo" width="380" /></td>
    <td align="center"><img src="images/Gif-1.gif" alt="Python GUI Demo" width="380" /></td>
  </tr>
  <tr>
    <td align="center"><b>ESP32 OLED & Rotary Encoder</b></td>
    <td align="center"><b>CustomTkinter Desktop GUI</b></td>
  </tr>
</table>

**Productivity Dashboard** keeps your daily desk workflow...

**Productivity Dashboard** keeps your daily desk workflow off your phone and off cluttered browser tabs. It combines a **Python desktop companion app** (`customtkinter`) with an **ESP32 DevKit V1 hardware controller** connected to a 128×64 SH1106 OLED display and a KY-040 rotary encoder.
<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-project">About The Project</a>
      <ul>
        <li><a href="#key-features">Key Features</a></li>
        <li><a href="#built-with">Built With</a></li>
        <li><a href="#hardware--wiring">Hardware & Wiring</a></li>
      </ul>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
      </ul>
    </li>
    <li><a href="#usage">Usage</a></li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#contributing">Contributing</a></li>
    <li><a href="#license">License</a></li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>

<!-- ABOUT THE PROJECT -->
## About The Project

[![Productivity Dashboard Demo][product-screenshot]](https://github.com/Hridzzz/Productivity_Dashboard)

**Productivity Dashboard** keeps your daily desk workflow off your phone and off cluttered browser tabs. It combines a **Python desktop companion app** (`customtkinter`) with an **ESP32 DevKit V1 hardware controller** connected to a 128×64 SH1106 OLED display and a KY-040 rotary encoder.

### Key Features
- **Live Spotify Sync:** Polls active playback via `spotipy` and pushes JSON updates over local Wi-Fi only when tracks or states change.
- **Tactile Hardware Control:** Browse and edit **Spotify**, **Tasks**, and a **Pomodoro Timer** (5–60 min with start, pause, reset, and exit) using a KY-040 rotary encoder.
- **Desktop Companion GUI:** Built with `customtkinter` featuring scrollable task checkboxes, task deletion, and local `tasks.json` persistence.
- **Low-Latency Local Networking:** Direct raw TCP sockets (port `5000`) with `todo.local` mDNS discovery for fast bidirectional syncing without HTTP polling overhead.

<p align="right">(<a href="#readme-top">back to

### Built With

- [![Python][Python-badge]][Python-url]
- [![C++][CPP-badge]][CPP-url]
- [![ESP32][ESP32-badge]][ESP32-url]
- [![PlatformIO][PlatformIO-badge]][PlatformIO-url]
- [![Spotipy][Spotipy-badge]][Spotipy-url]

**Key Libraries:** [CustomTkinter](https://github.com/TomSchimansky/CustomTkinter) · [Spotipy](https://github.com/spotipy-dev/spotipy) · [python-dotenv](https://github.com/theskumar/python-dotenv) · [ArduinoJson](https://arduinojson.org/) · [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110X)

**Key Libraries:** `customtkinter` · `spotipy` · `python-dotenv` · `ArduinoJson` · `Adafruit SH110X`


  ### Hardware & Wiring

<p align="center">
  <img src="images/esp32.jpg" alt="ESP32 DevKit V1" width="220" />
  <img src="images/oled.jpg" alt="SH1106 128x64 OLED" width="220" />
  <img src="images/rotary.jpg" alt="KY-040 Rotary Encoder" width="220" />
</p>

| Component | Pin | ESP32 DevKit V1 |
| :--- | :--- | :--- |
| SH1106 OLED (128×64 I²C) | VCC / GND | 3.3V / GND |
| SH1106 OLED (128×64 I²C) | SDA / SCL | GPIO 21 / GPIO 22 |
| KY-040 Rotary Encoder | + / GND | 3.3V / GND |
| KY-040 Rotary Encoder | CLK / DT / SW | GPIO 32 / GPIO 33 / GPIO 25 |


## Getting Started

Follow these steps to set up both the Python desktop app and the ESP32 firmware locally.

### Prerequisites

- **Python 3.10+** and `pip`
- **VS Code** with the **PlatformIO IDE** extension
- A free [Spotify Developer](https://developer.spotify.com/dashboard) app (for Client ID and Client Secret)

### Installation

1. **Clone the repository**
   ```sh
   git clone [https://github.com/Hridzzz/Productivity_Dashboard.git](https://github.com/Hridzzz/Productivity_Dashboard.git)
   cd Productivity_Dashboard
2. **Install Python Dependencies**
  ```sh
  pip install customtkinter spotipy
  ```
3. **Run the Desktop UI App**
```sh
python main.py
```
4. **Configure API Credentials:**
      Create an app from the developer dashboard of Spotify and then collect your "Client Secret" and "Client ID". Afterwards, Copy .env.example to .env and fill in your credentials-->
```sh
SPOTIPY_CLIENT_ID="your_client_id_here"
SPOTIPY_CLIENT_SECRET="your_client_secret_here"
SPOTIPY_REDIRECT_URI="http://localhost:8888/callback" or "http://127.0.0.1:8888/callback" 
  ```
5. **Fill in WiFi Credentials:** Enter your WiFi Credentials in main.cpp
6. **Flash ESP32:** Flash your ESP32 with PlatformIO (you can use the Arduino IDE but the code must be altered)
7. **Run main.py**
```sh
python main.py
```


[Spotipy-badge]: https://img.shields.io/badge/Spotipy-1ED760?style=for-the-badge&logo=spotify&logoColor=white
[Spotipy-url]: https://github.com/spotipy-dev/spotipy
[Python-badge]: https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white
[Python-url]: https://www.python.org/
[CPP-badge]: https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white
[CPP-url]: https://isocpp.org/
[ESP32-badge]: https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white
[ESP32-url]: https://www.espressif.com/
[PlatformIO-badge]: https://img.shields.io/badge/PlatformIO-F5822A?style=for-the-badge&logo=platformio&logoColor=white
[PlatformIO-url]: https://platformio.org/
