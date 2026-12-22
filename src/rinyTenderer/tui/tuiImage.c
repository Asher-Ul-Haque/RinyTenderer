#include <rinyTenderer/renderer/color.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/image.h>
#include <rinyTenderer/tui/tui.h>

static inline uint8_t modulateChannel(uint8_t a, uint8_t b)
{
  return (uint8_t)(((uint32_t)a * (uint32_t)b + 127u) / 255u);
}

static inline float clamp01(float v)
{
  if (v < 0.0f) return 0.0f;
  if (v > 1.0f) return 1.0f;
  return v;
}

static inline int clampInt(int V, int LOW, int HIGH)
{
  if (V < LOW)  return LOW;
  if (V > HIGH) return HIGH;
  return V;
}

JUST_API void tuiDrawImage(TerminalFrame* FRAME, TuiImage IMG)
{
  JUST_ASSERT_DEBUG(FRAME != NULL);

  if (IMG.image == NULL || IMG.image->pixels == NULL ||
      IMG.image->width == 0 || IMG.image->height == 0)
  {
    return;
  }

  float x0 = IMG.topLeft.x;
  float y0 = IMG.topLeft.y;
  float x1 = IMG.bottomRight.x;
  float y1 = IMG.bottomRight.y;

  if (x1 <= x0 || y1 <= y0)
  {
    return;
  }

  float rectW = x1 - x0;
  float rectH = y1 - y0;

  if (IMG.preserveAspect)
  {
    float imgAspect  = (float)IMG.image->width / (float)IMG.image->height;
    float rectAspect = rectW / rectH;

    if (rectAspect > imgAspect)
    {
      float fittedW  = rectH * imgAspect;
      x0            += (rectW - fittedW) * 0.5f;
      rectW          = fittedW;
      x1             = x0 + rectW;
    }
    else if (rectAspect < imgAspect)
    {
      float fittedH  = rectW / imgAspect;
      y0            += (rectH - fittedH) * 0.5f;
      rectH          = fittedH;
      y1             = y0 + rectH;
    }
  }

  if (rectW <= 0.0f || rectH <= 0.0f)
  {
    return;
  }

  int maxX = (int)FRAME->size.x;
  int maxY = (int)FRAME->size.y * 2;

  int startX = clampInt((int)floorf(x0), 0, maxX);
  int endX   = clampInt((int)ceilf(x1),  0, maxX);
  int startY = clampInt((int)floorf(y0), 0, maxY);
  int endY   = clampInt((int)ceilf(y1),  0, maxY);

  if (startX >= endX || startY >= endY)
  {
    return;
  }

  for (int py = startY; py < endY; ++py)
  {
    float v0 = clamp01(((float)py - y0) / rectH);
    float v1 = clamp01(((float)(py + 1) - y0) / rectH);

    for (int px = startX; px < endX; ++px)
    {
      float u0 = clamp01(((float)px - x0) / rectW);
      float u1 = clamp01(((float)(px + 1) - x0) / rectW);

      RGBAcolor texel = terminalImageSampleBox(IMG.image, u0, v0, u1, v1);

      RGBAcolor tinted = 
        {
          .r = modulateChannel(texel.r, IMG.tint.r),
          .g = modulateChannel(texel.g, IMG.tint.g),
          .b = modulateChannel(texel.b, IMG.tint.b),
          .a = modulateChannel(texel.a, IMG.tint.a)
        };

      TerminalColor color = terminalColorFromRGBA(tinted.r, tinted.g, tinted.b, tinted.a);
      if (color == TERMINAL_COLOR_TRANSPARENT) continue;

      FramePos pos = 
        {
          .x = (float)px,
          .y = (float)py,
          .z = IMG.topLeft.z
        };
      frameSetPixel(FRAME, pos, color);
    }
  }
}
