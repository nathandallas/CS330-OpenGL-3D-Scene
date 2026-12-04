///////////////////////////////////////////////////////////////////////////////
// Desk.h
// ============
// Creates a 3D render of a desk using boxes for the desk surface and legs.
// Serves as a Y origin for all other objects except for Room. 
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Desk
 *
 *  Parameters for the desktop and legs.
 ***********************************************************/
class Desk
{
public:
    // height of desktop surface for objects to use as Y origin
    static constexpr float TOP_Y = 0.0f;

    // draw the desktop and legs
	void Draw(SceneManager& scene, ShapeMeshes& meshes) const;

private:
	void DrawTop(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawLegs(SceneManager& scene, ShapeMeshes& meshes) const;
};