///////////////////////////////////////////////////////////////////////////////
// Room.cpp
// ============
// Creates a wooden floor and brick wall to act as a room for this scene.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Room.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
	// floor
	const glm::vec3 FLOOR_SCALE(60.0f, 1.0f, 20.0f);
	const glm::vec3 FLOOR_ROTATION_DEGREES(0.0f, 0.0f, 0.0f);
	const glm::vec3 FLOOR_POSITION(0.0f, -30.0f, 14.0f);

	// wall
	const glm::vec3 WALL_SCALE(60.0f, 1.0f, 30.0f);
	const glm::vec3 WALL_ROTATION_DEGREES(90.0f, 0.0f, 0.0f);
	const glm::vec3 WALL_POSITION(0.0f, 0.0f, -6.0f);
}

/***********************************************************
 *  Draw()
 *
 *  Draws the floor and the back wall.
 ***********************************************************/
void Room::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
	DrawFloor(scene, meshes);
	DrawWall(scene, meshes);
}

void Room::DrawFloor(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(FLOOR_SCALE, FLOOR_ROTATION_DEGREES, FLOOR_POSITION);
	scene.SetShaderTexture("floor-wood");
	scene.SetTextureUVScale(3.0f, 1.0f);
	meshes.DrawPlaneMesh();
}

void Room::DrawWall(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(WALL_SCALE, WALL_ROTATION_DEGREES, WALL_POSITION);
	scene.SetShaderTexture("wall-brick");
	scene.SetTextureUVScale(6.0f, 3.0f);
	meshes.DrawPlaneMesh();
}
