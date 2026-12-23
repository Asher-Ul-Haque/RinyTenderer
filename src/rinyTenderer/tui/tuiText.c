#include <rinyTenderer/_structs.h>
#include <rinyTenderer/renderer/color.h>
#include <rinyTenderer/tui/tui.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/window.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

JUST_API void tuiDrawText(TerminalFrame* FRAME, TuiText TEXT_DESC)
{
  JUST_ASSERT_DEBUG(FRAME != NULL);
  JUST_ASSERT_DEBUG(TEXT_DESC.text != NULL);

  float startX = TEXT_DESC.position.x;
  float curX   = startX;
  float curY   = TEXT_DESC.position.y;
  float curZ   = TEXT_DESC.position.z;

  size_t length = strnlen(TEXT_DESC.text, TEXT_DESC.maxLen);
  for (size_t i = 0; i < length; ++i)
  {
    if (TEXT_DESC.text[i] == '\n')
    {
      curX = startX;
      curY += 2.0f;
      continue;
    }

    // - - - Auto-wrap if width is constrained and we've reached the boundary
    if (TEXT_DESC.width > 0 && (curX - startX) >= (float)TEXT_DESC.width)
    {
      curX = startX;
      curY += 2.0f;
    }

    char cStr[2] = { TEXT_DESC.text[i], '\0' };
    frameSetChar(
      FRAME, 
      (FramePos) 
      {
        .x = curX,
        .y = curY,
        .z = curZ
      }, 
      cStr, 
      TEXT_DESC.fgColor, 
      TEXT_DESC.bgColor);
    curX += 1.0f;
  }
}

JUST_API void tuiDrawTextCentered(TerminalFrame* FRAME, TuiTextCentered TEXT_DESC)
{
  JUST_ASSERT_DEBUG(FRAME != NULL);
  JUST_ASSERT_DEBUG(TEXT_DESC.text != NULL);

  size_t length = strnlen(TEXT_DESC.text, TEXT_DESC.maxLen);
  size_t index  = 0;
  while (index < length && TEXT_DESC.text[index] != '\n') index++;

  float offsetX = 0.0f;
  if (TEXT_DESC.width > index)
  {
    offsetX = (float)((TEXT_DESC.width - index) / 2.0f);
  }

  FramePos centeredPos = 
    {
      .x = TEXT_DESC.position.x + offsetX,
      .y = TEXT_DESC.position.y,
      .z = TEXT_DESC.position.z
    };
  tuiDrawText(
    FRAME, 
    (TuiText)
    {
      .text     = TEXT_DESC.text,
      .maxLen   = TEXT_DESC.maxLen,
      .width    = TEXT_DESC.width,
      .position = centeredPos,
      .bgColor  = TEXT_DESC.bgColor,
      .fgColor  = TEXT_DESC.fgColor
    });
}

static size_t tuiCountLinesWithInsert(
  const char* BUFFER,
  size_t      LEN,
  size_t      WRAP_WIDTH,
  size_t      INSERT_INDEX,
  char        INSERT_CHAR)
{
  if (WRAP_WIDTH == 0) WRAP_WIDTH = 1;
  if (INSERT_INDEX > LEN) INSERT_INDEX = LEN;

  size_t lines = 1;
  size_t col   = 0;
  size_t total = LEN + 1;

  for (size_t pos = 0; pos < total; ++pos)
  {
    char c;
    if (pos < INSERT_INDEX)
    {
      c = BUFFER[pos];
    }
    else if (pos == INSERT_INDEX)
    {
      c = INSERT_CHAR;
    }
    else
    {
      c = BUFFER[pos - 1];
    }

    if (c == '\n')
    {
      lines++;
      col = 0;
    }
    else
    {
      col++;
      if (col >= WRAP_WIDTH)
      {
        lines++;
        col = 0;
      }
    }
  }

  return lines;
}

static void tuiClampCursor(size_t* cursorPos, size_t currLen, size_t maxChars)
{
  if (cursorPos == NULL) return;
  if (currLen > maxChars) currLen = maxChars;
  if (*cursorPos > currLen) *cursorPos = currLen;
}

