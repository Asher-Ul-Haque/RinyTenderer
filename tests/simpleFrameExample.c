#include <rinyTenderer/window.h>
#include <rinyTenderer/tui/tui.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/color.h>

int main(void)
{
  terminalInit();

  TerminalFrame mainFrame;
  frameCreateRelative(&mainFrame, TOP_LEFT_FRAME_POS, FULLSCREEN_FRAME_SIZE);

  bool running = true;
  while (running)
  {
    terminalPollInput();
    if (terminalIsKeyDown(KEY_Q)) running = false;

    frameClear(&mainFrame, TERMINAL_COLOR_ORANGE);
    frameRender(&mainFrame);

    DELAY_15_FPS;
  }

  frameDestroy(&mainFrame);
  terminalShutdown();
}
