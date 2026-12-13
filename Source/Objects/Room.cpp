///////////////////////////////////////////////////////////////////////////////
// Room.cpp
// ============
// Creates a wooden floor and plaster wall to act as a room for this scene.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Room.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
	// floor
	const glm::vec3 FLOOR_SCALE(60.0f, 1.0f, 40.0f);
	const glm::vec3 FLOOR_ROTATION_DEGREES(0.0f, 0.0f, 0.0f);
	const glm::vec3 FLOOR_POSITION(0.0f, -30.0f, 34.0f);

	// wall
	const float WALL_THICKNESS = 1.0f;
	const glm::vec3 WALL_SCALE(120.0f, 120.0f, WALL_THICKNESS);
	const glm::vec3 WALL_ROTATION_DEGREES(0.0f, 0.0f, 0.0f);
	const glm::vec3 WALL_POSITION(0.0f, 0.0f, -6.0f - WALL_THICKNESS / 2.0f);

	// pennant
	const float PENNANT_SIZE = 1.4f;
	const float PENNANT_DEPTH = 0.04f;
	const glm::vec3 PENNANT_SCALE(12.0f * PENNANT_SIZE, 4.17f * PENNANT_SIZE, PENNANT_DEPTH);
	const glm::vec3 PENNANT_ROTATION_DEGREES(0.0f, 0.0f, -25.0f);
	const glm::vec3 PENNANT_POSITION(18.5f, 18.0f, -6.0f);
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
	DrawPennant(scene, meshes);
}

void Room::DrawFloor(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(FLOOR_SCALE, FLOOR_ROTATION_DEGREES, FLOOR_POSITION);
	scene.SetShaderTexture(FLOOR_TEXTURE);
	scene.SetShaderMaterial(WOOD_MATERIAL);
	scene.SetTextureUVScale(3.0f, 1.0f);
	meshes.DrawPlaneMesh();
}

void Room::DrawWall(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(WALL_SCALE, WALL_ROTATION_DEGREES, WALL_POSITION);
	scene.SetShaderTexture(WALL_TEXTURE);
	scene.SetShaderMaterial(PLASTER_MATERIAL);
	scene.SetTextureUVScale(6.0f, 3.0f);
	meshes.DrawBoxMesh();
}

void Room::DrawPennant(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(PENNANT_SCALE, PENNANT_ROTATION_DEGREES, PENNANT_POSITION);
	scene.SetShaderTexture(PENNANT_TEXTURE);
	scene.SetShaderMaterial(FABRIC_MATERIAL);
	scene.SetTextureUVScale(1.0f, 1.0f);
	meshes.DrawBoxMesh();
}
