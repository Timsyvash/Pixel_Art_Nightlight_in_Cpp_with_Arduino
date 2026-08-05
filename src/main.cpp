#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

const short matrix_pin = 9;
const short pir_pin = 6;
const short width = 8;
const short height = 8;
const short num_pixels = width * height;

unsigned long last_time = 0;
unsigned long last_time_show = 0;

Adafruit_NeoPixel matrix(num_pixels, matrix_pin, NEO_GRB + NEO_KHZ800);

short art[width][height] = {
    {0, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 1, 1, 0, 0, 0},
    {0, 0, 1, 1, 0, 0, 0, 0},
    {0, 1, 1, 0, 0, 0, 0, 0},
};

void setup()
{
  pinMode(pir_pin, INPUT);
  matrix.begin();
  matrix.setBrightness(50);
  matrix.clear();
  matrix.show();
}

void loop()
{
  unsigned long cur_time = millis();

  if (digitalRead(pir_pin) == HIGH && (cur_time - last_time >= 500))
  {
    last_time = cur_time;

    for (short w = 0; w < width; w++)
    {
      for (short h = 0; h < height; h++)
      {
        short pixel_index = w * height + h;

        if (art[w][h] == 1)
        {
          matrix.setPixelColor(pixel_index, matrix.Color(0, 0, 255));
        }
        else
        {
          matrix.setPixelColor(pixel_index, matrix.Color(0, 0, 0));
        }
      }
    }

    matrix.show();

    if (cur_time - last_time_show >= 30000)
    {
      last_time_show = cur_time;

      matrix.clear();
      matrix.show();
    }
  }
  else
  {
    if (cur_time - last_time >= 500)
    {
      last_time = cur_time;

      for (short i = 0; i < num_pixels; i++)
      {
        matrix.setPixelColor(i, matrix.Color(0, 0, 0));
      }
    }
  }
}
