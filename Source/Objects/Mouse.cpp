///////////////////////////////////////////////////////////////////////////////
// Mouse.cpp
// ============
// Creates a 3D render of a computer mouse using a sphere for the body
// and a cylinder for the scroll wheel.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Mouse.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 MOUSE_COLOR(240.0f, 240.0f, 238.0f);
    const glm::vec3 SCROLL_WHEEL_COLOR(28.0f, 28.0f, 30.0f);

    // constant for objects that aren't rotated
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // mouse body
    const glm::vec3 BODY_SCALE(1.3f, 0.9f, 2.0f);
    const glm::vec3 BODY_OFFSET(4.0f, 0.0f, 0.0f);

    // scroll wheel
    const glm::vec3 WHEEL_SCALE(0.25f, 0.2f, 0.35f);
    const glm::vec3 WHEEL_ROTATION(0.0f, 0.0f, 90.0f);
    const glm::vec3 WHEEL_OFFSET(4.1f, 0.7f, -0.9f);

}

Mouse::Mouse(glm::vec3 origin)
    : m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the mouse.
 ***********************************************************/
void Mouse::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    DrawBody(scene, meshes);
    DrawScrollWheel(scene, meshes);
}

/***********************************************************
 *  DrawBody()
 *
 *  Draws the mouse body as a sphere sunk halfway into the
 *  surface to hide the bottom half.
 ***********************************************************/
void Mouse::DrawBody(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(BODY_SCALE, NO_ROTATION, m_origin + BODY_OFFSET);
    scene.SetShaderColor(MOUSE_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);
    meshes.DrawSphereMesh();
}

/***********************************************************
 *  DrawScrollWheel()
 *
 *  Draws the scroll wheel as a cylinder on its side.
 ***********************************************************/
void Mouse::DrawScrollWheel(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(WHEEL_SCALE, WHEEL_ROTATION, m_origin + WHEEL_OFFSET);
    scene.SetShaderColor(SCROLL_WHEEL_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);
    meshes.DrawCylinderMesh();
}