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
#include "Objects/Keyboard.h"
#include "Objects/Mousepad.h"
#include "Objects/Mouse.h"
#include "Objects/Monitor.h"

#include <string>
#include <vector>

// texture tags
const char *const DESK_TEXTURE = "desk-wood";
const char *const FLOOR_TEXTURE = "floor-wood";
const char *const WALL_TEXTURE = "wall-plaster";
const char *const TOWER_TEXTURE = "tower-metal";
const char *const PANEL_TEXTURE = "tower-panel-metal";
const char *const STICKER_TEXTURE = "tower-sticker";
const char *const GRID_TEXTURE = "tower-grid";
const char *const PENNANT_TEXTURE = "wall-pennant";
const char *const WALLPAPER_TEXTURE = "monitor-wallpaper";

// material tags
const char *const WOOD_MATERIAL = "wood";
const char *const SHINY_WOOD_MATERIAL = "shiny-wood";
const char *const PLASTER_MATERIAL = "plaster";
const char *const MARBLE_VINYL_MATERIAL = "marble-vinyl";
const char *const MATTE_METAL_MATERIAL = "matte-metal";
const char *const MATTE_PLASTIC_MATERIAL = "matte-plastic";
const char *const FABRIC_MATERIAL = "fabric";
const char *const GLASS_MATERIAL = "glass";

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
		uint32_t ID = 0;
	};

	struct OBJECT_MATERIAL
	{
		float ambientStrength = 0.0f;
		glm::vec3 ambientColor = glm::vec3(0.0f);
		glm::vec3 diffuseColor = glm::vec3(0.0f);
		glm::vec3 specularColor = glm::vec3(0.0f);
		float shininess = 1.0f;
		std::string tag;
	};

private:
	// pointer to shader manager object
	ShaderManager *m_pShaderManager;
	// pointer to basic shapes object
	ShapeMeshes *m_basicMeshes;
	// total number of loaded textures - is used in 6 functions, could not remove from header
	int m_loadedTextures;
	// loaded textures info
	TEXTURE_INFO m_textureIDs[16];
	// defined object materials
	std::vector<OBJECT_MATERIAL> m_objectMaterials;

	// scene objects
	Room m_room;
	Desk m_desk;
	Macropad m_macropad{glm::vec3(-13.0f, Desk::TOP_Y, 0.0f)};						// left side of the desk
	Tower m_tower{glm::vec3(16.5f, Desk::TOP_Y, 0.4f)};								// right side of the desk
	Mousepad m_mousepad{glm::vec3(0.0f, Desk::TOP_Y, 8.0f)};						// front center of the desk
	Keyboard m_keyboard{glm::vec3(-3.0f, Desk::TOP_Y + Mousepad::THICKNESS, 6.0f)}; // on the mousepad, left of center
	Mouse m_mouse{glm::vec3(4.0f, Desk::TOP_Y + Mousepad::THICKNESS, 6.0f)};		// on the mousepad, right of center
	Monitor m_monitor{glm::vec3(0.0f, Desk::TOP_Y, -2.0f)};							// back center of the desk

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

	// set the object material into the shader
	// moved to public so each object can apply its own material
	void SetShaderMaterial(
		std::string materialTag);

	// override: RGB as a single vector, alpha defaults to 1.0
	void SetShaderColor(
		glm::vec3 rgbColorValue,
		float alphaValue = 1.0f);

	// The following methods are for the students to
	// customize for their own 3D scene
	void PrepareScene();
	void RenderScene();

	// pre-set light sources for 3D scene
	void SetupSceneLights();
	// pre-define the object materials for lighting
	void DefineObjectMaterials();
};