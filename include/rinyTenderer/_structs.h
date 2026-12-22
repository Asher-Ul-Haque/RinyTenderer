/**
 * @file : structs.h
 * @brief : Stores common structs
*/
#pragma once
#include <rinyTenderer/window.h>
#include <cglm/types-struct.h>
#include <justLibrary.h>
#include <stdint.h>

/// @brief : The riny tenderer malloc tag
#define RINY_TENDERER_TAG "RINY_TENDERER"

/// @brief : A frame can store at max 5 lights
#define MAX_FRAME_LIGHTS 5

/// @brief : Pass this for the frame to occupy all the window
#define FULLSCREEN_FRAME_SIZE (TerminalSizeRel) { .x = 1.0f, .y = 1.0f }

/// @brief : Pass this for the frame to be at the top left of the window 
#define TOP_LEFT_FRAME_POS (TerminalPosRel) { .x = 0, .y = 0 } 

/// @brief : A cell stores at max 4 chars (helps with unicode) 
#define CELL_SIZE_CHARS 4

/// @brief : A frame position is just 3 float vector
typedef vec3s FramePos;

/// @brief : A direction is just 3 float vector
typedef vec3s FrameDir;

/// @brief : A rotation is just 3 float vector
typedef vec3s FrameRotation;

/// @brief : Just an index
typedef uint8_t TerminalLightIndex;

/// @brief : 8 bit color
typedef uint8_t TerminalColor;

/// @brief : Standard RGB 3 byte color
typedef struct rgbaColor
{
  uint8_t r;  ///< Red
  uint8_t g;  ///< Green
  uint8_t b;  ///< Blue
  uint8_t a;  ///< Alpha              
} RGBAcolor;

/// @brief : Directional and Point lights 
typedef struct terminalLight3D
{
  RGBAcolor color;     ///< The color the light emits
  float     intensity; ///< The intensity of this light

  union
  {
    FrameDir direction;  ///< Used if directional light
    FramePos position;   ///< Used if point light
  };
} TerminalLight;

/// @brief : An image
typedef struct terminalImage
{
  RGBAcolor* pixels; ///< - - - width * height, row-major, top-to-bottom
  uint16_t   width;  ///< How wide 
  uint16_t   height; ///< How high
} TerminalImage;

/// @brief : The vertex of a triangle in a mesh
typedef struct terminalVertex3D
{
  FramePos  position;  ///< 3D coordinates in model space (x, y, z)
  FrameDir  normal;    ///< Where is the normal                     
  RGBAcolor color;     ///< Base color/tint or vertex attribute
  vec2s     uv;        ///< Top-Left to match TerminalImage row-major top-to-bottom
} TerminalVertex;

/// @brief : A triangle is 3 indices to vertices
typedef struct terminalTriangle3D
{
  uint16_t indices[3];  ///< Indices to the terminal vertex
} TerminalTriangle;

/// @brief : A transformation 
typedef struct transform3D
{
  FramePos      position; ///< World positions (x, y, z)
  FrameRotation rotation; ///< Euler angles (pitch, yaw, roll in radians)
  FrameDir      scale;    ///< Scaling factors (x, y, x), default to (1, 1, 1)
} Transform3D;


/// @brief : how would you like to color mesh 
typedef enum terminalShadingMode
{
  SHADING_UNLIT = 0,  ///< I dont care about lights, just give the colors, I gave
  SHADING_FLAT,       ///< I want flat shading that interacts with light
  SHADING_SMOOTH,     ///< I want smooth shading, so that different pixels have different colors
  SHADING_COUNT       ///< DO NOT USE
} TerminalShadingMode;

/// @brief : A mesh is just vertices, colors and triangles and a singular transform
typedef struct terminalMesh3D
{
  TerminalVertex*       vertices;       ///< All the vertices
  size_t                vertexCount;    ///< How many vertices

  TerminalTriangle*     triangles;      ///< All the triangles
  size_t                triangleCount;  ///< How many triangles

  const TerminalImage*  texture;        ///< Optional single texture for the whole mesh (NULL = vertex color)
  Transform3D           transform;      ///< How to transform this mesh
} TerminalMesh;

/// @brief : A perspective camera
typedef struct terminalCamera3D
{
  FramePos position;     ///< Where the camera is
  FramePos target;       ///< Which way is it looking
  FrameDir up;           ///< Which way is up

  float fov;          ///< Field of view in degrees
  float nearPlane;    ///< Near plane for frustum culling
  float farPlane;     ///< Far plane for frustum culling

  float aspectRatio;  ///< Aspect ratio
} TerminalCamera;


/// @brief : Say a frame in a window, a window can have multiple frames
typedef struct terminalFrame
{
  // - - - Position and size
  TerminalPos     position;     ///< Where in the terminal
  TerminalSize    size;         ///< How big is the terminal, use this for operations
  float           widthRatio;   ///< Stored width multiplier for dynamic resizing
  TerminalPosRel  relPos;       ///< Stored relative position for dynamic repositioning

  // - - - Draw buffers
  char*           backChars;    ///< Back buffer characters (width * height * CELL_SIZE_CHARs)
  char*           frontChars;   ///< Front buffer chars for change detection
  TerminalColor*  backFg;       ///< Back buffer foreground colors
  TerminalColor*  frontFg;      ///< Front buffer foreground colors
  TerminalColor*  backBg;       ///< Back buffer foreground colors
  TerminalColor*  frontBg;      ///< Front buffer background colors
  uint16_t*       depthBuffer;  ///< Per-pixel depth values for depth testing

  TerminalCamera  camera; ///< The camera                                         

  /// - - - Lights
  RGBAcolor       ambientColor;                           ///< Global ambient color
  float           ambientIntensity;                       ///< Global ambient intensity multiplier
  TerminalLight   directionalLights[MAX_FRAME_LIGHTS];    ///< Fixed array of light sources
  TerminalLight   pointLights[MAX_FRAME_LIGHTS];          ///< Fixed array of light sources                                                                 
  uint8_t         directionalLightCount;                  ///< How many lights
  uint8_t         pointLightCount;                        ///< How many point lights                                                                        
} TerminalFrame;

