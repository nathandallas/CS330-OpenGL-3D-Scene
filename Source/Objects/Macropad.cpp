///////////////////////////////////////////////////////////////////////////////
// Macropad.cpp
// ============
// Creates a 3D render of a macropad using boxes and a prism shape to
// form a base, face, and 6 keys.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#include "Macropad.h"
#include "../SceneManager.h"
#include "ShapeMeshes.h"

namespace
{
	// colors
	const glm::vec3 BODY_COLOR(3.0f, 18.0f, 17.0f);
	const glm::vec3 KEY_COLOR(217.0f, 231.0f, 232.0f);

	// tilt shared by the face plate and keys
	const glm::vec3 TILT_DEGREES(-45.0f, 35.0f, 30.0f);

	// base - prism
	const glm::vec3 BASE_SCALE(3.25f, 3.9f, 2.3f);
	const glm::vec3 BASE_ROTATION_DEGREES(-90.0f, 0.0f, 135.0f);
	const glm::vec3 BASE_OFFSET(-0.7f, 1.15f, -0.7f);

	// face - box
	const glm::vec3 FACE_SCALE(4.0f, 3.0f, 0.5f);
	const glm::vec3 FACE_OFFSET(-0.12f, 1.38f, -0.12f);

	// keys - 6 boxes in a 3 x 2 grid on the face plate
	const glm::vec3 KEY_SCALE(0.8f, 0.8f, 0.15f);
	const int KEY_COUNT = 6;
	const glm::vec3 KEY_OFFSETS[KEY_COUNT] = {
		glm::vec3(-0.92f, 1.93f, 0.64f),  // top left
		glm::vec3(-0.14f, 1.93f, -0.14f), // top middle
		glm::vec3(0.64f, 1.93f, -0.92f),  // top right
		glm::vec3(-0.47f, 1.03f, 1.09f),  // bottom left
		glm::vec3(0.31f, 1.03f, 0.31f),	  // bottom middle
		glm::vec3(1.09f, 1.03f, -0.47f)	  // bottom right
	};
}

Macropad::Macropad(glm::vec3 origin)
	: m_origin(origin)
{
}

/***********************************************************
 *  Draw()
 *
 *  Draws the base, face plate, and keys.
 ***********************************************************/
void Macropad::Draw(SceneManager &scene, ShapeMeshes &meshes) const
{
	DrawBase(scene, meshes);
	DrawFace(scene, meshes);
	DrawKeys(scene, meshes);
}

void Macropad::DrawBase(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(BASE_SCALE, BASE_ROTATION_DEGREES, m_origin + BASE_OFFSET);
	scene.SetShaderColor(BODY_COLOR);
	meshes.DrawPrismMesh();
}

void Macropad::DrawFace(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetTransformations(FACE_SCALE, TILT_DEGREES, m_origin + FACE_OFFSET);
	scene.SetShaderColor(BODY_COLOR);
	meshes.DrawBoxMesh();
}

void Macropad::DrawKeys(SceneManager &scene, ShapeMeshes &meshes) const
{
	scene.SetShaderColor(KEY_COLOR);

	for (int i = 0; i < KEY_COUNT; i++)
	{
		scene.SetTransformations(KEY_SCALE, TILT_DEGREES, m_origin + KEY_OFFSETS[i]);
		meshes.DrawBoxMesh();
	}
}
