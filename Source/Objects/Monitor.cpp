///////////////////////////////////////////////////////////////////////////////
// Monitor.cpp
// ============
// Creates a 3D render of a computer monitor using boxes.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Monitor.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
    // colors
    const glm::vec3 MONITOR_COLOR(28.0f, 28.0f, 30.0f);

    // constant for objects that aren't rotated
    const glm::vec3 NO_ROTATION(0.0f, 0.0f, 0.0f);

    // front of monitor
    const float FRONT_WIDTH = 22.0f;
    const float FRONT_HEIGHT = 12.4f;
    const float FRONT_DEPTH = 0.6f;
    const float FRONT_BOTTOM_Y = 5.0f;
    const float FRONT_CENTER_Y = FRONT_BOTTOM_Y + FRONT_HEIGHT / 2.0f;
    const glm::vec3 FRONT_SCALE(FRONT_WIDTH, FRONT_HEIGHT, FRONT_DEPTH);
    const glm::vec3 FRONT_OFFSET(0.0f, FRONT_CENTER_Y, 0.0f);

    // monitor screen
    const float SCREEN_DEPTH = 0.05f;
    const glm::vec3 SCREEN_SCALE(FRONT_WIDTH - 2.0f * 0.5f, FRONT_HEIGHT - 2.0f * 0.5f, SCREEN_DEPTH);
    const glm::vec3 SCREEN_OFFSET(0.0f, FRONT_CENTER_Y, FRONT_DEPTH / 2.0f + SCREEN_DEPTH / 2.0f);

    // back of monitor
    const float BACK_DEPTH = 0.9f;
    const glm::vec3 BACK_SCALE(12.0f, 7.5f, BACK_DEPTH);
    const glm::vec3 BACK_OFFSET(0.0f, 9.35f, -FRONT_DEPTH / 2.0f - BACK_DEPTH / 2.0f);

    // stand neck
    const glm::vec3 NECK_SCALE(1.9f, 7.0f, 0.8f);
    const glm::vec3 NECK_ROTATION_DEGREES(12.0f, 0.0f, 0.0f);
    const glm::vec3 NECK_OFFSET(0.0f, 3.75f, -1.8f);

    // stand base
    const float BASE_THICKNESS = 0.4f;
    const glm::vec3 BASE_SCALE(8.5f, BASE_THICKNESS, 5.5f);
    const glm::vec3 BASE_OFFSET(0.0f, BASE_THICKNESS / 2.0f, -0.55f);
}

Monitor::Monitor(glm::vec3 origin)
    : m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the monitor body, screen and stand.
 ***********************************************************/
void Monitor::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
    DrawMonitor(scene, meshes);
    DrawScreen(scene, meshes);
    DrawStand(scene, meshes);
}

/***********************************************************
 *  DrawMonitor()
 *
 *  Draws the monitor.
 ***********************************************************/
void Monitor::DrawMonitor(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderColor(MONITOR_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);

    scene.SetTransformations(FRONT_SCALE, NO_ROTATION, m_origin + FRONT_OFFSET);
    meshes.DrawBoxMesh();

    scene.SetTransformations(BACK_SCALE, NO_ROTATION, m_origin + BACK_OFFSET);
    meshes.DrawBoxMesh();
}

/***********************************************************
 *  DrawScreen()
 *
 *  Draws the screen.
 ***********************************************************/
void Monitor::DrawScreen(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetTransformations(SCREEN_SCALE, NO_ROTATION, m_origin + SCREEN_OFFSET);
    scene.SetShaderTexture(WALLPAPER_TEXTURE);
    scene.SetShaderMaterial(GLASS_MATERIAL);
    scene.SetTextureUVScale(1.0f, 1.0f);
    meshes.DrawBoxMesh();
}

/***********************************************************
 *  DrawStand()
 *
 *  Draws the neck and base of the monitor stand.
 ***********************************************************/
void Monitor::DrawStand(SceneManager &scene, ShapeMeshes &meshes) const
{
    scene.SetShaderColor(MONITOR_COLOR);
    scene.SetShaderMaterial(MATTE_PLASTIC_MATERIAL);

    scene.SetTransformations(NECK_SCALE, NECK_ROTATION_DEGREES, m_origin + NECK_OFFSET);
    meshes.DrawBoxMesh();

    scene.SetTransformations(BASE_SCALE, NO_ROTATION, m_origin + BASE_OFFSET);
    meshes.DrawBoxMesh();
}
