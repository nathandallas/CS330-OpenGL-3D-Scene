///////////////////////////////////////////////////////////////////////////////
// Monitor.h
// ============
// Creates a 3D render of a computer monitor using boxes.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Monitor
 *
 *  Colors and parameters for monitor object
 ***********************************************************/
class Monitor
{
public:
    explicit Monitor(glm::vec3 origin = glm::vec3(0.0f));

    // draw the monitor
    void Draw(SceneManager &scene, ShapeMeshes &meshes) const;

private:
    // draw the monitor body, screen and stand
    void DrawMonitor(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawScreen(SceneManager &scene, ShapeMeshes &meshes) const;
    void DrawStand(SceneManager &scene, ShapeMeshes &meshes) const;

    // where the monitor sits on desk relative to other objects
    glm::vec3 m_origin;
};
