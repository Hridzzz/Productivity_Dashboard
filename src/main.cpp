#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <ESPmDNS.h>

// OLED Display (SH1106 128x64 I2C: SDA=21, SCL=22)
Adafruit_SH1106G display(128, 64, &Wire, -1);

// Rotary encoder pinout
const int ENC_CLK = 32;
const int ENC_DT  = 33;
const int ENC_SW  = 25;

// WiFi Details*****IMPORTANT****
const char* ssid = "Enter_SSID";
const char* password = "Enter_Password";
const uint16_t serverPort = 5000;
WiFiServer server(serverPort);

// Stored data
String currentSong = "Waiting...";
String currentArtist = "";
bool isPlaying = false;

const int MAX_TODOS = 10;
String todoKeys[MAX_TODOS];
String todoVals[MAX_TODOS];
bool todoDone[MAX_TODOS];
int todoCount = 0;

// UI
// Pages: 0 = Spotify, 1 = Tasks, 2 = Pomodoro
int currentPage = 0;
bool inEditMode = false;     
int taskCursor = 0;          

// Encoder & Button timing
int lastClkState = HIGH;
bool btnWasPressed = false;
unsigned long btnPressStart = 0;
bool longPressHandled = false;

// Pomodoro timer default state
int pomoSetMinutes = 25;
unsigned long pomoRemainingSec = 25 * 60;
bool pomoRunning = false;
unsigned long lastTickMs = 0;

void drawScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);

  if (currentPage == 0) {
    // Page for spotify songs
    display.println("SPOTIFY");
    display.drawLine(0, 10, 127, 10, SH110X_WHITE);

    display.setCursor(0, 16);
    display.println(currentSong);

    if (currentArtist.length() > 0) {
      display.setCursor(0, 32);
      display.println(currentArtist);
    }

    display.setCursor(0, 50);
    display.println(isPlaying ? "> PLAYING" : "|| PAUSED");

  } else if (currentPage == 1) {
    //Page for tasks
    display.print("TASKS ");
    display.println(inEditMode ? "[EDIT]" : "[SET: Click]");
    display.drawLine(0, 10, 127, 10, SH110X_WHITE);
    display.setCursor(0, 14);

    if (todoCount == 0) {
      display.println("No tasks yet");
      if (inEditMode) display.println("> [EXIT]");
    } else {
      // Scroll window so cursor is always visible (4 items max)
      int maxVisible = 4;
      int startIdx = 0;
      if (taskCursor >= maxVisible) {
        startIdx = taskCursor - maxVisible + 1;
      }

      for (int i = startIdx; i < todoCount && i < startIdx + maxVisible; i++) {
        if (inEditMode && i == taskCursor) {
          display.print(">");
        } else {
          display.print(" ");
        }
        display.print(todoDone[i] ? "[x] " : "[ ] ");
        display.println(todoVals[i]);
      }

      // Show exit option when in Edit Mode
      if (inEditMode) {
        display.print(taskCursor == todoCount ? ">" : " ");
        display.println("[EXIT EDIT]");
      }
    }

  } else {
    // Pomodoro Timer Page
    display.print("POMODORO ");
    display.println(inEditMode ? "[SET]" : "[Click]");
    display.drawLine(0, 10, 127, 10, SH110X_WHITE);

    unsigned long mins = pomoRemainingSec / 60;
    unsigned long secs = pomoRemainingSec % 60;
    char buf[10];
    snprintf(buf, sizeof(buf), "%02lu:%02lu", mins, secs);

    display.setTextSize(2);
    display.setCursor(32, 22);
    display.println(buf);

    display.setTextSize(1);
    display.setCursor(0, 48);
    if (!inEditMode) {
      display.println("Click: Enter Timer");
    } else if (pomoRunning) {
      display.println("Click:Pause Hld:Exit");
    } else if (pomoRemainingSec == (unsigned long)pomoSetMinutes * 60) {
      display.println("Trn:Min Clk:Go Hld:Ex");
    } else {
      display.println("Trn:Min Clk:Go Hld:Rs");
    }
  }

  display.display();
}

