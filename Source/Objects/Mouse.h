///////////////////////////////////////////////////////////////////////////////
// Mouse.h
// ============
// Creates a 3D render of a computer mouse using a sphere for the body
// and a cylinder for the scroll wheel.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Mouse
 *
 *  Colors and parameters for mouse object
 ***********************************************************/
class Mouse
{
public:
    explicit Mouse(glm::vec3 origin = glm::vec3(0.0f));

    // draw the mouse
    void Draw(SceneManager &scene, ShapeMeshes &meshes) const;

private:
    // draw the mouse body and scroll wheel
    void DrawBody(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawScrollWheel(SceneManager &scene, ShapeMeshes &meshes) const;

    // where the mouse sits on desk relative to other objects
    glm::vec3 m_origin;
};