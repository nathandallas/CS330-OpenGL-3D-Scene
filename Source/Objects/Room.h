///////////////////////////////////////////////////////////////////////////////
// Room.h
// ============
// Creates the floor and back wall of the room scene
// 
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

class SceneManager;
class ShapeMeshes;

/***********************************************************
 * Room
 *
 * Colors and parameters for floor and wall planes
 ***********************************************************/
class Room
{
public:
	// draw the floor and the wall
	void Draw(SceneManager& scene, ShapeMeshes& meshes) const;

private:
	void DrawFloor(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawWall(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawPennant(SceneManager& scene, ShapeMeshes& meshes) const;
};