static FramePos tuiClampCursorDrawPos(FramePos pos, FramePos topLeft, FramePos bottomRight)
{
  if (pos.x < topLeft.x)     pos.x = topLeft.x;
  if (pos.x > bottomRight.x) pos.x = bottomRight.x;
  if (pos.y < topLeft.y)     pos.y = topLeft.y;
  if (pos.y > bottomRight.y) pos.y = bottomRight.y;
  return pos;
}

static bool tuiIsWordSeparator(char c)
{
  return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static size_t tuiFindPrevWordBoundary(const char* buf, size_t pos)
{
  if (pos == 0) return 0;
  size_t i = pos;
  while (i > 0 && tuiIsWordSeparator(buf[i - 1])) i--;
  while (i > 0 && !tuiIsWordSeparator(buf[i - 1])) i--;
  return i;
}

static size_t tuiFindNextWordBoundary(const char* buf, size_t len, size_t pos)
{
  if (pos >= len) return len;
  size_t i = pos;
  while (i < len && !tuiIsWordSeparator(buf[i])) i++;
  while (i < len && tuiIsWordSeparator(buf[i])) i++;
  return i;
}

static size_t tuiFindLineStart(const char* buf, size_t pos)
{
  size_t i = pos;
  while (i > 0 && buf[i - 1] != '\n') i--;
  return i;
}

static size_t tuiFindLineEnd(const char* buf, size_t len, size_t pos)
{
  size_t i = pos;
  while (i < len && buf[i] != '\n') i++;
  return i;
}

static bool tuiIsShiftDown(void)
{
  return terminalIsKeyDown(KEY_LEFT_SHIFT) || terminalIsKeyDown(KEY_RIGHT_SHIFT);
}

JUST_API bool tuiDrawTextInput(TerminalFrame* FRAME, TuiTextInput TEXT_INPUT)
{
  JUST_ASSERT_DEBUG(FRAME != NULL);
  JUST_ASSERT_DEBUG(TEXT_INPUT.buffer != NULL);
  JUST_ASSERT_DEBUG(TEXT_INPUT.bufferSize > 0);

  // - - - Snap Y to even sub-pixel cell row boundary
  int       cellY   = (int) TEXT_INPUT.topLeft.y / 2;
  FramePos  topLeft = 
    {
      .x = TEXT_INPUT.topLeft.x,
      .y = (float)(cellY * 2),
      .z = TEXT_INPUT.topLeft.z
    };
  cellY                 = (int) TEXT_INPUT.bottomRight.y / 2;
  FramePos bottomRight  = 
    {
      .x = TEXT_INPUT.bottomRight.x,
      .y = (float)(cellY * 2),
      .z = TEXT_INPUT.bottomRight.z
    };

  uint16_t wrapWidth = TEXT_INPUT.width;
  if (wrapWidth == 0 && bottomRight.x > topLeft.x)
  {
    wrapWidth = (uint16_t)(bottomRight.x - topLeft.x + 1);
  }
  if (wrapWidth == 0) wrapWidth = 1;

  // - - - Clear input background area
  uint16_t startX = (topLeft.x > 0) ? (uint16_t)(topLeft.x - 1) : 0;
  int      startY = (int)topLeft.y - 2;
  if (startY < 0) startY = 0;

  for (uint16_t x = startX; x <= bottomRight.x + 1; ++x)
  {
    for (int y = startY; y <= (int)bottomRight.y; y += 2)
    {
      frameSetChar(
        FRAME,
        (FramePos){ .x = (float)x, .y = (float)y, .z = topLeft.z },
        " ",
        TERMINAL_COLOR_TRANSPARENT,
        TEXT_INPUT.bgColor);
    }
  }

  // - - - Ensure buffer is bounded and clamp cursorPos
  size_t maxChars = TEXT_INPUT.bufferSize - 1;
  size_t currLen  = strnlen(TEXT_INPUT.buffer, maxChars);
  TEXT_INPUT.buffer[currLen] = '\0';

  size_t localCursor = currLen;
  size_t* cursorPos  = (TEXT_INPUT.cursorPos != NULL) ? TEXT_INPUT.cursorPos : &localCursor;
  tuiClampCursor(cursorPos, currLen, maxChars);

  // - - - Focus Management + Click-to-Position Cursor
  static char*  focusedInputBuffer  = NULL;

  if (terminalIsMouseButtonDown(MOUSE_BUTTON_LEFT))
  {
    TerminalPos mousePos      = terminalGetMousePos();
    FramePos    mouseFramePos = tuiMapMouseToFrame(FRAME, mousePos);

    if (tuiIsPointInBounds(mouseFramePos, topLeft, bottomRight))
    {
      focusedInputBuffer = TEXT_INPUT.buffer;

      int clickCol = (int)(mouseFramePos.x - topLeft.x);
      int clickRow = (int)((mouseFramePos.y - topLeft.y) / 2.0f);
      if (clickCol < 0) clickCol = 0;
      if (clickRow < 0) clickRow = 0;

      // - - - Walk buffer respecting explicit '\n' and wrapped lines to find nearest index
      size_t line       = 0;
      size_t col        = 0;
      size_t idx        = 0;
      size_t bestIdx    = 0;
      bool   foundOnRow = false;

      while (idx < currLen)
      {
        if (line == (size_t)clickRow && col >= (size_t)clickCol)
        {
          bestIdx     = idx;
          foundOnRow  = true;
          break;
        }

        if (TEXT_INPUT.buffer[idx] == '\n')
        {
          if (line == (size_t)clickRow)
          {
            bestIdx     = idx;
            foundOnRow  = true;
            break;
          }
          line++;
          col = 0;
          idx++;
          continue;
        }

        col++;
        if (col >= (size_t)wrapWidth)
        {
          if (line == (size_t)clickRow && (size_t)clickCol >= (size_t)wrapWidth)
          {
            bestIdx     = idx + 1;
            foundOnRow  = true;
            break;
          }
          line++;
          col = 0;
        }
        idx++;
      }

      if (!foundOnRow) bestIdx = currLen;
      *cursorPos   = bestIdx;
      tuiClampCursor(cursorPos, currLen, maxChars);
    }
    else if (focusedInputBuffer == TEXT_INPUT.buffer)
    {
      focusedInputBuffer = NULL;
    }
  }

  bool    isFocused = (focusedInputBuffer == TEXT_INPUT.buffer);
  bool    modified  = false;
  size_t  typedLen  = 0;
  float   boxHeight = bottomRight.y - topLeft.y;
  size_t  maxLines  = (boxHeight >= 0.0f) ? ((size_t)(boxHeight / 2.0f) + 1) : 1;
  if (maxLines == 0) maxLines = 1;

  // - - - Handle Keyboard input if focused
  if (isFocused)
  {
    typedLen              = terminalGetTextLength();
    const char* typedText = terminalGetText();
    bool        shiftDown = tuiIsShiftDown();

    // - - - Home / End (start / end of current line)
    if (terminalIsKeyDown(KEY_HOME))
    {
      *cursorPos = tuiFindLineStart(TEXT_INPUT.buffer, *cursorPos);
    }
    if (terminalIsKeyDown(KEY_END))
    {
      *cursorPos = tuiFindLineEnd(TEXT_INPUT.buffer, currLen, *cursorPos);
    }

    // - - - Arrow keys (Left / Right, with optional Shift word-jump)
    if (terminalIsKeyDown(KEY_LEFT))
    {
      if (shiftDown)
      {
        *cursorPos = tuiFindPrevWordBoundary(TEXT_INPUT.buffer, *cursorPos);
      }
      else if (*cursorPos > 0)
      {
        (*cursorPos)--;
      }
    }
    if (terminalIsKeyDown(KEY_RIGHT))
    {
      if (shiftDown)
      {
        *cursorPos = tuiFindNextWordBoundary(TEXT_INPUT.buffer, currLen, *cursorPos);
      }
      else if (*cursorPos < currLen)
      {
        (*cursorPos)++;
      }
    }
    tuiClampCursor(cursorPos, currLen, maxChars);

    // - - - Backspace: remove character immediately before cursor
    if (terminalIsKeyDown(KEY_BACKSPACE) && *cursorPos > 0 && currLen > 0)
    {
      memmove(&TEXT_INPUT.buffer[*cursorPos - 1],
              &TEXT_INPUT.buffer[*cursorPos],
              currLen - *cursorPos + 1);
      (*cursorPos)--;
      currLen--;
      TEXT_INPUT.buffer[currLen] = '\0';
      modified = true;
    }

    // - - - Delete: remove character at cursor
    if (terminalIsKeyDown(KEY_DELETE) && *cursorPos < currLen && currLen > 0)
    {
      memmove(&TEXT_INPUT.buffer[*cursorPos],
              &TEXT_INPUT.buffer[*cursorPos + 1],
              currLen - *cursorPos);
      currLen--;
      TEXT_INPUT.buffer[currLen] = '\0';
      modified = true;
    }

    // - - - Enter: insert newline only within box height and buffer capacity
    if (terminalIsKeyDown(KEY_ENTER) && currLen < maxChars)
    {
      tuiClampCursor(cursorPos, currLen, maxChars);
      size_t projectedLines = tuiCountLinesWithInsert(
        TEXT_INPUT.buffer,
        currLen,
        (size_t)wrapWidth,
        *cursorPos,
        '\n');

      if (projectedLines <= maxLines)
      {
        memmove(&TEXT_INPUT.buffer[*cursorPos + 1],
                &TEXT_INPUT.buffer[*cursorPos],
                currLen - *cursorPos + 1);
        TEXT_INPUT.buffer[*cursorPos] = '\n';
        (*cursorPos)++;
        currLen++;
        TEXT_INPUT.buffer[currLen] = '\0';
        modified = true;
      }
      tuiClampCursor(cursorPos, currLen, maxChars);
    }

    // - - - Typed characters: insert at cursorPos (also guarding embedded '\n')
    if (typedLen > 0 && typedText != NULL)
    {
      for (size_t i = 0; i < typedLen && currLen < maxChars; ++i)
      {
        char c = typedText[i];
        if (c == '\r') continue;

        tuiClampCursor(cursorPos, currLen, maxChars);

        if (c == '\n')
        {
          size_t projectedLines = tuiCountLinesWithInsert(
            TEXT_INPUT.buffer,
            currLen,
            (size_t)wrapWidth,
            *cursorPos,
            '\n');
          if (projectedLines > maxLines) continue;
        }

        memmove(&TEXT_INPUT.buffer[*cursorPos + 1],
                &TEXT_INPUT.buffer[*cursorPos],
                currLen - *cursorPos + 1);
        TEXT_INPUT.buffer[*cursorPos] = c;
        (*cursorPos)++;
        currLen++;
        TEXT_INPUT.buffer[currLen] = '\0';
        modified = true;
      }
    }
  }

  tuiClampCursor(cursorPos, currLen, maxChars);

  // - - - Render text buffer
  tuiDrawText(FRAME, (TuiText)
    {
      .position = topLeft,
      .text     = TEXT_INPUT.buffer,
      .maxLen   = TEXT_INPUT.bufferSize,
      .width    = wrapWidth,
      .fgColor  = TEXT_INPUT.fgColor,
      .bgColor  = TEXT_INPUT.bgColor
    });

  // - - - Render Cursor accounting for '\n', wrapping, and box bounds
  if (isFocused)
  {
    size_t lineIdx = 0;
    size_t colIdx  = 0;
    for (size_t i = 0; i < *cursorPos; ++i)
    {
      if (TEXT_INPUT.buffer[i] == '\n')
      {
        lineIdx++;
        colIdx = 0;
      }
      else
      {
        colIdx++;
        if (colIdx >= (size_t)wrapWidth)
        {
          lineIdx++;
          colIdx = 0;
        }
      }
    }

    size_t maxCols = (bottomRight.x >= topLeft.x)
      ? (size_t)(bottomRight.x - topLeft.x)
      : 0;
    if (colIdx > maxCols) colIdx = maxCols;

    FramePos cursorDrawPos = tuiClampCursorDrawPos(
      (FramePos)
      {
        .x = topLeft.x + (float)colIdx,
        .y = topLeft.y + (float)(lineIdx * 2),
        .z = topLeft.z
      },
      topLeft,
      bottomRight);

      frameSetChar(FRAME, cursorDrawPos, "█", TEXT_INPUT.cursorColor, TEXT_INPUT.bgColor);
  }

  return modified;
}
