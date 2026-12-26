#include <M5Unified.h>

const int SPEAKER_FREQ = 2000;
const int RELAY_PIN = 26;

// Active LOW
const bool RELAY_ON  = LOW;
const bool RELAY_OFF = HIGH;

const unsigned long WORK_TIME = 8UL * 60UL * 1000UL;  // 8 minutes
const unsigned long REST_TIME = 2.5 * 60 * 1000;     // 2 minutes 30 seconds

const int cycleList[] = {1, 2, 4, 6};
const int cycleCount = sizeof(cycleList) / sizeof(cycleList[0]);

int selectedIndex = 0;
int targetCycles = cycleList[0];
bool running = false;
bool workStage = true;
int currentCycle = 1;
unsigned long stageStart = 0;

void drawIdle();
void drawRunning();
void stopProcess();

void beep(int count) {
    for (int i = 0; i < count; i++) {
        M5.Speaker.tone(SPEAKER_FREQ, 900);
        delay(1500);
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, RELAY_OFF);

    M5.Display.setRotation(1);
    M5.Display.setTextSize(2);
    drawIdle();
}

void loop() {
    M5.update();

    if (!running && M5.BtnB.wasPressed()) {
        selectedIndex++;
        if (selectedIndex >= cycleCount)
            selectedIndex = 0;
        targetCycles = cycleList[selectedIndex];
        drawIdle();
    }

    if (M5.BtnA.wasPressed()) {
        if (!running) {
            running = true;
            workStage = true;
            currentCycle = 1;
            digitalWrite(RELAY_PIN, RELAY_ON);
            stageStart = millis();
        } else {
            stopProcess();
        }
    }

    if (!running)
        return;

    unsigned long now = millis();
    if (workStage) {
        if (now - stageStart >= WORK_TIME) {
            workStage = false;
            digitalWrite(RELAY_PIN, RELAY_OFF);
            beep(1);
            stageStart = now;
        }
    } else {
        if (now - stageStart >= REST_TIME) {
            if (currentCycle >= targetCycles) {
                beep(10);
                stopProcess();
                return;
            }
            currentCycle++;
            workStage = true;
            digitalWrite(RELAY_PIN, RELAY_ON);
            stageStart = now;
        }
    }

    static unsigned long lastDraw = 0;
    if (millis() - lastDraw > 500) {
        lastDraw = millis();
        drawRunning();
    }
}

void stopProcess() {
    running = false;
    digitalWrite(RELAY_PIN, RELAY_OFF);
    drawIdle();
}

void drawIdle() {
    M5.Display.fillScreen(BLACK);
    M5.Display.setCursor(10,10);
    M5.Display.println("CHANGE^   START -->");
    M5.Display.println();
    M5.Display.println("1 cycle-5l");
    M5.Display.println();
    M5.Display.print("Cycles: ");
    M5.Display.println(targetCycles);
    M5.Display.println();
    M5.Display.println("relay to G26");
}

void drawRunning() {
    M5.Display.fillScreen(BLACK);
    M5.Display.setCursor(10,10);
    if (workStage)
        M5.Display.println("RUN");
    else
        M5.Display.println("PAUSE");
    M5.Display.println();
    M5.Display.print("Cycle ");
    M5.Display.print(currentCycle);
    M5.Display.print("/");
    M5.Display.println(targetCycles);
    M5.Display.println();
    unsigned long elapsed = (millis() - stageStart) / 1000;
    int min = elapsed / 60;
    int sec = elapsed % 60;
    char buf[10];
    sprintf(buf, "%02d:%02d", min, sec);
    M5.Display.println(buf);
}
