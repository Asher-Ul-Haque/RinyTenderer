#include "justLibrary.h"
#include "rinyTenderer/_structs.h"
#include "rinyTenderer/renderer/primitiveGeometry.h"
#include "rinyTenderer/renderer/mesh.h"
#include "rinyTenderer/renderer/camera.h"
#include "rinyTenderer/tui/tui.h"
#include <rinyTenderer/window.h>
#include <rinyTenderer/renderer/frame.h>
#include <rinyTenderer/renderer/image.h>
#include <rinyTenderer/renderer/color.h>
#include <cglm/struct.h>
#include <math.h>
#include <time.h>

static void buildGrassBlockMesh(TerminalMesh* mesh, const TerminalImage* atlas)
{
    meshCreate(mesh, 24, 12);
    mesh->texture = atlas;

    float padU = (atlas && atlas->width  > 0) ? (0.5f / (float)atlas->width)  : 0.0f;
    float padV = (atlas && atlas->height > 0) ? (0.5f / (float)atlas->height) : 0.0f;

    RGBAcolor white = { 255, 255, 255, 255 };

    typedef struct {
        vec3s p[4];
        vec3s n;
        float u0, v0, u1, v1;
    } FaceSpec;

    const float s = 1.0f;

    float sideU0 = 0.0f + padU, sideU1 = 0.5f - padU;
    float sideV0 = 0.5f + padV, sideV1 = 1.0f - padV;

    float botU0  = 0.5f + padU, botU1  = 1.0f - padU;
    float botV0  = 0.5f + padV, botV1  = 1.0f - padV;

    float topU0  = 0.0f + padU, topU1  = 0.5f - padU;
    float topV0  = 0.0f + padV, topV1  = 0.5f - padV;

    FaceSpec faces[6] = {
        {
            .p  = { {{ -s, -s,  s }}, {{  s, -s,  s }}, {{  s,  s,  s }}, {{ -s,  s,  s }} },
            .n  = {{ 0.0f,  0.0f,  1.0f }},
            .u0 = sideU0, .v0 = sideV0, .u1 = sideU1, .v1 = sideV1
        },
        {
            .p  = { {{  s, -s, -s }}, {{ -s, -s, -s }}, {{ -s,  s, -s }}, {{  s,  s, -s }} },
            .n  = {{ 0.0f,  0.0f, -1.0f }},
            .u0 = sideU0, .v0 = sideV0, .u1 = sideU1, .v1 = sideV1
        },
        {
            .p  = { {{  s, -s,  s }}, {{  s, -s, -s }}, {{  s,  s, -s }}, {{  s,  s,  s }} },
            .n  = {{ 1.0f,  0.0f,  0.0f }},
            .u0 = sideU0, .v0 = sideV0, .u1 = sideU1, .v1 = sideV1
        },
        {
            .p  = { {{ -s, -s, -s }}, {{ -s, -s,  s }}, {{ -s,  s,  s }}, {{ -s,  s, -s }} },
            .n  = {{ -1.0f, 0.0f,  0.0f }},
            .u0 = sideU0, .v0 = sideV0, .u1 = sideU1, .v1 = sideV1
        },
        {
            .p  = { {{ -s,  s,  s }}, {{  s,  s,  s }}, {{  s,  s, -s }}, {{ -s,  s, -s }} },
            .n  = {{ 0.0f,  1.0f,  0.0f }},
            .u0 = topU0,  .v0 = topV0,  .u1 = topU1,  .v1 = topV1
        },
        {
            .p  = { {{ -s, -s, -s }}, {{  s, -s, -s }}, {{  s, -s,  s }}, {{ -s, -s,  s }} },
            .n  = {{ 0.0f, -1.0f, 0.0f }},
            .u0 = botU0,  .v0 = botV0,  .u1 = botU1,  .v1 = botV1
        }
    };

    vec2s faceUVs[4];
    for (int f = 0; f < 6; ++f)
    {
        uint16_t base = (uint16_t)(f * 4);
        const FaceSpec* fs = &faces[f];

        faceUVs[0] = (vec2s){{ fs->u0, fs->v1 }};
        faceUVs[1] = (vec2s){{ fs->u0, fs->v0 }};
        faceUVs[2] = (vec2s){{ fs->u1, fs->v0 }};
        faceUVs[3] = (vec2s){{ fs->u1, fs->v1 }};
    if (f < 4)
    {
        vec2s rot[4] = { faceUVs[3], faceUVs[0], faceUVs[1], faceUVs[2] };
        faceUVs[0] = rot[0];
        faceUVs[1] = rot[1];
        faceUVs[2] = rot[2];
        faceUVs[3] = rot[3];
    }
        for (int v = 0; v < 4; ++v)
        {
            mesh->vertices[base + v].position = fs->p[v];
            mesh->vertices[base + v].normal   = fs->n;
            mesh->vertices[base + v].color    = white;
            mesh->vertices[base + v].uv       = faceUVs[v];
        }

        uint16_t tBase = (uint16_t)(f * 2);
        mesh->triangles[tBase + 0] = (TerminalTriangle){{ base + 0, base + 1, base + 2 }};
        mesh->triangles[tBase + 1] = (TerminalTriangle){{ base + 0, base + 2, base + 3 }};
    }
}

