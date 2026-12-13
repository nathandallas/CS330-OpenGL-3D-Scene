///////////////////////////////////////////////////////////////////////////////
// Desk.cpp
// ============
// Creates a 3D render of a desk using boxes for the desk surface and legs.
// Serves as a Y origin for all other objects except for Room.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Desk.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 LEG_COLOR(40.0f, 40.0f, 40.0f);

    // constant for objects that aren't rotated
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // desktop
    const float TOP_THICKNESS = 2.0f;
    const glm::vec3 TOP_SCALE(40.0f, TOP_THICKNESS, 20.0f);
    const glm::vec3 TOP_POSITION(0.0f, Desk::TOP_Y - TOP_THICKNESS / 2.0f, 4.0f);

    // legs
    const float FLOOR_Y = -30.0f;
    const float LEG_WIDTH = 2.0f;
    const float LEG_HEIGHT = -TOP_THICKNESS - FLOOR_Y;
    const float LEG_CENTER_Y = FLOOR_Y + LEG_HEIGHT / 2.0f;
    const glm::vec3 LEG_SCALE(LEG_WIDTH, LEG_HEIGHT, LEG_WIDTH);

    const int LEG_COUNT = 4;
    const glm::vec3 LEG_POSITIONS[LEG_COUNT] = {
        glm::vec3(-18.5f, LEG_CENTER_Y, -4.5f), // back left
        glm::vec3(18.5f, LEG_CENTER_Y, -4.5f),  // back right
        glm::vec3(-18.5f, LEG_CENTER_Y, 12.5f), // front left
        glm::vec3(18.5f, LEG_CENTER_Y, 12.5f)   // front right
    };
}

/***********************************************************
 *  Draw()
 *
 *  Draws the desk surface and 4 legs.
 ***********************************************************/
void Desk::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    DrawTop(scene, meshes);
    DrawLegs(scene, meshes);
}

void Desk::DrawTop(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(TOP_SCALE, NO_ROTATION, TOP_POSITION);
    scene.SetShaderTexture(DESK_TEXTURE);
    scene.SetShaderMaterial(SHINY_WOOD_MATERIAL);
    scene.SetTextureUVScale(2.5f, 1.25f);
    meshes.DrawBoxMesh();
}

void Desk::DrawLegs(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderColor(LEG_COLOR);
    scene.SetShaderMaterial(MATTE_METAL_MATERIAL);

    for (int i = 0; i < LEG_COUNT; i++)
    {
        scene.SetTransformations(LEG_SCALE, NO_ROTATION, LEG_POSITIONS[i]);
        meshes.DrawBoxMesh();
    }
}