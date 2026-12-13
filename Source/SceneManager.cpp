///////////////////////////////////////////////////////////////////////////////
// shadermanager.cpp
// ============
// manage the loading and rendering of 3D scenes
//
//  AUTHOR: Brian Battersby - SNHU Instructor / Computer Science
//	Created for CS-330-Computational Graphics and Visualization, Nov. 1st, 2023
// ============
// STUDENT NAME: Nathaniel Challender
//
// Texture Credits:
// Created using Wood092, WoodFloor004, Plaster002, Metal011, and Metal046A
// from ambientCG.com, licensed under the Creative Commons CC0 1.0 Universal License.
// Some textures were color adjusted by me in Photoshop.
// The wall pennant as well as the circle grids and sticker on the PC Tower
// were drawn by me.
// The SNHU Logo and name on the pennant and computer wallpaper are registered
// trademarks of Southern New Hampshire University.
///////////////////////////////////////////////////////////////////////////////

#include "SceneManager.h"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#endif

#include <glm/gtx/transform.hpp>
#include <iomanip>

// declaration of global variables
namespace
{
	const char *g_ModelName = "model";
	const char *g_ColorValueName = "objectColor";
	const char *g_TextureValueName = "objectTexture";
	const char *g_UseTextureName = "bUseTexture";
	const char *g_UseLightingName = "bUseLighting";

}

/***********************************************************
 *  SceneManager()
 *
 *  The constructor for the class
 ***********************************************************/
SceneManager::SceneManager(ShaderManager *pShaderManager)
{
	m_pShaderManager = pShaderManager;
	m_basicMeshes = new ShapeMeshes();
	m_loadedTextures = 0;
}

/***********************************************************
 *  ~SceneManager()
 *
 *  The destructor for the class
 ***********************************************************/
SceneManager::~SceneManager()
{
	m_pShaderManager = NULL;
	delete m_basicMeshes;
	m_basicMeshes = NULL;
}

/***********************************************************
 *  CreateGLTexture()
 *
 *  This method is used for loading textures from image files,
 *  configuring the texture mapping parameters in OpenGL,
 *  generating the mipmaps, and loading the read texture into
 *  the next available texture slot in memory.
 ***********************************************************/
bool SceneManager::CreateGLTexture(const char *filename, std::string tag)
{
	int width = 0;
	int height = 0;
	int colorChannels = 0;
	GLuint textureID = 0;

	// indicate to always flip images vertically when loaded
	stbi_set_flip_vertically_on_load(true);

	// try to parse the image data from the specified image file
	unsigned char *image = stbi_load(
		filename,
		&width,
		&height,
		&colorChannels,
		0);

	// if the image was successfully read from the image file
	if (image)
	{
		// print to log
		std::cout << m_loadedTextures << " | "
				  << std::left << std::setw(18) << tag << " | "
				  << filename << std::endl;

		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		// set the texture wrapping parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		// set texture filtering parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if the loaded image is in RGB format
		if (colorChannels == 3)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
		// if the loaded image is in RGBA format - it supports transparency
		else if (colorChannels == 4)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
		else
		{
			std::cout << "Not implemented to handle image with " << colorChannels << " channels" << std::endl;
			return false;
		}

		// generate the texture mipmaps for mapping textures to lower resolutions
		glGenerateMipmap(GL_TEXTURE_2D);

		// free the image data from local memory
		stbi_image_free(image);
		glBindTexture(GL_TEXTURE_2D, 0); // Unbind the texture

		// register the loaded texture and associate it with the special tag string
		m_textureIDs[m_loadedTextures].ID = textureID;
		m_textureIDs[m_loadedTextures].tag = tag;
		m_loadedTextures++;

		return true;
	}

	std::cout << "Could not load image:" << filename << std::endl;

	// Error loading the image
	return false;
}

/***********************************************************
 *  BindGLTextures()
 *
 *  This method is used for binding the loaded textures to
 *  OpenGL texture memory slots.  There are up to 16 slots.
 ***********************************************************/
void SceneManager::BindGLTextures()
{
	for (int i = 0; i < m_loadedTextures; i++)
	{
		// bind textures on corresponding texture units
		glActiveTexture(GL_TEXTURE0 + i);
		glBindTexture(GL_TEXTURE_2D, m_textureIDs[i].ID);
	}
}

