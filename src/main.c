#include <rinyTenderer/renderer/color.h>
#include "rinyTenderer/tui/tui.h"
#include <rinyTenderer/window.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/image.h>
#include <math.h>
#include <time.h>

static void computeFittedImageCellBounds(const TerminalFrame* frame,
                                         const TerminalImage* img,
                                         float x0, float y0, float x1, float y1,
                                         bool preserveAspect,
                                         int* outCellX0, int* outCellY0,
                                         int* outCellX1, int* outCellY1)
{
    float rectW = x1 - x0;
    float rectH = y1 - y0;

    if (preserveAspect && img != NULL && img->width > 0 && img->height > 0)
    {
        float imgAspect  = (float)img->width / (float)img->height;
        float rectAspect = rectW / rectH;

        if (rectAspect > imgAspect)
        {
            float fittedW = rectH * imgAspect;
            x0 += (rectW - fittedW) * 0.5f;
            rectW = fittedW;
            x1 = x0 + rectW;
        }
        else if (rectAspect < imgAspect)
        {
            float fittedH = rectW / imgAspect;
            y0 += (rectH - fittedH) * 0.5f;
            rectH = fittedH;
            y1 = y0 + rectH;
        }
    }

    int maxCellX = (int)frame->size.x;
    int maxCellY = (int)frame->size.y;
    int maxSubY  = maxCellY * 2;

    int startX = (int)floorf(x0);
    int endX   = (int)ceilf(x1);
    int startY = (int)floorf(y0) / 2;
    int endY   = (int)ceilf(y1) / 2;

    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;
    if (endX > maxCellX) endX = maxCellX;
    if (endY > maxCellY) endY = maxCellY;

    (void)maxSubY;
    *outCellX0 = startX;
    *outCellY0 = startY;
    *outCellX1 = endX;
    *outCellY1 = endY;
}

int main(void)
{
    terminalInit();

    TerminalFrame mainFrame;
    frameCreateRelative(&mainFrame,
                        (TerminalPosRel){ .x = 0.00f, .y = 0.00f },
                        (TerminalSizeRel){ .x = 0.9f, .y = 0.9f });

    TerminalImage previewImg = { 0 };
    bool hasImage = justFileExists("image.png") &&
                    terminalLoadImageFromFile(&previewImg, "image.png");

    TerminalColor clearColor = terminalColorFromRGBA(50, 30, 30, 255);

    if (hasImage && previewImg.pixels != NULL)
    {
        int lowAlpha = 0;
        int mappedToClear = 0;
        int mappedToTransparent = 0;
        int totalPx = previewImg.width * previewImg.height;

        for (int i = 0; i < totalPx; ++i)
        {
            RGBAcolor px = previewImg.pixels[i];
            if (px.a < 255) lowAlpha++;
            TerminalColor c = terminalColorFromRGBA(px.r, px.g, px.b, px.a);
            if (c == clearColor) mappedToClear++;
            if (c == TERMINAL_COLOR_TRANSPARENT) mappedToTransparent++;
        }

        JUST_LOG_WARNING("[IMG_SRC] %dx%d lowAlpha=%d mappedToClear=%d mappedToTransparent=%d",
                         previewImg.width, previewImg.height, lowAlpha,
                         mappedToClear, mappedToTransparent);
    }

    struct timespec frameDelay = { .tv_sec = 0, .tv_nsec = 16666666L };

    const float reqX0 = 2.0f, reqY0 = 2.0f, reqX1 = 114.0f, reqY1 = 68.0f;
    bool loggedFittedPixels = false;

    bool running = true;
    while (running)
    {
        terminalPollInput();
        if (terminalIsKeyDown(KEY_Q))
        {
            running = false;
        }

        frameClear(&mainFrame, clearColor);

        if (hasImage)
        {
            tuiDrawImage(&mainFrame, (TuiImage){
                .topLeft        = { .x = reqX0, .y = reqY0, .z = 2.0f },
                .bottomRight    = { .x = reqX1, .y = reqY1, .z = 2.0f },
                .image          = &previewImg,
                .tint           = { 255, 255, 255, 255 },
                .preserveAspect = true
            });
        }

        if (hasImage && !loggedFittedPixels)
        {
            int fx0 = 0, fy0 = 0, fx1 = 0, fy1 = 0;
            computeFittedImageCellBounds(&mainFrame, &previewImg,
                                           reqX0, reqY0, reqX1, reqY1, true,
                                           &fx0, &fy0, &fx1, &fy1);

            int w = (int)mainFrame.size.x;
            int clearHits = 0;
            int transparentHits = 0;
            int untouchedSubRows = 0;

            for (int y = fy0; y < fy1; ++y)
            {
                for (int x = fx0; x < fx1; ++x)
                {
                    size_t idx = (size_t)y * (size_t)w + (size_t)x;
                    uint16_t d0 = mainFrame.depthBuffer[(size_t)(y * 2) * (size_t)w + (size_t)x];
                    uint16_t d1 = mainFrame.depthBuffer[(size_t)(y * 2 + 1) * (size_t)w + (size_t)x];

                    if (d0 == UINT16_MAX || d1 == UINT16_MAX)
                    {
                        untouchedSubRows++;
                    }

                    TerminalColor fg = mainFrame.backFg[idx];
                    TerminalColor bg = mainFrame.backBg[idx];

                    if (fg == TERMINAL_COLOR_TRANSPARENT || bg == TERMINAL_COLOR_TRANSPARENT)
                    {
                        transparentHits++;
                    }

                    if (fg == clearColor || bg == clearColor)
                    {
                        if (clearHits < 40)
                        {
                            JUST_LOG_WARNING("[IMG_FIT_BLUE] x=%d y=%d fg=%d bg=%d char='%s' d0=%u d1=%u",
                                             x, y, (int)fg, (int)bg,
                                             &mainFrame.backChars[idx * CELL_SIZE_CHARS],
                                             (unsigned)d0, (unsigned)d1);
                        }
                        clearHits++;
                    }
                }
            }

            JUST_LOG_WARNING("[IMG_FIT] box=[%d..%d, %d..%d) clearHits=%d transHits=%d untouchedSubRows=%d",
                             fx0, fx1, fy0, fy1, clearHits, transparentHits, untouchedSubRows);
            loggedFittedPixels = true;
        }

        frameRender(&mainFrame);
        nanosleep(&frameDelay, NULL);
    }

    if (hasImage)
    {
        terminalUnloadImage(&previewImg);
    }
    frameDestroy(&mainFrame);
    terminalShutdown();
    return 0;
}
