#pragma once
#include "rinyTenderer/_structs.h"
#include <rinyTenderer/renderer/frame.h>
#include <stdint.h>

/**
 * @brief : Draws a line in the buffer
 * @param FRAME : Which frame to draw in
 * @param START_POS : The line start pos
 * @param END_POS : The line end pos
 * @param PIXEL_TEMPLATE : Pixels this line would be made of
 */
JUST_API void frameLine(
  TerminalFrame*    FRAME, 
  FramePos          START_POS, 
  FramePos          END_POS, 
  RGBAcolor         START_COLOR,
  RGBAcolor         END_COLOR);

/**
 * @brief : Draws a triangle in the buffer
 * @param FRAME : Which frame to draw in 
 * @param POINT_A : Vertex A of triangle
 * @param POINT_B : Vertex B of triangle
 * @param POINT_C : Vertex C of triangle
 * @parma PIXEL_TEMPLATE : Pixels this triangle would be made of
 */
JUST_API void frameTriangle(
  TerminalFrame*    FRAME, 
  FramePos          POINT_A, 
  FramePos          POINT_B, 
  FramePos          POINT_C, 
  RGBAcolor         COLORS[3]);

/**
 * @brief : Draws a triangle in the buffer, with a texture
 * @param FRAME : Which frame to draw in 
 * @param POINT_A : Vertex A of triangle
 * @param POINT_B : Vertex B of triangle
 * @param POINT_C : Vertex C of triangle
 * @param PIXEL_TEMPLATE : Pixels this triangle would be made of
 * @param COLORS : The color for each point
 * @param UV_: The UV coords for each point
 * @param TEXTURE : Pointer to the texture 
 */
JUST_API void frameTriangleTextured(
  TerminalFrame*        FRAME, 
  FramePos              POINT_A, 
  FramePos              POINT_B, 
  FramePos              POINT_C, 
  RGBAcolor             COLORS[3],
  vec2s                 UV_A,
  vec2s                 UV_B,
  vec2s                 UV_C,
  const TerminalImage*  TEXTURE);
