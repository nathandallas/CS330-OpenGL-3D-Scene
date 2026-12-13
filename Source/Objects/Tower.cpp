///////////////////////////////////////////////////////////////////////////////
// Tower.cpp
// ============
// Creates a 3D render of a computer tower using boxes for the metal case and
// panels, 4 tapered cylinder feet, and texture overlays for the sticker and side grids.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Tower.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 FOOT_COLOR(95.0f, 95.0f, 97.0f);

    // constant for no rotation
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // body
    const glm::vec3 BODY_SCALE(5.5f, 8.75f, 11.25f);
    const glm::vec3 BODY_OFFSET(0.0f, 4.775f, 0.0f);

    // panels
    const glm::vec3 PANEL_SCALE(5.2f, 8.65f, 11.15f);
    const glm::vec3 PANEL_OFFSET(0.0f, 4.875f, -0.1f);

    // feet
    const glm::vec3 FOOT_SCALE(0.5f, 0.4f, 0.5f);
    const glm::vec3 FOOT_ROTATION_DEGREES(180.0f, 0.0f, 0.0f);
    const int FOOT_COUNT = 4;
    const glm::vec3 FOOT_OFFSETS[FOOT_COUNT] = {
        glm::vec3(-2.2f, 0.4f, -5.075f), // back left
        glm::vec3(2.2f, 0.4f, -5.075f),  // back right
        glm::vec3(-2.2f, 0.4f, 5.075f),  // front left
        glm::vec3(2.2f, 0.4f, 5.075f)    // front right
    };

    // sticker on front face of tower
    const glm::vec3 STICKER_SCALE(1.5f, 1.0f, 1.5f);
    const glm::vec3 STICKER_ROTATION_DEGREES(90.0f, 0.0f, 0.0f);
    const glm::vec3 STICKER_OFFSET(-1.0f, 2.6f, 5.635f);

    // grids on left and right side of tower
    const glm::vec3 GRID_SCALE(3.4f, 1.0f, 2.7f);
    const glm::vec3 LEFT_GRID_ROTATION_DEGREES(90.0f, 0.0f, 90.0f);
    const glm::vec3 RIGHT_GRID_ROTATION_DEGREES(90.0f, 0.0f, -90.0f);
    const glm::vec3 LEFT_GRID_OFFSET(-2.76f, 4.775f, 0.0f);
    const glm::vec3 RIGHT_GRID_OFFSET(2.76f, 4.775f, 0.0f);
}

Tower::Tower(glm::vec3 origin)
    : m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the computer tower and applies textures.
 ***********************************************************/
void Tower::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    DrawBody(scene, meshes);
    DrawTopPanel(scene, meshes);
    DrawFeet(scene, meshes);
    DrawSticker(scene, meshes);
    DrawGrids(scene, meshes);
}

void Tower::DrawBody(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(BODY_SCALE, NO_ROTATION, m_origin + BODY_OFFSET);
    scene.SetShaderTexture(TOWER_TEXTURE);
    scene.SetShaderMaterial(MARBLE_VINYL_MATERIAL);
    scene.SetTextureUVScale(2.0f, 2.0f);
    meshes.DrawBoxMesh();
}

void Tower::DrawTopPanel(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(PANEL_SCALE, NO_ROTATION, m_origin + PANEL_OFFSET);
    scene.SetShaderTexture(PANEL_TEXTURE);
    scene.SetShaderMaterial(MATTE_METAL_MATERIAL);
    scene.SetTextureUVScale(0.25f, 0.55f);
    meshes.DrawBoxMesh();
}

void Tower::DrawFeet(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderColor(FOOT_COLOR);
    scene.SetShaderMaterial(MATTE_METAL_MATERIAL);

    for (int i = 0; i < FOOT_COUNT; i++)
    {
        scene.SetTransformations(FOOT_SCALE, FOOT_ROTATION_DEGREES, m_origin + FOOT_OFFSETS[i]);
        meshes.DrawTaperedCylinderMesh();
    }
}

void Tower::DrawSticker(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(STICKER_SCALE, STICKER_ROTATION_DEGREES, m_origin + STICKER_OFFSET);
    scene.SetShaderTexture(STICKER_TEXTURE);
    scene.SetShaderMaterial(MARBLE_VINYL_MATERIAL);
    scene.SetTextureUVScale(1.0f, 1.0f);
    meshes.DrawPlaneMesh();
}

void Tower::DrawGrids(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderTexture(GRID_TEXTURE);
    scene.SetShaderMaterial(MATTE_METAL_MATERIAL);
    scene.SetTextureUVScale(1.0f, 1.0f);

    scene.SetTransformations(GRID_SCALE, LEFT_GRID_ROTATION_DEGREES, m_origin + LEFT_GRID_OFFSET);
    meshes.DrawPlaneMesh();

    scene.SetTransformations(GRID_SCALE, RIGHT_GRID_ROTATION_DEGREES, m_origin + RIGHT_GRID_OFFSET);
    meshes.DrawPlaneMesh();
}
