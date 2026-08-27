#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int eyeWidth = 26;
int eyeHeight = 28;
int eyeSpacing = 6;

int totalWidth = 2 * eyeWidth + eyeSpacing;
int totalHeight = eyeHeight;

int minX = 0;
int maxX = SCREEN_WIDTH - totalWidth;
int minY = 0;
int maxY = SCREEN_HEIGHT - totalHeight;

int targetX = 0;
int targetY = 0;

int currentX = 0;
int currentY = 0;
int moveSpeed = 4;

int blinkState = 0;
int blinkDelay = 4000;
unsigned long lastBlinkTime = 0;
unsigned long moveTime = 0;

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();  // Clear any logo or residual content
  display.display();       // Refresh the blank screen
  delay(1000);
  targetX = currentX = (SCREEN_WIDTH - totalWidth) / 2;
  targetY = currentY = (SCREEN_HEIGHT - totalHeight) / 2;
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastBlinkTime > blinkDelay && blinkState == 0) {
    blinkState = 1;
    lastBlinkTime = currentTime;
  } else if (currentTime - lastBlinkTime > 180 && blinkState == 1) {
    blinkState = 0;
    lastBlinkTime = currentTime;
  }

  if (currentTime - moveTime > random(2000, 3500) && blinkState == 0) {
    targetX = random(minX, maxX + 1);
    targetY = random(minY, maxY + 1);
    moveTime = currentTime;
  }

  currentX += (targetX - currentX) / moveSpeed;
  currentY += (targetY - currentY) / moveSpeed;

  display.clearDisplay();

  if (blinkState == 0) {
    drawEye(currentX, currentY);
  } else {
    drawBlink(currentX, currentY);
  }

  display.display();
  delay(25);
}

void drawEye(int x, int y) {
  int leftX = x;
  int rightX = x + eyeWidth + eyeSpacing;
  display.fillRoundRect(leftX, y, eyeWidth, eyeHeight, 5, WHITE);
  display.fillRoundRect(rightX, y, eyeWidth, eyeHeight, 5, WHITE);
}

void drawBlink(int x, int y) {
  int leftX = x;
  int rightX = x + eyeWidth + eyeSpacing;
  display.fillRect(leftX, y + eyeHeight / 2 - 2, eyeWidth, 4, WHITE);
  display.fillRect(rightX, y + eyeHeight / 2 - 2, eyeWidth, 4, WHITE);
}
