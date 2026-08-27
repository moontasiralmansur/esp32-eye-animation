# ESP32 Eye Animation

An ESP32-based animated eye display using a 128x64 SSD1306 OLED, with random movement and blinking.

This is a personal fun/learning electronics project inspired by the style of animated eyes seen in EMO desk robots.

**Project by:** Moontasir Al Mansur

## Project Overview

This is a small ESP32/OLED animation project that renders two animated eyes on a 128x64 monochrome SSD1306 display.

The animation consists of:

- Two eyes drawn as rounded rectangles
- Random target positions
- Eased movement between positions
- Periodic blinking
- Open and closed eye states
- Approximately 25 ms per frame
- Approximately 40 frames per second

Both eyes always move together, and all movement is calculated at runtime rather than using pre-rendered frames.

## Features

- Animated eyes
- Random eye movement
- Eased movement
- Periodic blinking
- Open/closed eye states
- 128x64 monochrome OLED output
- I2C SSD1306 display

## Components Used

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 development board (exact variant not specified in the source project) | 1 | Runs the animation |
| SSD1306 128x64 monochrome OLED | 1 | Displays the animated eyes |

OLED details:

- Resolution: 128x64
- Interface: I2C
- Address: `0x3C`
- Reset: not connected (`OLED_RESET = -1`)

## Pin Connections

| OLED Pin | ESP32 Connection |
|---|---|
| VCC | Appropriate power connection for the OLED module |
| GND | GND |
| SDA | Default I2C SDA pin for the selected ESP32 board |
| SCL | Default I2C SCL pin for the selected ESP32 board |
| RST | Not connected (`OLED_RESET = -1`) |

Because the sketch does not explicitly assign SDA/SCL GPIOs, the exact pins depend on the selected ESP32 board's default `Wire` configuration.

For a common ESP32 DevKit configuration, the default I2C pins are typically GPIO 21 (SDA) and GPIO 22 (SCL). Verify the defaults for your specific board.

I2C address: `0x3C`

## Libraries Used

| Library | Type | Purpose |
|---|---|---|
| Wire | ESP32/Arduino core | I2C communication |
| Adafruit GFX Library | Third-party | Graphics functions |
| Adafruit SSD1306 | Third-party | SSD1306 OLED driver |

## How It Works

### Initialization

The sketch:

1. Initializes the SSD1306 display at I2C address `0x3C`.
2. Clears the display.
3. Updates the blank screen.
4. Waits briefly (a 1000 ms startup delay).
5. Centers both eyes on the screen.

### Eye Movement

The main loop:

1. Selects a new random target position every 2000–3500 ms.
2. Moves both eyes toward the target with integer easing (`moveSpeed = 4`).
3. Skips movement while blinking.

### Blinking

The main loop:

1. Triggers a blink approximately every 4000 ms.
2. Keeps the eyes closed for approximately 180 ms.
3. Draws open eyes as rounded rectangles.
4. Draws closed eyes as short horizontal bars.

### Rendering

The main loop:

1. Clears the display.
2. Draws the current eye state.
3. Updates the OLED with `display.display()`.
4. Waits 25 ms, giving approximately 40 FPS.

The animation therefore runs continuously: the eyes roam to random positions and blink periodically.

## How to Build / Upload

1. Install Arduino IDE.
2. Install ESP32 board support if necessary.
3. Install the Adafruit GFX Library and Adafruit SSD1306 (Library Manager).
4. Connect the OLED according to the pin table.
5. Open `EyeAnimation/EyeAnimation.ino`.
6. Select the appropriate ESP32 board.
7. Select the correct COM/serial port.
8. Upload the sketch.
9. The OLED should display the animated eyes.

## Project Structure

```text
esp32-eye-animation/
├── README.md
├── .gitignore
└── EyeAnimation/
    └── EyeAnimation.ino
```

## Notes / Limitations

- The exact ESP32 variant is not specified in the source project; board selection depends on the hardware you have.
- SDA/SCL use the board's default `Wire` pins; verify them for your board.
- The OLED reset pin is not connected (`OLED_RESET = -1`).
- The eyes are simple solid rounded rectangles; there are no pupils.
- Both eyes always move together.
- Only open and closed eye states are implemented.
- There is no input, sensor, or interactivity.
- The sketch uses no Serial output.

## Possible Improvements

- Add pupils to the eyes.
- Allow independent eye movement.
- Add more expressions.
- Make blink timing configurable.
- Add buttons or sensors for interaction.
- Add touch interaction.
- Add sound.
- Use more complex eye shapes.
- Add a menu or animation-selection system.