/***********************************************************
 *  DestroyGLTextures()
 *
 *  This method is used for freeing the memory in all the
 *  used texture memory slots.
 ***********************************************************/
void SceneManager::DestroyGLTextures()
{
	for (int i = 0; i < m_loadedTextures; i++)
	{
		// Bug Fix: This function was calling glGenTextures, which
		// crested new texture names and overwrote stored IDs instead
		// of freeing them, causing potential GPU memory leak. It now
		// calls glDeleteTextures to free each texture, then resets
		// m_loadedTextures to 0 so they are not reused.
		glDeleteTextures(1, &m_textureIDs[i].ID);
	}
	m_loadedTextures = 0; // free all loaded textures
}

/***********************************************************
 *  FindTextureID()
 *
 *  This method is used for getting an ID for the previously
 *  loaded texture bitmap associated with the passed in tag.
 ***********************************************************/
int SceneManager::FindTextureID(std::string tag)
{
	int textureID = -1;
	int index = 0;
	bool bFound = false;

	while ((index < m_loadedTextures) && (bFound == false))
	{
		if (m_textureIDs[index].tag.compare(tag) == 0)
		{
			textureID = m_textureIDs[index].ID;
			bFound = true;
		}
		else
			index++;
	}

	return (textureID);
}

/***********************************************************
 *  FindTextureSlot()
 *
 *  This method is used for getting a slot index for the previously
 *  loaded texture bitmap associated with the passed in tag.
 ***********************************************************/
int SceneManager::FindTextureSlot(std::string tag)
{
	int textureSlot = -1;
	int index = 0;
	bool bFound = false;

	while ((index < m_loadedTextures) && (bFound == false))
	{
		if (m_textureIDs[index].tag.compare(tag) == 0)
		{
			textureSlot = index;
			bFound = true;
		}
		else
			index++;
	}

	return (textureSlot);
}

/***********************************************************
 *  FindMaterial()
 *
 *  This method is used for getting a material from the previously
 *  defined materials list that is associated with the passed in tag.
 ***********************************************************/
bool SceneManager::FindMaterial(std::string tag, OBJECT_MATERIAL &material)
{
	if (m_objectMaterials.size() == 0)
	{
		return (false);
	}

	size_t index = 0;
	bool bFound = false;
	while ((index < m_objectMaterials.size()) && (bFound == false))
	{
		if (m_objectMaterials[index].tag.compare(tag) == 0)
		{
			bFound = true;
			material.ambientColor = m_objectMaterials[index].ambientColor;
			material.ambientStrength = m_objectMaterials[index].ambientStrength;
			material.diffuseColor = m_objectMaterials[index].diffuseColor;
			material.specularColor = m_objectMaterials[index].specularColor;
			material.shininess = m_objectMaterials[index].shininess;
		}
		else
		{
			index++;
		}
	}

	return (bFound);
}

/***********************************************************
 *  SetTransformations()
 *
 *  This method is used for setting the transform buffer
 *  using the passed in transformation values.
 ***********************************************************/
void SceneManager::SetTransformations(
	glm::vec3 scaleXYZ,
	float XrotationDegrees,
	float YrotationDegrees,
	float ZrotationDegrees,
	glm::vec3 positionXYZ)
{
	// variables for this method
	glm::mat4 modelView;
	glm::mat4 scale;
	glm::mat4 rotationX;
	glm::mat4 rotationY;
	glm::mat4 rotationZ;
	glm::mat4 translation;

	// set the scale value in the transform buffer
	scale = glm::scale(scaleXYZ);
	// set the rotation values in the transform buffer
	rotationX = glm::rotate(glm::radians(XrotationDegrees), glm::vec3(1.0f, 0.0f, 0.0f));
	rotationY = glm::rotate(glm::radians(YrotationDegrees), glm::vec3(0.0f, 1.0f, 0.0f));
	rotationZ = glm::rotate(glm::radians(ZrotationDegrees), glm::vec3(0.0f, 0.0f, 1.0f));
	// set the translation value in the transform buffer
	translation = glm::translate(positionXYZ);

	modelView = translation * rotationX * rotationY * rotationZ * scale;

	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setMat4Value(g_ModelName, modelView);
	}
}

/***********************************************************
 *  SetTransformations()
 *
 *  Override that takes XYZ rotations as a single vector.
 ***********************************************************/
