///////////////////////////////////////////////////////////////////////////////
// Macropad.h
// ============
// Creates a 3D render of a macropad using boxes and a prism shape to 
// form a base, face, and 6 keys. 
// 
// Author: Nathaniel Challender | SNHU CS 330 Fall 2026
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include <glm/glm.hpp>

class SceneManager;
class ShapeMeshes;

/***********************************************************
 *  Macropad
 *
 *  Colors and parameters for macropad object
 ***********************************************************/
class Macropad
{
public:
	explicit Macropad(glm::vec3 origin = glm::vec3(0.0f));

	// draw the macropad
	void Draw(SceneManager& scene, ShapeMeshes& meshes) const;

private:
	// where the macropad sits on desk relative to other objects
	glm::vec3 m_origin;

	void DrawBase(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawFace(SceneManager& scene, ShapeMeshes& meshes) const;
	void DrawKeys(SceneManager& scene, ShapeMeshes& meshes) const;
};
