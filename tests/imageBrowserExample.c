#include "justLibrary.h"
#include "rinyTenderer/_structs.h"
#include <rinyTenderer/renderer/image.h>
#include <rinyTenderer/window.h>
#include <rinyTenderer/tui/tui.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/color.h>
#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef enum ViewerError
{
  VIEWER_ERR_NONE = 0,
  VIEWER_ERR_EMPTY_PATH,
  VIEWER_ERR_FILE_NOT_FOUND,
  VIEWER_ERR_LOAD_FAILED
} ViewerError;

static char           filePathBuffer[320] = {0};
static size_t         cursorPos           = 0;
static ViewerError    viewerError         = VIEWER_ERR_EMPTY_PATH;
static TerminalImage  image               = {0};

static void trimWhitespaceInPlace(char* str)
{
  if (str == NULL) return;

  size_t len = strlen(str);
  if (len == 0) return;

  size_t start = 0;
  while (start < len && isspace((unsigned char)str[start]))
  {
    start++;
  }

  size_t end = len;
  while (end > start && isspace((unsigned char)str[end - 1]))
  {
    end--;
  }

  if (start > 0 && end > start)
  {
    memmove(str, str + start, end - start);
  }

  str[end - start] = '\0';
}

static const char* viewerErrorMessage(ViewerError err)
{
  switch (err)
  {
    case VIEWER_ERR_EMPTY_PATH:     return "Enter an image file path to display";
    case VIEWER_ERR_FILE_NOT_FOUND: return "File not found at the specified path";
    case VIEWER_ERR_LOAD_FAILED:    return "Could not decode/read image file";
    case VIEWER_ERR_NONE:
    default:                        return "";
  }
}