void SceneManager::SetTransformations(
	glm::vec3 scaleXYZ,
	glm::vec3 rotationDegreesXYZ,
	glm::vec3 positionXYZ)
{
	SetTransformations(
		scaleXYZ,
		rotationDegreesXYZ.x,
		rotationDegreesXYZ.y,
		rotationDegreesXYZ.z,
		positionXYZ);
}

/***********************************************************
 *  SetShaderColor()
 *
 *  This method is used for setting the passed in color
 *  into the shader for the next draw command
 ***********************************************************/
void SceneManager::SetShaderColor(
	float redColorValue,
	float greenColorValue,
	float blueColorValue,
	float alphaValue)
{
	// variables for this method
	glm::vec4 currentColor;

	// divide the color value by 255.0f to automatically convert
	// input rgba color values to a range of 0.0f to 1.0f for the shader
	currentColor.r = redColorValue / 255.0f;
	currentColor.g = greenColorValue / 255.0f;
	currentColor.b = blueColorValue / 255.0f;
	currentColor.a = alphaValue;

	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setIntValue(g_UseTextureName, false);
		m_pShaderManager->setVec4Value(g_ColorValueName, currentColor);
	}
}

/************************************************************
 * SetShaderColor()
 *
 * Override to take RGB values as single vector
 ************************************************************/
void SceneManager::SetShaderColor(
	glm::vec3 rgbColorValue,
	float alphaValue)
{
	SetShaderColor(rgbColorValue.r, rgbColorValue.g, rgbColorValue.b, alphaValue);
}

/***********************************************************
 *  SetShaderTexture()
 *
 *  This method is used for setting the texture data
 *  associated with the passed in ID into the shader.
 ***********************************************************/
void SceneManager::SetShaderTexture(
	std::string textureTag)
{
	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setIntValue(g_UseTextureName, true);

		int textureID = -1;
		textureID = FindTextureSlot(textureTag);
		m_pShaderManager->setSampler2DValue(g_TextureValueName, textureID);
	}
}

/***********************************************************
 *  SetTextureUVScale()
 *
 *  This method is used for setting the texture UV scale
 *  values into the shader.
 ***********************************************************/
void SceneManager::SetTextureUVScale(float u, float v)
{
	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setVec2Value("UVscale", glm::vec2(u, v));
	}
}

/***********************************************************
 *  SetShaderMaterial()
 *
 *  This method is used for passing the material values
 *  into the shader.
 ***********************************************************/
void SceneManager::SetShaderMaterial(
	std::string materialTag)
{
	if (m_objectMaterials.size() > 0)
	{
		OBJECT_MATERIAL material;
		bool bReturn = false;

		bReturn = FindMaterial(materialTag, material);
		if (bReturn == true)
		{
			m_pShaderManager->setVec3Value("material.ambientColor", material.ambientColor);
			m_pShaderManager->setFloatValue("material.ambientStrength", material.ambientStrength);
			m_pShaderManager->setVec3Value("material.diffuseColor", material.diffuseColor);
			m_pShaderManager->setVec3Value("material.specularColor", material.specularColor);
			m_pShaderManager->setFloatValue("material.shininess", material.shininess);
		}
	}
}

/***********************************************************
 *  LoadSceneTextures()
 *
 *  This method is used for preparing the 3D scene by loading
 *  the shapes, textures in memory to support the 3D scene
 *  rendering
 ***********************************************************/
void SceneManager::LoadSceneTextures()
{
	// texture file paths and tags
	const char *const textures[][2] = {
		{"Textures/Wood092_1K-PNG_Color.png", DESK_TEXTURE},
		{"Textures/WoodFloor004_1K-PNG_Color-lighter.png", FLOOR_TEXTURE},
		{"Textures/Plaster002_1K-PNG_Color.png", WALL_TEXTURE},
		{"Textures/Metal011_1K-PNG_Color.png", TOWER_TEXTURE},
		{"Textures/Metal046A_1K-PNG_Color.png", PANEL_TEXTURE},
		{"Textures/sticker.png", STICKER_TEXTURE},
		{"Textures/grid.png", GRID_TEXTURE},
		{"Textures/pennant.png", PENNANT_TEXTURE},
		{"Textures/wallpaper.png", WALLPAPER_TEXTURE}};

	// header for texture log
	std::cout << "\n********* TEXTURES *********\n";

	int attemptedTextures = 0;
	for (const auto &texture : textures)
	{
		CreateGLTexture(texture[0], texture[1]);
		attemptedTextures++;
	}

	BindGLTextures();

	// footer for texture log enumerating number of successfully loaded textures
	std::cout << m_loadedTextures << "/" << attemptedTextures << " textures loaded. "
			  << m_loadedTextures << " of 16 slots used.\n"
			  << std::endl;
}
/***********************************************************
 *  DefineObjectMaterials()
 *
 *  This method is used for configuring the various material
 *  settings for all of the objects within the 3D scene.
 ***********************************************************/
