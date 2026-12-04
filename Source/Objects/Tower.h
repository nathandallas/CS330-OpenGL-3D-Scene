///////////////////////////////////////////////////////////////////////////////
// Tower.h
// ============
// Creates a 3D render of a computer tower using boxes for the metal case and
// panels, 4 tapered cylinder feet, and texture overlays for the sticker and side grids.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Tower
 *
 *  Textures, colors and parameters for the computer tower
 ***********************************************************/
class Tower
{
public:
    explicit Tower(glm::vec3 origin = glm::vec3(0.0f));

    // draw the tower
    void Draw(SceneManager &scene, ShapeMeshes &meshes) const;

private:
    // where the tower sits on the desk
    glm::vec3 m_origin;

    void DrawBody(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawTopPanel(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawFeet(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawSticker(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawGrids(SceneManager &scene, ShapeMeshes &meshes) const;
};