int main(void)
{
  terminalInit();

  TerminalFrame mainFrame;
  frameCreateRelative(&mainFrame, TOP_LEFT_FRAME_POS, FULLSCREEN_FRAME_SIZE);

  bool       running = true;
  TuiBoxType type    = TUI_BORDER_HEAVY;

  while (running)
  {
    terminalPollInput();
    if (terminalIsKeyDown(KEY_Q)) running = false;

    float frameW = mainFrame.size.x;
    float frameH = mainFrame.size.y;

    // Shared layout coordinates
    float outerRight = (frameW > 1.0f) ? (frameW - 1.0f) : 0.0f;
    float outerBot   = (frameH > 1.0f) ? ((frameH - 1.0f) * 2.0f) : 0.0f;

    FramePos previewTopLeft     = { .x = frameW / 4.0f,         .y = frameH / 4.0f };
    FramePos previewBottomRight = { .x = 3.0f * frameW / 4.0f,  .y = (frameH / 4.0f) * 6.0f };

    float inputLeft   = 1.0f + frameW / 4.0f;
    float inputRight  = -1.0f + 2.5f * frameW / 4.0f;
    float inputTop    = 4.0f + (frameH / 4.0f) * 6.0f;
    float inputBottom = frameH / 4.0f * 7.0f;
    float inputWidth  = (inputRight >= inputLeft) ? (inputRight - inputLeft + 1.0f) : 1.0f;

    FramePos inputBoxTopLeft     = { .x = frameW / 4.0f,        .y = (frameH / 4.0f) * 6.0f + 2.0f };
    FramePos inputBoxBottomRight = { .x = 2.5f * frameW / 4.0f, .y = frameH / 4.0f * 7.0f };

    FramePos btnTopLeft     = { .x = inputRight + 3.0f,   .y = (frameH / 4.0f) * 6.0f + 2.0f };
    FramePos btnBottomRight = { .x = 3.0f * frameW / 4.0f,  .y = frameH / 4.0f * 7.0f };

    frameClear(&mainFrame, TERMINAL_COLOR_LIGHT_GRAY);

    // Outer frame & title
    tuiDrawBox(&mainFrame, (TuiBox)
      {
        .topLeft     = { .x = 0.0f, .y = 0.0f },
        .bottomRight = { .x = outerRight, .y = outerBot },
        .color       = TERMINAL_COLOR_BLACK,
        .boxType     = type
      });

    tuiDrawTextCentered(&mainFrame, (TuiTextCentered)
      {
        .text     = "Image Viewer Example",
        .bgColor  = TERMINAL_COLOR_TRANSPARENT,
        .fgColor  = TERMINAL_COLOR_BLACK,
        .maxLen   = 32,
        .position = { .x = 0.0f, .y = 1.0f },
        .width    = frameW
      });

    // Preview box
    tuiDrawBox(&mainFrame, (TuiBox)
      {
        .topLeft     = previewTopLeft,
        .bottomRight = previewBottomRight,
        .color       = TERMINAL_COLOR_BLACK,
        .boxType     = type
      });

    if (viewerError != VIEWER_ERR_NONE)
    {
      const char* msg = viewerErrorMessage(viewerError);
      tuiDrawTextCentered(&mainFrame, (TuiTextCentered)
        {
          .text     = msg,
          .bgColor  = TERMINAL_COLOR_TRANSPARENT,
          .fgColor  = (viewerError == VIEWER_ERR_EMPTY_PATH) ? TERMINAL_COLOR_CHARCOAL : TERMINAL_COLOR_RED,
          .maxLen   = 64,
          .width    = previewBottomRight.x - previewTopLeft.x,
          .position = {
            .x = previewTopLeft.x,
            .y = (previewBottomRight.y + previewTopLeft.y) / 2.0f
          }
        });
    }
    else
    {
      tuiDrawImage(&mainFrame, (TuiImage)
        {
          .topLeft        = { .x = previewTopLeft.x,     .y = previewTopLeft.y + 2.0f },
          .bottomRight    = { .x = previewBottomRight.x, .y = previewBottomRight.y - 2.0f },
          .image          = &image,
          .preserveAspect = true,
          .tint           = { 255.0f, 255.0f, 255.0f, 255.0f }
        });
    }


    tuiDrawTextInput(&mainFrame, (TuiTextInput)
      {
        .topLeft     = { .x = inputLeft,  .y = inputTop },
        .bottomRight = { .x = inputRight, .y = inputBottom },
        .bgColor     = TERMINAL_COLOR_CHARCOAL,
        .fgColor     = TERMINAL_COLOR_BLACK,
        .width       = (uint16_t)inputWidth,
        .buffer      = filePathBuffer,
        .bufferSize  = sizeof(filePathBuffer),
        .cursorColor = TERMINAL_COLOR_BLACK,
        .cursorPos   = &cursorPos
      });

    // Path input & border
    tuiDrawBox(&mainFrame, (TuiBox)
      {
        .topLeft     = inputBoxTopLeft,
        .bottomRight = inputBoxBottomRight,
        .color       = TERMINAL_COLOR_BLACK,
        .boxType     = type
      });

    tuiDrawTextCentered(&mainFrame, (TuiTextCentered)
      {
        .text     = "Image File Path",
        .bgColor  = TERMINAL_COLOR_TRANSPARENT,
        .fgColor  = TERMINAL_COLOR_BLACK,
        .maxLen   = 24,
        .position = { .x = inputLeft - 1.0f, .y = inputTop - 2.0f },
        .width    = inputWidth
      });

    // Display button (note: avoid submitting on KEY_ENTER if you want multiline editing in the input)
    bool search = tuiDrawButton(&mainFrame, (TuiButton)
      {
        .topLeft     = btnTopLeft,
        .bottomRight = btnBottomRight,
        .fillColor   = TERMINAL_COLOR_BROWN,
        .text        = "Display",
        .maxLen      = 8,
        .borderType  = type,
        .accentColor = TERMINAL_COLOR_WHITE
      });

    if (search)
    {
      trimWhitespaceInPlace(filePathBuffer);
      size_t pathLen = strlen(filePathBuffer);
      if (cursorPos > pathLen) cursorPos = pathLen;

      if (pathLen == 0)
      {
        viewerError = VIEWER_ERR_EMPTY_PATH;
      }
      else if (!justFileExists(filePathBuffer))
      {
        if (image.pixels != NULL)
        {
          terminalUnloadImage(&image);
          image.pixels = NULL;
        }
        viewerError = VIEWER_ERR_FILE_NOT_FOUND;
      }
      else
      {
        TerminalImage loaded = {0};
        if (terminalLoadImageFromFile(&loaded, filePathBuffer))
        {
          if (image.pixels != NULL)
          {
            terminalUnloadImage(&image);
          }
          image       = loaded;
          viewerError = VIEWER_ERR_NONE;
        }
        else
        {
          if (image.pixels != NULL)
          {
            terminalUnloadImage(&image);
            image.pixels = NULL;
          }
          viewerError = VIEWER_ERR_LOAD_FAILED;
        }
      }
    }

    frameRender(&mainFrame);
    DELAY_15_FPS;
  }

  if (image.pixels != NULL)
  {
    terminalUnloadImage(&image);
  }
  frameDestroy(&mainFrame);
  terminalShutdown();
  return 0;
}