void SceneManager::DefineObjectMaterials()
{
	/*** STUDENTS - add the code BELOW for defining object materials. ***/
	/*** There is no limit to the number of object materials that can ***/
	/*** be defined. Refer to the code in the OpenGL Sample for help  ***/

	// soft, warm ambient base light
	const glm::vec3 WARM_AMBIENT(1.0f, 0.82f, 0.65f);
	const float AMBIENT_STRENGTH = 0.3f;

	auto addMaterial = [&](std::string tag, glm::vec3 diffuse, glm::vec3 specular, float shininess)
	{
		OBJECT_MATERIAL material;
		material.ambientColor = WARM_AMBIENT;
		material.ambientStrength = AMBIENT_STRENGTH;
		material.diffuseColor = diffuse;
		material.specularColor = specular;
		material.shininess = shininess;
		material.tag = tag;
		m_objectMaterials.push_back(material);
	};

	// wood floor: very soft with broad reflection
	addMaterial(WOOD_MATERIAL, glm::vec3(0.9f), glm::vec3(0.25f, 0.22f, 0.2f), 16.0f);
	// shiny wood desktop: slightly glossy reflecting glow of the led lights
	addMaterial(SHINY_WOOD_MATERIAL, glm::vec3(0.9f), glm::vec3(0.8f, 0.7f, 0.55f), 64.0f);
	// plaster wall: fully matte with no highlights
	addMaterial(PLASTER_MATERIAL, glm::vec3(0.85f), glm::vec3(0.0f), 1.0f);
	// marble vinyl wrap on the PC tower: lightly reflective with highlight
	addMaterial(MARBLE_VINYL_MATERIAL, glm::vec3(0.9f), glm::vec3(0.7f), 64.0f);
	// desk legs, tower feet and grids: matte metal with barely any highlight
	addMaterial(MATTE_METAL_MATERIAL, glm::vec3(0.8f), glm::vec3(0.15f), 8.0f);
	// keyboard, macropad and mouse: matte plastic with no highlights
	addMaterial(MATTE_PLASTIC_MATERIAL, glm::vec3(0.9f), glm::vec3(0.0f), 1.0f);
	// mousepad and pennant: soft matte fabric with no highlights
	addMaterial(FABRIC_MATERIAL, glm::vec3(0.8f), glm::vec3(0.0f), 1.0f);
	// monitor screen: low diffuse with glassy highlight
	addMaterial(GLASS_MATERIAL, glm::vec3(0.3f), glm::vec3(1.0f), 128.0f);
	// brighter white ambient light to brighten the monitor screen
	m_objectMaterials.back().ambientColor = glm::vec3(1.0f);
	m_objectMaterials.back().ambientStrength = 0.9f;
}

/***********************************************************
 *  SetupSceneLights()
 *
 *  This method is called to add and configure the light
 *  sources for the 3D scene.  There are up to 4 light sources.
 ***********************************************************/
