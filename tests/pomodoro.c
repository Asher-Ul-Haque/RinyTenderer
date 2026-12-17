#include <bits/time.h>
#include <rinyTenderer/_structs.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/window.h>
#include <rinyTenderer/tui/tui.h>
#include <rinyTenderer/renderer/color.h>
#include <time.h>

typedef enum PomodoroPhase
{
  PHASE_WORK = 0,
  PHASE_BREAK
} PomodorPhase;

static double nowSeconds(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

int main(void)
{
  terminalInit();

  TerminalFrame mainFrame;
  frameCreateRelative(&mainFrame,
      (TerminalPosRel)  {.x = 0.05f, .y = 0.05f },
      (TerminalSizeRel) {.x = 0.90f, .y = 0.90f});

  struct timespec frameDelay = {.tv_sec = 0, .tv_nsec = 16666666L};

  bool running = true;
  while (running)
  {
    frameClear(&mainFrame, TERMINAL_COLOR_EMERALD);

    float workMinutes   = 25.0f;
    float breakMinutes  = 5.0f;
    bool  autoStart     = true;
    bool  isRunning     = false;
    bool  isPaused      = false;

    PomodorPhase  phase             = PHASE_WORK;
    float         totalSeconds      = 25.0f * 60.0f;
    float         remainingSeconds  = 25.0f * 60.0f;

    double lastTime   = nowSeconds();
    bool   runningApp = true;

    while (runningApp)
    {
      if (terminalIsKeyDown(KEY_Q)) running = false;
      terminalPollInput();

      double currentTime  = nowSeconds();
      float  dt           = (float)(currentTime - lastTime);

      lastTime = currentTime;

      if (dt < 0.0f)  dt = 0.0f;
      if (dt > 0.25f) dt = 0.25f;

      if (isRunning && !isPaused)
      {
        remainingSeconds -= dt;
        if (remainingSeconds <= 0.0f)
        {
          if (autoStart)
          {
            phase             = (phase == PHASE_WORK) ? PHASE_BREAK : PHASE_WORK;
            totalSeconds      = ((phase == PHASE_WORK) ? workMinutes : breakMinutes);
            remainingSeconds  = totalSeconds;
          }
          else
          {
            isRunning         = false;
            isPaused          = false;
            phase             = PHASE_WORK;
            totalSeconds      = workMinutes * 60.0f;
            remainingSeconds  = totalSeconds;
          }
        }
      }

      frameClear(&mainFrame, TERMINAL_COLOR_BLACK);

      // - - - Outer compact border (46 x 22 sub-pixels)
      tuiDrawRect(&mainFrame, (TuiRect)
        {
          .topLeft      = { .x = 0.0f,  .y = 0.0f,  .z = 20.0f },
          .bottomRight  = { .x = 46.0f, .y = 22.0f, .z = 20.0f },
          .fillColor    = TERMINAL_COLOR_WHITE
        });

      const char* title = isRunning 
        ? (phase == PHASE_WORK ? "POMODORO - WORK" : "POMODORO - BREAK")
        : "POMODORO - SETUP";
      tuiDrawText(&mainFrame, (TuiText)
        {
          .position = { .x = 2.0f, .y = 2.0f, .z = 5.0f },
          .text     = title,
          .maxLen   = strlen(title),
          .width    = 40,
          .bgColor  = TERMINAL_COLOR_BLACK,
          .fgColor  = isRunning && phase == PHASE_BREAK ? TERMINAL_COLOR_GREEN : TERMINAL_COLOR_CYAN
        });

      if (!isRunning)
      {
        // - - - Work length slider
        char workBuf[32];
        snprintf(workBuf, sizeof(workBuf), "Work: %.0f min", workMinutes);
        tuiDrawText(&mainFrame, (TuiText)
          {
            .position = { .x = 2.0f, .y = 4.0f, .z = 5.0f },
            .text     = workBuf,
            .maxLen   = strlen(workBuf),
            .width    = 20,
            .fgColor  = TERMINAL_COLOR_WHITE,
            .bgColor  = TERMINAL_COLOR_BLACK
          });

        tuiSlider(&mainFrame, (TuiSlider)
          {
            .position     = { .x = 2.0f, .y = 6.0f, .z = 10.0f },
            .length       = 28,
            .minValue     = 5.0f, 
            .maxValue     = 60.0f, 
            .value        = &workMinutes,
            .orientation  = TUI_HORIZONTAL,
            .fillColor    = TERMINAL_COLOR_RED,
            .emptyColor   = TERMINAL_COLOR_DARK_GRAY,
            .accentColor  = TERMINAL_COLOR_WHITE,
            .label        = NULL,
            .maxLen       = 0,
            .showValue    = false
          });


        // - - - Break length slider
        char breakBuf[32];
        snprintf(breakBuf, sizeof(breakBuf), "Break: %.0f min", breakMinutes);
        tuiDrawText(&mainFrame, (TuiText)
          {
            .position = { .x = 2.0f, .y = 8.0f, .z = 5.0f },
            .text     = breakBuf,
            .maxLen   = strlen(breakBuf),
            .width    = 20,
            .fgColor  = TERMINAL_COLOR_WHITE,
            .bgColor  = TERMINAL_COLOR_BLACK
          });

        tuiSlider(&mainFrame, (TuiSlider)
          {
            .position     = { .x = 2.0f, .y = 10.0f, .z = 10.0f },
            .length       = 28,
            .minValue     = 1.0f,
            .maxValue     = 30.0f,
            .value        = &breakMinutes,
            .orientation  = TUI_HORIZONTAL,
            .fillColor    = TERMINAL_COLOR_GREEN,
            .emptyColor   = TERMINAL_COLOR_DARK_GRAY,
            .accentColor  = TERMINAL_COLOR_WHITE,
            .label        = NULL,
            .maxLen       = 0,
            .showValue    = false
          });


      }
    }


    frameRender(&mainFrame);
    nanosleep(&frameDelay, NULL);
  }

  frameDestroy(&mainFrame);
  terminalShutdown();
}
