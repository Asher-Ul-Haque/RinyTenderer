#include "rinyTenderer/_structs.h"
#include <rinyTenderer/window.h>
#include <rinyTenderer/tui/tui.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/color.h>

int main(void)
{
  terminalInit();

  TerminalFrame mainFrame;
  frameCreateRelative(&mainFrame, TOP_LEFT_FRAME_POS, FULLSCREEN_FRAME_SIZE);

  bool        running = true;
  TuiBoxType  type    = TUI_BORDER_HEAVY;

  while (running)
  {
    terminalPollInput();
    if (terminalIsKeyDown(KEY_Q))     running = false;

    frameClear(&mainFrame, TERMINAL_COLOR_LIGHT_GRAY);
    tuiDrawBox(&mainFrame,
      (TuiBox)
      {
        .bottomRight = (FramePos) {.x = mainFrame.size.x - 1, .y = (mainFrame.size.y * 1 - 1) * 2},
        .topLeft     = (FramePos) {.x = 0, .y = 0},
        .color       = TERMINAL_COLOR_BLACK,
        .boxType     = type
      });

    tuiDrawTextCentered(&mainFrame, 
      (TuiTextCentered)
      {
        .text     = "Button Frame Example",
        .bgColor  = TERMINAL_COLOR_TRANSPARENT,
        .fgColor  = TERMINAL_COLOR_BLACK,
        .maxLen   = 32,
        .position = (FramePos) {.x = 0.0f, .y = 1.0f},
        .width    = mainFrame.size.x
      });

    bool clicked = tuiDrawButton(&mainFrame, (TuiButton)
      {
        .topLeft      = { .x = 4.0f, .y = 12.0f },
        .bottomRight  = { .x = 32.0f, .y = 16.0f},
        .maxLen       = 32,
        .text         = "CLICK TO CHANGE BORDER",
        .borderType   = TUI_BORDER_HEAVY,
        .accentColor  = TERMINAL_COLOR_CHARCOAL,
        .fillColor    = TERMINAL_COLOR_WHITE
      });
    if (clicked) type = (type + 1) % TUI_BORDER_NONE;

    frameRender(&mainFrame);

    DELAY_15_FPS;
  }

  frameDestroy(&mainFrame);
  terminalShutdown();
}
