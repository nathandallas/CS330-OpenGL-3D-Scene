///////////////////////////////////////////////////////////////////////////////
// Keyboard.h
// ============
// Creates a 3D render of a mechanical keyboard using boxes for the case and
// 61 keycaps sitting on top of it.
//
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Keyboard
 *
 *  Colors and parameters for keyboard object
 ***********************************************************/
class Keyboard
{
public:
	explicit Keyboard(glm::vec3 origin = glm::vec3(0.0f));

	// draw the keyboard
	void Draw(SceneManager& scene, ShapeMeshes& meshes) const;

private:
	// where the keyboard sits on desk relative to other objects
	glm::vec3 m_origin;

	void DrawCase(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawKeys(SceneManager& scene, ShapeMeshes& meshes) const;
};
