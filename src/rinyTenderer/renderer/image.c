#define STB_IMAGE_IMPLEMENTATION
#include <justLibrary.h>
#include <rinyTenderer/_structs.h>
#include <stb_image.h>
#include <rinyTenderer/renderer/color.h>

static inline float wrapCoord(float T, bool WRAP)
{
  if (WRAP)
  {
    float f = T - floorf(T);
    if (f < 0.0f) f += 1.0f;
    return f;
  }
  if (T < 0.0f) return 0.0f;
  if (T > 1.0f) return 1.0f;

  return T;
}

static inline int clampInt(int V, int LOW, int HIGH)
{
  if (V < LOW)  return LOW;
  if (V > HIGH) return HIGH;
  return V;
}

static bool copyStbiToTerminalImage(TerminalImage* IMAGE, stbi_uc* RAW, int WIDTH, int HEIGHT)
{
  if (RAW == NULL) goto error; 
  if (WIDTH <= 0)  goto error;
  if (HEIGHT <= 0) goto error;

  size_t      count  = (size_t)WIDTH * (size_t)HEIGHT;
  RGBAcolor*  pixels = (RGBAcolor*) JUST_CALLOC_TAGGED(count, sizeof(RGBAcolor), RINY_TENDERER_TAG);
  if (pixels == NULL) goto error;

  // - --  RGBAcolor is {r, g, b, a}, matching STBI_rgb_alpha byte for byte
  memcpy(pixels, RAW, count * sizeof(RGBAcolor));
  stbi_image_free(RAW);

  IMAGE->pixels = pixels;
  IMAGE->width  = (uint16_t)WIDTH;
  IMAGE->height = (uint16_t)HEIGHT;

  size_t countTransparent = 0;
  for (size_t i = 0; i < count; ++i)
  {
    if (pixels[i].a < 128)
    {
      countTransparent++;
    }
  }
  JUST_LOG_TRACE("[IMAGE] : Transparent count : %zu", countTransparent);

  return true;

error:
  stbi_image_free(RAW);
  return false;
}

JUST_API bool terminalLoadImageFromFile(TerminalImage* IMAGE, const char* FILE_PATH)
{
  JUST_ASSERT_DEBUG(IMAGE != NULL);
  JUST_ASSERT_DEBUG(FILE_PATH != NULL);

  int       width     = 0;
  int       height    = 0;
  int       channels  = 0;
  stbi_uc*  raw       = stbi_load(
    FILE_PATH, 
    &width, 
    &height, 
    &channels, 
    STBI_rgb_alpha);

  if (!copyStbiToTerminalImage(IMAGE, raw, width, height))
  {
    JUST_LOG_WARNING("[IMAGE] : Failed to load image from file: %s", FILE_PATH);
    return false;
  }

  return true;
}

JUST_API bool terminalLoadImageFromMemory(TerminalImage* IMAGE, const uint8_t* DATA, size_t DATA_SIZE)
{
  JUST_ASSERT_DEBUG(IMAGE != NULL);
  JUST_ASSERT_DEBUG(DATA != NULL);
  JUST_ASSERT_DEBUG(DATA_SIZE <= (size_t)INT32_MAX);
  JUST_ASSERT_DEBUG(DATA_SIZE > 0);

  int width = 0, height = 0, channels = 0;
  stbi_uc* raw = stbi_load_from_memory(
    DATA, 
    (int)DATA_SIZE, 
    &width, 
    &height, 
    &channels, 
    STBI_rgb_alpha);
  if (!copyStbiToTerminalImage(IMAGE, raw, width, height))
  {
    JUST_LOG_WARNING("[IMAGE] : Failed to load image from memory");
    return false;
  }

  return true;
}

JUST_API RGBAcolor terminalImageSampleNearest(const TerminalImage* IMAGE, float U, float V, bool WRAP)
{
  JUST_ASSERT_DEBUG(IMAGE != NULL);
  JUST_ASSERT_DEBUG(IMAGE->pixels != NULL);
  JUST_ASSERT_DEBUG(IMAGE->width > 0);
  JUST_ASSERT_DEBUG(IMAGE->height > 0);

  float u = wrapCoord(U, WRAP);
  float v = wrapCoord(V, WRAP);

  int x = clampInt((int)(u * (float)IMAGE->width), 0, (int)IMAGE->width - 1);
  int y = clampInt((int)(v * (float)IMAGE->height), 0, (int)IMAGE->height - 1);

  return IMAGE->pixels[(size_t)y * (size_t)IMAGE->width + (size_t)x];
}

JUST_API RGBAcolor terminalImageSampleBox(const TerminalImage* IMAGE, float U0, float V0, float U1, float V1)
{
  JUST_ASSERT_DEBUG(IMAGE != NULL);
  JUST_ASSERT_DEBUG(IMAGE->pixels != NULL);
  JUST_ASSERT_DEBUG(IMAGE->width > 0);
  JUST_ASSERT_DEBUG(IMAGE->height > 0);

  if (U0 > U1) 
  {
    float tmp = U0;
    U0        = U1;
    U1        = tmp;
  }
  if (V0 > V1)
  {
    float tmp = V0;
    V0        = V1;
    V1        = tmp;
  }

  U0 = wrapCoord(U0, false);
  U1 = wrapCoord(U1, false);
  V0 = wrapCoord(V0, false);
  V1 = wrapCoord(V1, false);

  int x0 = clampInt((int)(U0 * (float)IMAGE->width), 0, (int)IMAGE->width - 1);
  int y0 = clampInt((int)(V0 * (float)IMAGE->height), 0, (int)IMAGE->height - 1);
  int x1 = clampInt((int)ceilf(U1 * (float)IMAGE->width) - 1,  x0, (int)IMAGE->width - 1);
  int y1 = clampInt((int)ceilf(V1 * (float)IMAGE->height) - 1, y0, (int)IMAGE->height - 1);

  uint64_t sumR = 0, sumG = 0, sumB = 0, sumA = 0;
  uint64_t count = 0;

  for (int y = y0; y <= y1; ++y)
  {
    size_t row = (size_t)y * (size_t)IMAGE->width;
    for (int x = x0; x <= x1; ++x)
    {
      RGBAcolor p = IMAGE->pixels[row + (size_t)x];
      sumR += p.r;
      sumG += p.g;
      sumB += p.b;
      sumA += p.a;
      count++;
    }
  }

  if (count == 0) return (RGBAcolor) { 0, 0, 0, 0 };

  return (RGBAcolor)
    {
      .r = (uint8_t)(sumR / count),
      .g = (uint8_t)(sumG / count),
      .b = (uint8_t)(sumB / count),
      .a = (uint8_t)(sumA / count)
    };
}

JUST_API void terminalUnloadImage(TerminalImage* IMAGE)
{
  JUST_ASSERT_DEBUG(IMAGE != NULL);
  JUST_ASSERT_DEBUG(IMAGE->pixels != NULL);

  JUST_FREE(IMAGE->pixels);
  IMAGE->pixels = NULL;
  IMAGE->width  = 0;
  IMAGE->height = 0;
}
