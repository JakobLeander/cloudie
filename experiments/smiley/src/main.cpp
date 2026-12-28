#include <Adafruit_GFX.h>
#include <Adafruit_SSD1351.h>
#include <SPI.h>

#define CS_PIN 5
#define DC_PIN 16
#define RST_PIN 17

// Hardware SPI: MOSI=23, SCK=18 by default
Adafruit_SSD1351 tft(128, 128, &SPI, CS_PIN, DC_PIN, RST_PIN);
GFXcanvas16 frame(128, 128);

const uint16_t BLACK = 0x0000;
const uint16_t YELLOW = 0xFFE0;

const int EYE_WIDTH = 12;
const int EYE_OPEN_HEIGHT = 24;
const int EYE_CLOSED_HEIGHT = 4;

const uint32_t BLINK_INTERVAL_MS = 3000;
const uint32_t BLINK_DURATION_MS = 300;

// Eyes stay open for most of each interval, then close and reopen at the end.
int currentEyeHeight()
{
  const uint32_t openTime = BLINK_INTERVAL_MS - BLINK_DURATION_MS;
  const uint32_t elapsed = millis() % BLINK_INTERVAL_MS;
  if (elapsed < openTime)
  {
    return EYE_OPEN_HEIGHT;
  }

  const float progress =
      static_cast<float>(elapsed - openTime) / BLINK_DURATION_MS;
  const float openness = fabsf(1.0f - 2.0f * progress); // 1 -> 0 -> 1
  return EYE_CLOSED_HEIGHT +
         static_cast<int>((EYE_OPEN_HEIGHT - EYE_CLOSED_HEIGHT) * openness);
}

void drawEye(int centerX, int centerY, int height)
{
  frame.fillRoundRect(centerX - EYE_WIDTH / 2, centerY - height / 2,
                      EYE_WIDTH, height, min(EYE_WIDTH, height) / 2, BLACK);
}

void drawSmile()
{
  // Overlapping dots along an arc give a thick line with rounded ends.
  for (int angle = 20; angle <= 160; angle += 2)
  {
    const float radians = angle * DEG_TO_RAD;
    const int x = 64 + static_cast<int>(roundf(cosf(radians) * 34.0f));
    const int y = 68 + static_cast<int>(roundf(sinf(radians) * 34.0f));
    frame.fillCircle(x, y, 3, BLACK);
  }
}

void drawSmiley(int eyeHeight)
{
  frame.fillCircle(64, 64, 60, YELLOW);
  drawEye(44, 48, eyeHeight);
  drawEye(84, 48, eyeHeight);
  drawSmile();
}

void setup()
{
  SPI.begin(18, -1, 23, CS_PIN); // SCK, MISO (unused), MOSI, SS
  tft.begin(8000000);

  uint8_t channelContrast[] = {0xFF, 0xFF, 0xFF};
  uint8_t masterContrast = 0x0F;
  tft.sendCommand(SSD1351_CMD_CONTRASTABC, channelContrast, 3);
  tft.sendCommand(SSD1351_CMD_CONTRASTMASTER, &masterContrast, 1);

  tft.fillScreen(BLACK);
}

void loop()
{
  frame.fillScreen(BLACK);
  drawSmiley(currentEyeHeight());
  tft.drawRGBBitmap(0, 0, frame.getBuffer(), 128, 128);
  delay(25);
}
