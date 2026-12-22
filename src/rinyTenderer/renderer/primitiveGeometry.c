#include <rinyTenderer/renderer/primitiveGeometry.h>
#include <rinyTenderer/renderer/color.h>
#include <stdint.h>


// - - - Geometry - - - 

JUST_API void frameLine(
    TerminalFrame*    FRAME, 
    FramePos          START_POS, 
    FramePos          END_POS, 
    RGBAcolor         START_COLOR,
    RGBAcolor         END_COLOR)
{
  int x0 = START_POS.x;
  int y0 = START_POS.y;
  int x1 = END_POS.x;
  int y1 = END_POS.y;
  int z0 = START_POS.z;
  int z1 = END_POS.z;

  int r0 = START_COLOR.r, g0 = START_COLOR.g, b0 = START_COLOR.b, a0 = START_COLOR.a;
  int r1 = END_COLOR.r,   g1 = END_COLOR.g,   b1 = END_COLOR.b,   a1 = END_COLOR.a;

  // - - - Handle steep lines by swapping axes
  bool steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep)
  {
    int temp = x0; x0 = y0; y0 = temp;
    temp = x1;     x1 = y1; y1 = temp;
  }

  // - - - Iterate from left to right
  if (x0 > x1)
  {
    int temp = x0; x0 = x1; x1 = temp;
    temp = y0;     y0 = y1; y1 = temp;
    temp = z0;     z0 = z1; z1 = temp;

    temp = r0; r0 = r1; r1 = temp;
    temp = g0; g0 = g1; g1 = temp;
    temp = b0; b0 = b1; b1 = temp;
    temp = a0; a0 = a1; a1 = temp;
  }

  int dx        = x1 - x0;
  int dy        = abs(y1 - y0);
  int error     = dx / 2;
  int ystep     = (y0 < y1) ? 1 : -1;
  int y         = y0;
  int totalSteps = (dx > 0) ? dx : 1;

  for (int x = x0; x <= x1; x++)
  {
    int tNum     = x - x0;
    int currentZ = z0 + ((z1 - z0) * tNum) / totalSteps;
    int currR    = r0 + ((r1 - r0) * tNum) / totalSteps;
    int currG    = g0 + ((g1 - g0) * tNum) / totalSteps;
    int currB    = b0 + ((b1 - b0) * tNum) / totalSteps;
    int currA    = a0 + ((a1 - a0) * tNum) / totalSteps;

    FramePos position = 
    {
      .x = steep ? y : x,
      .y = steep ? x : y,
      .z = (uint16_t) currentZ
    };

    TerminalColor termColor = terminalColorFromRGBA((uint8_t)currR, (uint8_t)currG, (uint8_t)currB, (uint8_t)currA);
    frameSetPixel(FRAME, position, termColor);

    error -= dy;
    if (error < 0)
    {
      y   += ystep;
      error += dx;
    }
  }
}