int main(void)
{
    terminalInit();

    TerminalFrame mainFrame;
    frameCreateRelative(&mainFrame,
                        (TerminalPosRel){ .x = 0.00f, .y = 0.00f },
                        (TerminalSizeRel){ .x = 0.95f, .y = 0.95f });

    mainFrame.ambientColor          = (RGBAcolor){ 255, 255, 255, 255 };
    mainFrame.ambientIntensity      = 1.0f;
    mainFrame.directionalLightCount = 0;
    mainFrame.pointLightCount       = 0;

    mainFrame.camera.position  = (vec3s){{ 0.0f, 2.2f, 9.5f }};
    mainFrame.camera.target    = (vec3s){{ 0.0f, 0.0f, 0.0f }};
    mainFrame.camera.up        = (vec3s){{ 0.0f, 1.0f, 0.0f }};
    mainFrame.camera.fov       = 55.0f;
    mainFrame.camera.nearPlane = 0.1f;
    mainFrame.camera.farPlane  = 100.0f;
    uint16_t termW = terminalGetWidth();
    uint16_t termH = terminalGetHeight();

    float frameW = (mainFrame.size.x > 0.0f) ? mainFrame.size.x : (float)termW;
    float frameH = (mainFrame.size.y > 0.0f) ? (mainFrame.size.y * 2.0f) : ((float)termH * 2.0f);

    // Terminal character cells are ~2:1 tall-to-wide, so pixel-equivalent width is ~0.5x cell width.
    const float cellWidthToHeight = 1.0f;
    float pixelW = frameW * cellWidthToHeight;
    float pixelH = frameH;

    mainFrame.camera.aspectRatio = (pixelH > 0.0f) ? (pixelW / pixelH) : 1.0f;

    TerminalImage grassAtlas = { 0 };
    bool hasAtlas = justFileExists("grass_block.png") &&
                    terminalLoadImageFromFile(&grassAtlas, "grass_block.png");
    JUST_LOG_TRACE("Has atlas : %s", hasAtlas ? " true" : " false");

    TerminalMesh grassCube = { 0 };
    buildGrassBlockMesh(&grassCube, hasAtlas ? &grassAtlas : NULL);
    grassCube.transform.scale = (vec3s){{ 1.8f, 1.8f, 1.8f }};

    struct timespec frameDelay = { .tv_sec = 0, .tv_nsec = 16666666L };
    float yaw = 0.5f;
    bool wireframe = false;
    bool running = true;

    while (running)
    {
        terminalPollInput();
        if (terminalIsKeyDown(KEY_Q)) running = false;

        bool aDown = terminalIsKeyDown(KEY_A);
        if (aDown) wireframe = !wireframe;

        yaw += 0.02f;
        grassCube.transform.rotation = (vec3s){{ 0.45f, yaw, 0.2f }};

        frameClear(&mainFrame, 0);
        frameDrawMesh(&mainFrame, &grassCube, wireframe, SHADING_UNLIT);
        frameRender(&mainFrame);

        nanosleep(&frameDelay, NULL);
    }

    meshDestroy(&grassCube);
    if (hasAtlas) terminalUnloadImage(&grassAtlas);
    frameDestroy(&mainFrame);
    terminalShutdown();
    return 0;
}
