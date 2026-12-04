///////////////////////////////////////////////////////////////////////////////
// shadermanager.h
// ============
// manage the loading and rendering of 3D scenes
//
//  AUTHOR: Brian Battersby - SNHU Instructor / Computer Science
//	Created for CS-330-Computational Graphics and Visualization, Nov. 1st, 2023
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include "ShaderManager.h"
#include "ShapeMeshes.h"
#include "Objects/Room.h"
#include "Objects/Desk.h"
#include "Objects/Macropad.h"
#include "Objects/Tower.h"

#include <string>
#include <vector>

/***********************************************************
 *  SceneManager
 *
 *  This class contains the code for preparing and rendering
 *  3D scenes, including the shader settings.
 ***********************************************************/
class SceneManager
{
public:
	// constructor
	SceneManager(ShaderManager *pShaderManager);
	// destructor
	~SceneManager();

	struct TEXTURE_INFO
	{
		std::string tag;
		uint32_t ID;
	};

	struct OBJECT_MATERIAL
	{
		float ambientStrength;
		glm::vec3 ambientColor;
		glm::vec3 diffuseColor;
		glm::vec3 specularColor;
		float shininess;
		std::string tag;
	};

private:
	// pointer to shader manager object
	ShaderManager *m_pShaderManager;
	// pointer to basic shapes object
	ShapeMeshes *m_basicMeshes;
	// total number of loaded textures
	int m_loadedTextures;
	// total number of textures attempted to load
	int m_attemptedTextures;
	// loaded textures info
	TEXTURE_INFO m_textureIDs[16];
	// defined object materials
	std::vector<OBJECT_MATERIAL> m_objectMaterials;

	// scene objects
	Room m_room;
	Desk m_desk;
	Macropad m_macropad{ glm::vec3(-13.0f, Desk::TOP_Y, 0.0f) };	// left side of the desk
	Tower m_tower{ glm::vec3(16.5f, Desk::TOP_Y, 0.4f) };	// right side of the desk

	// load texture images and convert to OpenGL texture data
	bool CreateGLTexture(const char *filename, std::string tag);
	// bind loaded OpenGL textures to slots in memory
	void BindGLTextures();
	// free the loaded OpenGL textures
	void DestroyGLTextures();
	// find a loaded texture by tag
	int FindTextureID(std::string tag);
	int FindTextureSlot(std::string tag);
	// find a defined material by tag
	bool FindMaterial(std::string tag, OBJECT_MATERIAL &material);

	// load scene textures
	void LoadSceneTextures();

	// set the object material into the shader
	void SetShaderMaterial(
		std::string materialTag);

public:
	// set the transformation values
	// into the transform buffer
	void SetTransformations(
		glm::vec3 scaleXYZ,
		float XrotationDegrees,
		float YrotationDegrees,
		float ZrotationDegrees,
		glm::vec3 positionXYZ);

	// override: XYZ rotations as a single vector
	void SetTransformations(
		glm::vec3 scaleXYZ,
		glm::vec3 rotationDegreesXYZ,
		glm::vec3 positionXYZ);

	// set the color values into the shader
	void SetShaderColor(
		float redColorValue,
		float greenColorValue,
		float blueColorValue,
		float alphaValue);

	// set the texture data into the shader. made public so objects can call them.
	void SetShaderTexture(
		std::string textureTag);

	// set the UV scale for the texture mapping. made public so objects can call them.
	void SetTextureUVScale(
		float u, float v);

	// override: RGB as a single vector, alpha defaults to 1.0
	void SetShaderColor(
		glm::vec3 rgbColorValue,
		float alphaValue = 1.0f);

	// The following methods are for the students to
	// customize for their own 3D scene
	void PrepareScene();
	void RenderScene();
};