JUST_API void frameTriangle(
    TerminalFrame*    FRAME, 
    FramePos          POINT_A, 
    FramePos          POINT_B, 
    FramePos          POINT_C, 
    RGBAcolor         COLORS[3])
{
  int ax = POINT_A.x; int ay = POINT_A.y; int az = POINT_A.z;
  int bx = POINT_B.x; int by = POINT_B.y; int bz = POINT_B.z;
  int cx = POINT_C.x; int cy = POINT_C.y; int cz = POINT_C.z;

  RGBAcolor c0 = COLORS[0];
  RGBAcolor c1 = COLORS[1];
  RGBAcolor c2 = COLORS[2];

  // - - - Bubble sort vertices by Y (ay <= by <= cy) and keep colors synchronized
  if (ay > by)
  {
    int temp = ax; ax = bx; bx = temp;
    temp = ay;     ay = by; by = temp;
    temp = az;     az = bz; bz = temp;
    RGBAcolor ct = c0; c0 = c1; c1 = ct;
  }
  if (ay > cy)
  {
    int temp = ax; ax = cx; cx = temp;
    temp = ay;     ay = cy; cy = temp;
    temp = az;     az = cz; cz = temp;
    RGBAcolor ct = c0; c0 = c2; c2 = ct;
  }
  if (by > cy)
  {
    int temp = bx; bx = cx; cx = temp;
    temp = by;     by = cy; cy = temp;
    temp = bz;     bz = cz; cz = temp;
    RGBAcolor ct = c1; c1 = c2; c2 = ct;
  }

  int height = cy - ay;
  if (height == 0) return; // Degenerate triangle

  // - - - Bottom half (ay to by)
  if (ay != by)
  {
    int segmentHeight = by - ay;
    for (int y = ay; y <= by; ++y)
    {
      int x1 = ax + ((cx - ax) * (y - ay)) / height;
      int z1 = az + ((cz - az) * (y - ay)) / height;
      int r1 = c0.r + ((c2.r - c0.r) * (y - ay)) / height;
      int g1 = c0.g + ((c2.g - c0.g) * (y - ay)) / height;
      int b1 = c0.b + ((c2.b - c0.b) * (y - ay)) / height;
      int a1 = c0.a + ((c2.a - c0.a) * (y - ay)) / height;

      int x2 = ax + ((bx - ax) * (y - ay)) / segmentHeight;
      int z2 = az + ((bz - az) * (y - ay)) / segmentHeight;
      int r2 = c0.r + ((c1.r - c0.r) * (y - ay)) / segmentHeight;
      int g2 = c0.g + ((c1.g - c0.g) * (y - ay)) / segmentHeight;
      int b2 = c0.b + ((c1.b - c0.b) * (y - ay)) / segmentHeight;
      int a2 = c0.a + ((c1.a - c0.a) * (y - ay)) / segmentHeight;

      int minX, maxX, minZ, maxZ;
      int minR, maxR, minG, maxG, minB, maxB, minA, maxA;

      if (x1 > x2)
      {
        minX = x2; minZ = z2; minR = r2; minG = g2; minB = b2; minA = a2;
        maxX = x1; maxZ = z1; maxR = r1; maxG = g1; maxB = b1; maxA = a1;
      }
      else
      {
        minX = x1; minZ = z1; minR = r1; minG = g1; minB = b1; minA = a1;
        maxX = x2; maxZ = z2; maxR = r2; maxG = g2; maxB = b2; maxA = a2;
      }

      int width = maxX - minX;
      for (int x = minX; x <= maxX; ++x)
      {
        int currentZ = minZ;
        int currR = minR, currG = minG, currB = minB, currA = minA;

        if (width > 0)
        {
          int tNum   = x - minX;
          currentZ   = minZ + ((maxZ - minZ) * tNum) / width;
          currR      = minR + ((maxR - minR) * tNum) / width;
          currG      = minG + ((maxG - minG) * tNum) / width;
          currB      = minB + ((maxB - minB) * tNum) / width;
          currA      = minA + ((maxA - minA) * tNum) / width;
        }

        FramePos pos = { .x = x, .y = y, .z = (uint16_t)currentZ };
        TerminalColor tc = terminalColorFromRGBA((uint8_t)currR, (uint8_t)currG, (uint8_t)currB, (uint8_t)currA);
        frameSetPixel(FRAME, pos, tc);
      }
    }
  }

  // - - - Top half (by to cy)
  if (by != cy)
  {
    int segmentHeight = cy - by;
    for (int y = by + 1; y <= cy; ++y)
    {
      int x1 = ax + ((cx - ax) * (y - ay)) / height;
      int z1 = az + ((cz - az) * (y - ay)) / height;
      int r1 = c0.r + ((c2.r - c0.r) * (y - ay)) / height;
      int g1 = c0.g + ((c2.g - c0.g) * (y - ay)) / height;
      int b1 = c0.b + ((c2.b - c0.b) * (y - ay)) / height;
      int a1 = c0.a + ((c2.a - c0.a) * (y - ay)) / height;

      int x2 = bx + ((cx - bx) * (y - by)) / segmentHeight;
      int z2 = bz + ((cz - bz) * (y - by)) / segmentHeight;
      int r2 = c1.r + ((c2.r - c1.r) * (y - by)) / segmentHeight;
      int g2 = c1.g + ((c2.g - c1.g) * (y - by)) / segmentHeight;
      int b2 = c1.b + ((c2.b - c1.b) * (y - by)) / segmentHeight;
      int a2 = c1.a + ((c2.a - c1.a) * (y - by)) / segmentHeight;

      int minX, maxX, minZ, maxZ;
      int minR, maxR, minG, maxG, minB, maxB, minA, maxA;

      if (x1 > x2)
      {
        minX = x2; minZ = z2; minR = r2; minG = g2; minB = b2; minA = a2;
        maxX = x1; maxZ = z1; maxR = r1; maxG = g1; maxB = b1; maxA = a1;
      }
      else
      {
        minX = x1; minZ = z1; minR = r1; minG = g1; minB = b1; minA = a1;
        maxX = x2; maxZ = z2; maxR = r2; maxG = g2; maxB = b2; maxA = a2;
      }

      int width = maxX - minX;
      for (int x = minX; x <= maxX; ++x)
      {
        int currentZ = minZ;
        int currR = minR, currG = minG, currB = minB, currA = minA;

        if (width > 0)
        {
          int tNum   = x - minX;
          currentZ   = minZ + ((maxZ - minZ) * tNum) / width;
          currR      = minR + ((maxR - minR) * tNum) / width;
          currG      = minG + ((maxG - minG) * tNum) / width;
          currB      = minB + ((maxB - minB) * tNum) / width;
          currA      = minA + ((maxA - minA) * tNum) / width;
        }

        FramePos pos = { .x = x, .y = y, .z = (uint16_t)currentZ };
        TerminalColor tc = terminalColorFromRGBA((uint8_t)currR, (uint8_t)currG, (uint8_t)currB, (uint8_t)currA);
        frameSetPixel(FRAME, pos, tc);
      }
    }
  }
}