void handleEncoderRotation() {
  int clkState = digitalRead(ENC_CLK);
  if (clkState != lastClkState && clkState == LOW) {
    int dir = (digitalRead(ENC_DT) != clkState) ? 1 : -1;

    if (!inEditMode) {
      // Browse Mode: cycle pages 0 -> 1 -> 2
      currentPage = (currentPage + dir + 3) % 3;
    } else {
      // Edit Mode: page-specific controls
      if (currentPage == 1) {
        int maxCursor = todoCount; // last slot is [EXIT EDIT]
        taskCursor = (taskCursor + dir + (maxCursor + 1)) % (maxCursor + 1);
      } else if (currentPage == 2 && !pomoRunning) {
        // Adjust Pomodoro duration only while paused (5 to 60 min)
        pomoSetMinutes = constrain(pomoSetMinutes + dir, 5, 60);
        pomoRemainingSec = (unsigned long)pomoSetMinutes * 60;
      }
    }
    drawScreen();
  }
  lastClkState = clkState;
}

void handleEncoderButton() {
  bool isPressed = (digitalRead(ENC_SW) == LOW);

  // Button just pressed down
  if (isPressed && !btnWasPressed) {
    btnWasPressed = true;
    btnPressStart = millis();
    longPressHandled = false;
  }

  // Long press detection 
  if (isPressed && btnWasPressed && !longPressHandled && (millis() - btnPressStart > 800)) {
    longPressHandled = true;
    if (inEditMode) {
      if (currentPage == 2 && !pomoRunning) {
        // If already at full duration, exit back to Browse Mode.
        // Otherwise reset the timer first.
        unsigned long fullSec = (unsigned long)pomoSetMinutes * 60;
        if (pomoRemainingSec == fullSec) {
          inEditMode = false;
        } else {
          pomoRemainingSec = fullSec;
        }
      } else {
        // Running Pomodoro (or any other page): pause & exit Edit Mode
        if (currentPage == 2) pomoRunning = false;
        inEditMode = false;
      }
      drawScreen();
    }
  }

  // Button released (short click)
  if (!isPressed && btnWasPressed) {
    btnWasPressed = false;
    unsigned long heldMs = millis() - btnPressStart;

    if (!longPressHandled && heldMs > 30) { // simple debounce
      if (!inEditMode) {
        // Enter Edit Mode on Tasks or Pomodoro
        if (currentPage == 1 || currentPage == 2) {
          inEditMode = true;
          taskCursor = 0;
        }
      } else {
        // Inside Edit Mode
        if (currentPage == 1) {
          if (taskCursor == todoCount) {
            inEditMode = false; // selected 
          } else {
            todoDone[taskCursor] = !todoDone[taskCursor]; // toggle crossoff
          }
        } else if (currentPage == 2) {
          // Toggle Start or Pause
          if (pomoRemainingSec == 0) {
            pomoRemainingSec = (unsigned long)pomoSetMinutes * 60;
          }
          pomoRunning = !pomoRunning;
          lastTickMs = millis();
        }
      }
      drawScreen();
    }
  }
}

void handlePomodoro() {
  if (pomoRunning && (millis() - lastTickMs >= 1000)) {
    lastTickMs += 1000;
    if (pomoRemainingSec > 0) {
      pomoRemainingSec--;
      if (currentPage == 2) {
        drawScreen();
      }
    } else {
      pomoRunning = false;
      if (currentPage == 2) {
        drawScreen();
      }
    }
  }
}

void handleIncomingJson() {
  WiFiClient client = server.available();
  if (!client) return;

  String line = client.readStringUntil('\n');
  client.stop();

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, line);
  if (err) {
    Serial.print("JSON Error: ");
    Serial.println(err.c_str());
    return;
  }

  currentSong = String(doc["song"] | "None");
  currentArtist = String(doc["artist"] | "");
  isPlaying = doc["playing"] | false;

  todoCount = 0;
  JsonObject todos = doc["todos"];
  for (JsonPair kv : todos) {
    if (todoCount >= MAX_TODOS) break;
    String newKey = String(kv.key().c_str());
    String newVal;

    // Handle text
    if (kv.value().is<JsonObject>()) {
      newVal = String(kv.value()["text"] | "");
    } else {
      newVal = String(kv.value().as<const char*>());
    }

    // Preserve checked state if task text hasn't changed
    if (todoVals[todoCount] != newVal) {
      todoDone[todoCount] = false;
    }
    todoKeys[todoCount] = newKey;
    todoVals[todoCount] = newVal;
    todoCount++;
  }

  if (taskCursor > todoCount) {
    taskCursor = todoCount;
  }

  drawScreen();
}

void setup() {
  Serial.begin(115200);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  lastClkState = digitalRead(ENC_CLK);

  display.begin(0x3C, true);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println(WiFi.localIP());
  MDNS.begin("todo");
  server.begin();

  drawScreen();
}

void loop() {
  handleIncomingJson();
  handleEncoderRotation();
  handleEncoderButton();
  handlePomodoro();
}