<!-- Improved compatibility of back to top link: See: https://github.com/othneildrew/Best-README-Template/pull/73 -->
<a id="readme-top"></a>

<br />
<div align="center">
  <h3 align="center">Productivity Dashboard</h3>

  <p align="center">
    A hardware-synced desk workflow coordinator pairing an ESP32 OLED controller (KY-040 rotary encoder) with a Python CustomTkinter desktop GUI and live Spotify playback status.
    <br />
    <a href="https://github.com/Hridzzz/Productivity_Dashboard"><strong>Explore the docs »</strong></a>
    <br />
    <br />
    <a href="https://github.com/Hridzzz/Productivity_Dashboard#usage">View Demo</a>
    &middot;
    <a href="https://github.com/Hridzzz/Productivity_Dashboard/issues/new?labels=bug">Report Bug</a>
    &middot;
    <a href="https://github.com/Hridzzz/Productivity_Dashboard/issues/new?labels=enhancement">Request Feature</a>
  </p>
</div>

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
