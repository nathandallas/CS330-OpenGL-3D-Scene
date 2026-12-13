///////////////////////////////////////////////////////////////////////////////
// Mousepad.h
// ============
// Creates a 3D render of a large mousepad using a box.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Mousepad
 *
 *  Colors and parameters for mousepad object
 ***********************************************************/
class Mousepad
{
public:
    // thickness of the pad for objects on top of it to use as Y origin
    static constexpr float THICKNESS = 0.1f;

    explicit Mousepad(glm::vec3 origin = glm::vec3(0.0f));

    // draw the mousepad
    void Draw(SceneManager &scene, ShapeMeshes &meshes) const;

private:
    // where the mousepad sits on desk relative to other objects
    glm::vec3 m_origin;
};