void SceneManager::SetupSceneLights()
{
	// this line of code is NEEDED for telling the shaders to render
	// the 3D scene with custom lighting, if no light sources have
	// been added then the display window will be black - to use the
	// default OpenGL lighting then comment out the following line
	m_pShaderManager->setBoolValue(g_UseLightingName, true);

	/*** STUDENTS - add the code BELOW for setting up light sources ***/
	/*** Up to 12 light sources can be defined. Refer to the code    ***/
	/*** in the OpenGL Sample for help                              ***/

	// light positions and colors
	const glm::vec3 DAYLIGHT_POSITION(-50.0f, 40.0f, 40.0f);
	const glm::vec3 MACROPAD_BACKLIGHT_POSITION(-11.5f, 2.63f, 1.52f);
	const glm::vec3 MONITOR_GLOW_POSITION(0.0f, 9.0f, 4.0f);
	const float LED_STRIP_Y = -2.0f;
	const float LED_STRIP_Z = -3.5f;
	const float LED_RANGE = 40.0f; // how far the light spreads from LEDs
	const glm::vec3 LED_ORANGE(1.8f, 0.7f, 0.12f);
	const glm::vec3 NO_AMBIENT(0.0f);

	auto setLight = [this](int i, glm::vec3 position, glm::vec3 ambient,
						   glm::vec3 color, float specularIntensity, float range)
	{
		std::string light = "lightSources[" + std::to_string(i) + "].";
		m_pShaderManager->setVec3Value(light + "position", position);
		m_pShaderManager->setVec3Value(light + "ambientColor", ambient);
		m_pShaderManager->setVec3Value(light + "diffuseColor", color);
		m_pShaderManager->setVec3Value(light + "specularColor", color);
		m_pShaderManager->setFloatValue(light + "specularIntensity", specularIntensity);
		m_pShaderManager->setFloatValue(light + "range", range);
	};

	// light 0: neutral daylight, coming from the upper left
	setLight(0, DAYLIGHT_POSITION, glm::vec3(0.04f),
			 glm::vec3(0.45f, 0.45f, 0.43f), 0.4f, 0.0f);

	// light 1: purple macropad backlight
	setLight(1, MACROPAD_BACKLIGHT_POSITION, NO_AMBIENT,
			 glm::vec3(0.9f, 0.45f, 1.5f), 0.0f, 6.5f);

	// lights 2-5: orange LED strip behind the desk creating a soft orange glow
	setLight(2, glm::vec3(-15.0f, LED_STRIP_Y, LED_STRIP_Z), NO_AMBIENT, LED_ORANGE, 0.0f, LED_RANGE);
	setLight(3, glm::vec3(-5.0f, LED_STRIP_Y, LED_STRIP_Z), NO_AMBIENT, LED_ORANGE, 0.0f, LED_RANGE);
	setLight(4, glm::vec3(5.0f, LED_STRIP_Y, LED_STRIP_Z), NO_AMBIENT, LED_ORANGE, 0.0f, LED_RANGE);
	setLight(5, glm::vec3(15.0f, LED_STRIP_Y, LED_STRIP_Z), NO_AMBIENT, LED_ORANGE, 0.0f, LED_RANGE);

	// light 6: monitor backlight
	setLight(6, MONITOR_GLOW_POSITION, NO_AMBIENT,
			 glm::vec3(0.5f, 0.65f, 1.0f), 0.5f, 20.0f);

	// how many light slots are in use
	m_pShaderManager->setIntValue("numLights", 7);
}

/***********************************************************
 *  PrepareScene()
 *
 *  This method is used for preparing the 3D scene by loading
 *  the shapes, textures in memory to support the 3D scene
 *  rendering
 ***********************************************************/
void SceneManager::PrepareScene()
{
	// load the scene textures
	LoadSceneTextures();
	// define the materials for objects in the scene
	DefineObjectMaterials();
	// add and define the light sources for the scene
	SetupSceneLights();

	// only one instance of a particular mesh needs to be
	// loaded in memory no matter how many times it is drawn
	// in the rendered 3D scene

	m_basicMeshes->LoadPlaneMesh();
	m_basicMeshes->LoadBoxMesh();
	m_basicMeshes->LoadPrismMesh();
	m_basicMeshes->LoadTaperedCylinderMesh();
	m_basicMeshes->LoadSphereMesh();
	m_basicMeshes->LoadCylinderMesh();
}

/***********************************************************
 *  RenderScene()
 *
 *  This method is used for rendering the 3D scene by
 *  transforming and drawing the basic 3D shapes
 ***********************************************************/
void SceneManager::RenderScene()
{
	m_room.Draw(*this, *m_basicMeshes);
	m_desk.Draw(*this, *m_basicMeshes);
	m_macropad.Draw(*this, *m_basicMeshes);
	m_mousepad.Draw(*this, *m_basicMeshes);
	m_keyboard.Draw(*this, *m_basicMeshes);
	m_tower.Draw(*this, *m_basicMeshes);
	m_mouse.Draw(*this, *m_basicMeshes);
	m_monitor.Draw(*this, *m_basicMeshes);
}
