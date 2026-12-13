///////////////////////////////////////////////////////////////////////////////
// Mousepad.cpp
// ============
// Creates a 3D render of a large mousepad using a box.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Mousepad.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 PAD_COLOR(28.0f, 28.0f, 30.0f);

    // constant for objects that aren't rotated
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // mousepad
    const glm::vec3 PAD_SCALE(26.0f, Mousepad::THICKNESS, 11.0f);
    const glm::vec3 PAD_OFFSET(0.0f, Mousepad::THICKNESS / 2.0f, 0.0f);
}

Mousepad::Mousepad(glm::vec3 origin)
    : m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the mousepad.
 ***********************************************************/
void Mousepad::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(PAD_SCALE, NO_ROTATION, m_origin + PAD_OFFSET);
    scene.SetShaderColor(PAD_COLOR);
    scene.SetShaderMaterial(FABRIC_MATERIAL);
    meshes.DrawBoxMesh();
}