static inline int lerpInt(int a, int b, int num, int den)
{
  return (den > 0) ? (a + ((b - a) * num) / den) : a;
}

static inline float lerpFloat(float a, float b, float t)
{
  return a + (b - a) * t;
}

static inline uint8_t mulChannel8(uint8_t a, uint8_t b)
{
  return (uint8_t)(((uint32_t)a * (uint32_t)b + 127u) / 255u);
}

JUST_API void frameTriangleTextured(
  TerminalFrame*        FRAME,
  FramePos              POINT_A,
  FramePos              POINT_B,
  FramePos              POINT_C,
  RGBAcolor             COLORS[3],
  vec2s                 UV_A,
  vec2s                 UV_B,
  vec2s                 UV_C,
  const TerminalImage*  TEXTURE)
{

  if (FRAME == NULL || TEXTURE == NULL || TEXTURE->pixels == NULL ||
      TEXTURE->width == 0 || TEXTURE->height == 0)
  {
    return;
  }

  int ax = (int)POINT_A.x, ay = (int)POINT_A.y, az = (int)POINT_A.z;
  int bx = (int)POINT_B.x, by = (int)POINT_B.y, bz = (int)POINT_B.z;
  int cx = (int)POINT_C.x, cy = (int)POINT_C.y, cz = (int)POINT_C.z;

  RGBAcolor c0 = COLORS[0], c1 = COLORS[1], c2 = COLORS[2];
  vec2s uv0 = UV_A, uv1 = UV_B, uv2 = UV_C;

  // - - - Sort vertices by Y (ay <= by <= cy) and keep colors + UVs synchronized
  if (ay > by)
  {
    int t = ax; ax = bx; bx = t; t = ay; ay = by; by = t; t = az; az = bz; bz = t;
    RGBAcolor ct = c0; c0 = c1; c1 = ct;
    vec2s uvt = uv0; uv0 = uv1; uv1 = uvt;
  }
  if (ay > cy)
  {
    int t = ax; ax = cx; cx = t; t = ay; ay = cy; cy = t; t = az; az = cz; cz = t;
    RGBAcolor ct = c0; c0 = c2; c2 = ct;
    vec2s uvt = uv0; uv0 = uv2; uv2 = uvt;
  }
  if (by > cy)
  {
    int t = bx; bx = cx; cx = t; t = by; by = cy; cy = t; t = bz; bz = cz; cz = t;
    RGBAcolor ct = c1; c1 = c2; c2 = ct;
    vec2s uvt = uv1; uv1 = uv2; uv2 = uvt;
  }

  int height = cy - ay;
  if (height == 0) return;

  int maxX = (int)FRAME->size.x - 1;
  int maxY = (int)FRAME->size.y * 2 - 1;

  // - - - Bottom half (ay to by)
  if (ay != by)
  {
    int segH = by - ay;
    for (int y = ay; y <= by; ++y)
    {
      if (y < 0 || y > maxY) continue;

      int numLong  = y - ay;
      int numShort = y - ay;

      int x1 = lerpInt(ax, cx, numLong, height);
      int z1 = lerpInt(az, cz, numLong, height);
      int r1 = lerpInt(c0.r, c2.r, numLong, height);
      int g1 = lerpInt(c0.g, c2.g, numLong, height);
      int b1 = lerpInt(c0.b, c2.b, numLong, height);
      int a1 = lerpInt(c0.a, c2.a, numLong, height);
      float u1 = lerpFloat(uv0.raw[0], uv2.raw[0], (float)numLong / (float)height);
      float v1 = lerpFloat(uv0.raw[1], uv2.raw[1], (float)numLong / (float)height);

      int x2 = lerpInt(ax, bx, numShort, segH);
      int z2 = lerpInt(az, bz, numShort, segH);
      int r2 = lerpInt(c0.r, c1.r, numShort, segH);
      int g2 = lerpInt(c0.g, c1.g, numShort, segH);
      int b2 = lerpInt(c0.b, c1.b, numShort, segH);
      int a2 = lerpInt(c0.a, c1.a, numShort, segH);
      float u2 = lerpFloat(uv0.raw[0], uv1.raw[0], (float)numShort / (float)segH);
      float v2 = lerpFloat(uv0.raw[1], uv1.raw[1], (float)numShort / (float)segH);

      int minX, maxSpanX, minZ, maxZ;
      int minR, maxR, minG, maxG, minB, maxB, minA, maxA;
      float minU, maxU, minV, maxV;

      if (x1 > x2)
      {
        minX = x2; minZ = z2; minR = r2; minG = g2; minB = b2; minA = a2; minU = u2; minV = v2;
        maxSpanX = x1; maxZ = z1; maxR = r1; maxG = g1; maxB = b1; maxA = a1; maxU = u1; maxV = v1;
      }
      else
      {
        minX = x1; minZ = z1; minR = r1; minG = g1; minB = b1; minA = a1; minU = u1; minV = v1;
        maxSpanX = x2; maxZ = z2; maxR = r2; maxG = g2; maxB = b2; maxA = a2; maxU = u2; maxV = v2;
      }

      int spanW = maxSpanX - minX;
      for (int x = minX; x <= maxSpanX; ++x)
      {
        if (x < 0 || x > maxX) continue;

        int numX = x - minX;
        float tX = (spanW > 0) ? (float)numX / (float)spanW : 0.0f;

        int z = lerpInt(minZ, maxZ, numX, spanW);
        int r = lerpInt(minR, maxR, numX, spanW);
        int g = lerpInt(minG, maxG, numX, spanW);
        int b = lerpInt(minB, maxB, numX, spanW);
        int a = lerpInt(minA, maxA, numX, spanW);

        float u = lerpFloat(minU, maxU, tX);
        float v = lerpFloat(minV, maxV, tX);

        // Wrap UVs for repeating/atlas tiles, then nearest-sample
        u = u - floorf(u);
        v = v - floorf(v);
        if (u < 0.0f) u += 1.0f;
        if (v < 0.0f) v += 1.0f;

        uint32_t tx = (uint32_t)(u * (float)TEXTURE->width);
        uint32_t ty = (uint32_t)(v * (float)TEXTURE->height);
        if (tx >= TEXTURE->width)  tx = TEXTURE->width - 1;
        if (ty >= TEXTURE->height) ty = TEXTURE->height - 1;

        RGBAcolor texel = TEXTURE->pixels[(size_t)ty * (size_t)TEXTURE->width + (size_t)tx];
        RGBAcolor finalPx = {
          .r = mulChannel8(texel.r, (uint8_t)r),
          .g = mulChannel8(texel.g, (uint8_t)g),
          .b = mulChannel8(texel.b, (uint8_t)b),
          .a = mulChannel8(texel.a, (uint8_t)a)
        };

        if (finalPx.a < 128) continue;

        TerminalColor tc = terminalColorFromRGBA(finalPx.r, finalPx.g, finalPx.b, finalPx.a);
        if (tc == TERMINAL_COLOR_TRANSPARENT) continue;

        FramePos pos = { .x = (float)x, .y = (float)y, .z = (float)(uint16_t)z };
        frameSetPixel(FRAME, pos, tc);
      }
    }
  }

  // - - - Top half (by + 1 to cy)
  if (by != cy)
  {
    int segH = cy - by;
    for (int y = by + 1; y <= cy; ++y)
    {
      if (y < 0 || y > maxY) continue;

      int numLong  = y - ay;
      int numShort = y - by;

      int x1 = lerpInt(ax, cx, numLong, height);
      int z1 = lerpInt(az, cz, numLong, height);
      int r1 = lerpInt(c0.r, c2.r, numLong, height);
      int g1 = lerpInt(c0.g, c2.g, numLong, height);
      int b1 = lerpInt(c0.b, c2.b, numLong, height);
      int a1 = lerpInt(c0.a, c2.a, numLong, height);
      float u1 = lerpFloat(uv0.raw[0], uv2.raw[0], (float)numLong / (float)height);
      float v1 = lerpFloat(uv0.raw[1], uv2.raw[1], (float)numLong / (float)height);

      int x2 = lerpInt(bx, cx, numShort, segH);
      int z2 = lerpInt(bz, cz, numShort, segH);
      int r2 = lerpInt(c1.r, c2.r, numShort, segH);
      int g2 = lerpInt(c1.g, c2.g, numShort, segH);
      int b2 = lerpInt(c1.b, c2.b, numShort, segH);
      int a2 = lerpInt(c1.a, c2.a, numShort, segH);
      float u2 = lerpFloat(uv1.raw[0], uv2.raw[0], (float)numShort / (float)segH);
      float v2 = lerpFloat(uv1.raw[1], uv2.raw[1], (float)numShort / (float)segH);

      int minX, maxSpanX, minZ, maxZ;
      int minR, maxR, minG, maxG, minB, maxB, minA, maxA;
      float minU, maxU, minV, maxV;

      if (x1 > x2)
      {
        minX = x2; minZ = z2; minR = r2; minG = g2; minB = b2; minA = a2; minU = u2; minV = v2;
        maxSpanX = x1; maxZ = z1; maxR = r1; maxG = g1; maxB = b1; maxA = a1; maxU = u1; maxV = v1;
      }
      else
      {
        minX = x1; minZ = z1; minR = r1; minG = g1; minB = b1; minA = a1; minU = u1; minV = v1;
        maxSpanX = x2; maxZ = z2; maxR = r2; maxG = g2; maxB = b2; maxA = a2; maxU = u2; maxV = v2;
      }

      int spanW = maxSpanX - minX;
      for (int x = minX; x <= maxSpanX; ++x)
      {
        if (x < 0 || x > maxX) continue;

        int numX = x - minX;
        float tX = (spanW > 0) ? (float)numX / (float)spanW : 0.0f;

        int z = lerpInt(minZ, maxZ, numX, spanW);
        int r = lerpInt(minR, maxR, numX, spanW);
        int g = lerpInt(minG, maxG, numX, spanW);
        int b = lerpInt(minB, maxB, numX, spanW);
        int a = lerpInt(minA, maxA, numX, spanW);

        float u = lerpFloat(minU, maxU, tX);
        float v = lerpFloat(minV, maxV, tX);

        u = u - floorf(u);
        v = v - floorf(v);
        if (u < 0.0f) u += 1.0f;
        if (v < 0.0f) v += 1.0f;

        uint32_t tx = (uint32_t)(u * (float)TEXTURE->width);
        uint32_t ty = (uint32_t)(v * (float)TEXTURE->height);
        if (tx >= TEXTURE->width)  tx = TEXTURE->width - 1;
        if (ty >= TEXTURE->height) ty = TEXTURE->height - 1;

        RGBAcolor texel = TEXTURE->pixels[(size_t)ty * (size_t)TEXTURE->width + (size_t)tx];
        RGBAcolor finalPx = {
          .r = mulChannel8(texel.r, (uint8_t)r),
          .g = mulChannel8(texel.g, (uint8_t)g),
          .b = mulChannel8(texel.b, (uint8_t)b),
          .a = mulChannel8(texel.a, (uint8_t)a)
        };

        if (finalPx.a < 128) continue;

        TerminalColor tc = terminalColorFromRGBA(finalPx.r, finalPx.g, finalPx.b, finalPx.a);
        if (tc == TERMINAL_COLOR_TRANSPARENT) continue;

        FramePos pos = { .x = (float)x, .y = (float)y, .z = (float)(uint16_t)z };
        frameSetPixel(FRAME, pos, tc);
      }
    }
  }
}
