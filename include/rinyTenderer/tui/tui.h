#pragma once

#include <justLibrary.h>
#include <rinyTenderer/_structs.h>
#include <rinyTenderer/tui/widgets.h>


// - - - TUI Box & Panel Drawing - - -

/**
 * @brief : Draw an unfilled box (use this for borders)
 * @param FRAME : Pointer to the frame to draw  in
 * @param BOX_DESC : The description of the box to draw 
 */
JUST_API void tuiDrawBox(TerminalFrame* FRAME, TuiBox BOX_DESC);

/**
 * @brief : Draw a filled box (use this for some reason)
 * @param FRAME : Pointer to the frame to draw in
 * @param BOX_DESC : The description of the rect to draw
 */
JUST_API void tuiDrawRect(TerminalFrame* FRAME, TuiRect RECT_DESC);


// - - - TUI Text & Label Rendering - - -

/**
 * @brief : Draws some text
 * @param FRAME : Pointer to the frame to draw in
 * @param TEXT_DESC : The description of the text to draw
 */
JUST_API void tuiDrawText(TerminalFrame* FRAME, TuiText TEXT_DESC);

/**
 * @brief : Draws some text exacty centered
 * @param FRAME : Pointer to the frame to draw in
 * @param TEXT_DESC : The description of the text to draw
 */
JUST_API void tuiDrawTextCentered(TerminalFrame* FRAME, TuiTextCentered TEXT_DESC);


/**
 * @brief : Accepts some keyboard input
 * @param FRAME : Pointer to the frame to draw in
 * @param TEXT_DESC : The description of the text input
 * @return : Whether something was drawn
 */
JUST_API bool tuiDrawTextInput(TerminalFrame* FRAME, TuiTextInput TEXT_INPUT);


// - - - Image - - -

/**
 * @brief : Draws an image (.png, .jpeg etc)
 * @param FRAME : Pointer to the frame to draw in
 * @param IMAGE_DESC : The description of the image
*/
JUST_API void tuiDrawImage(TerminalFrame* FRAME, TuiImage IMAGE_DESC);


// - - - TUI Widgets & Meters - - -

/**
 * @brief : draws a progress bar
 * @param FRAME : Pointer to the frame to draw in
 * @param PROGRESS_DESC : description of the progress bar
 */
JUST_API void tuiDrawProgressBar(TerminalFrame* FRAME, TuiProgressBar PROGRESS_DESC);

/**
 * @brief : Draws a clickable button
 * @param FRAME : Pointer to the frame to draw in
 * @param BUTTON_DESC : description of the button
 * @return : true if the button was clicked
 */
JUST_API bool tuiDrawButton(TerminalFrame* FRAME, const TuiButton BUTTON_DESC);

/**
 * @brief : Draws a checkbox
 * @param FRAME : Pointer to the frame to draw in
 * @param CHECK_DESC : description of the button
 * @return : true if toggled, false otherwise
 */
JUST_API bool tuiDrawCheckbox(TerminalFrame* FRAME, const TuiCheckbox CHECK_DESC);

/**
 * @brief : Draws an interatcable slider
 * @param FRAME : Pointer to the frame to draw in
 * @param DESC : The description of the slider
 */
JUST_API void tuiDrawSlider(TerminalFrame* FRAME, const TuiSlider DESC);

/**
 * @brief : Tells whether a point is in bounds
 * @param POINT : The point to check
 * @param TOP_LEFT : The top left of bounding box
 * @param BOTTOM_RIGHT : The bottom right of bounding box
 * @return : true if in bounds
 */
JUST_API static inline bool tuiIsPointInBounds(FramePos POINT, FramePos TOP_LEFT, FramePos BOTTOM_RIGHT)
{
  return (POINT.x >= TOP_LEFT.x && POINT.x <= BOTTOM_RIGHT.x &&
          POINT.y >= TOP_LEFT.y && POINT.y <= BOTTOM_RIGHT.y);
}

/**
 * @brief : Maps mouse position to frame position
 * @param FRAME : The frame to map in
 * @param MOUSE_POS : The mouse pos
 * @return : the mouse pos in frame pos
 */
JUST_API static inline FramePos tuiMapMouseToFrame(const TerminalFrame* FRAME, TerminalPos MOUSE_POS)
{
  // - - - Mouse coordinates are 1-indexed terminal cells. Frame coordinates are 0-indexed horizontally and use two sub-pixels per terminal cell vertically.
  float relX = (MOUSE_POS.x - FRAME->position.x - 1.0f);
  float relY = (MOUSE_POS.y - FRAME->position.y - 1.0f) * 2.0f;

  return (FramePos)
  {
    .x = relX,
    .y = relY,
    .z = 0.0f
  };
}
