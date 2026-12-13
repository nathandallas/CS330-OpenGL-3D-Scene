///////////////////////////////////////////////////////////////////////////////
// Keyboard.cpp
// ============
// Creates a 3D render of a mechanical keyboard using boxes for the case and
// 61 keycaps sitting on top of it.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Keyboard.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 CASE_COLOR(240.0f, 240.0f, 238.0f);
    const glm::vec3 KEY_COLOR(248.0f, 248.0f, 248.0f);

    // constant for objects that aren't rotated
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // keyboard grid
    const float KEY_PITCH = 0.9f; // distance between key centers
    const float KEY_GAP = 0.1f;   // space between keycaps
    const int ROW_COUNT = 5;
    const float ROW_UNITS = 15.0f;
    const float KEY_AREA_WIDTH = ROW_UNITS * KEY_PITCH;
    const float KEY_AREA_DEPTH = ROW_COUNT * KEY_PITCH;

    // case
    const float BEZEL = 0.2f;
    const float CASE_HEIGHT = 1.0f;
    const glm::vec3 CASE_SCALE(KEY_AREA_WIDTH + 2.0f * BEZEL, CASE_HEIGHT, KEY_AREA_DEPTH + 2.0f * BEZEL);
    const glm::vec3 CASE_OFFSET(0.0f, CASE_HEIGHT / 2.0f, 0.0f);

    // keycaps
    const float KEY_HEIGHT = 0.5f;
    const float KEY_CENTER_Y = CASE_HEIGHT + KEY_HEIGHT / 2.0f;

    // keyboard layout with key widths in units for each row
    // left to right, top to bottom
    const float FIRST_ROW[] = {
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // Esc, 1 - 6
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,       // 7 - 0, -, =
        2.0f                                      // Backspace
    };
    const float SECOND_ROW[] = {
        1.5f,                                                 // Tab
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // Q - O
        1.0f, 1.0f, 1.0f,                                     // P, [, ]
        1.5f                                                  // Backslash
    };
    const float THIRD_ROW[] = {
        1.75f,                                                // Caps Lock
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // A - L
        1.0f, 1.0f,                                           // ;, '
        2.25f                                                 // Enter
    };
    const float FOURTH_ROW[] = {
        2.25f,                                                // Left Shift
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // Z - .
        1.0f,                                                 // /
        2.75f                                                 // Right Shift
    };
    const float FIFTH_ROW[] = {
        1.25f, 1.25f, 1.25f, // Ctrl, Win, Alt
        6.25f,               // Space
        1.25f, 1.25f, 1.25f, // Alt, Menu, Ctrl
        1.25f                // Fn
    };

    struct KeyRow
    {
        const float *widths;
        int count;
    };

    const KeyRow KEY_ROWS[ROW_COUNT] = {
        {FIRST_ROW, sizeof(FIRST_ROW) / sizeof(float)},
        {SECOND_ROW, sizeof(SECOND_ROW) / sizeof(float)},
        {THIRD_ROW, sizeof(THIRD_ROW) / sizeof(float)},
        {FOURTH_ROW, sizeof(FOURTH_ROW) / sizeof(float)},
        {FIFTH_ROW, sizeof(FIFTH_ROW) / sizeof(float)}};
}

Keyboard::Keyboard(glm::vec3 origin)
    : m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the case and keys.
 ***********************************************************/
void Keyboard::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    DrawCase(scene, meshes);
    DrawKeys(scene, meshes);
}

void Keyboard::DrawCase(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(CASE_SCALE, NO_ROTATION, m_origin + CASE_OFFSET);
    scene.SetShaderColor(CASE_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);
    meshes.DrawBoxMesh();
}

/***********************************************************
 *  DrawKeys()
 *
 *  Draws the keyboard and keys.
 ***********************************************************/
void Keyboard::DrawKeys(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderColor(KEY_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);

    for (int row = 0; row < ROW_COUNT; row++)
    {
        float rowZ = -KEY_AREA_DEPTH / 2.0f + (row + 0.5f) * KEY_PITCH;
        float slotLeftX = -KEY_AREA_WIDTH / 2.0f;

        for (int key = 0; key < KEY_ROWS[row].count; key++)
        {
            float slotWidth = KEY_ROWS[row].widths[key] * KEY_PITCH;
            float keyX = slotLeftX + slotWidth / 2.0f;
            float capWidth = slotWidth - KEY_GAP;
            float capDepth = KEY_PITCH - KEY_GAP;

            scene.SetTransformations(
                glm::vec3(capWidth, KEY_HEIGHT, capDepth),
                NO_ROTATION,
                m_origin + glm::vec3(keyX, KEY_CENTER_Y, rowZ));
            meshes.DrawBoxMesh();

            slotLeftX += slotWidth;
        }
    }
}
