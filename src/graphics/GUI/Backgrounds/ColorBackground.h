#pragma once
#include "Background.h"
#include "..\..\Contexts\OpenGLContext.h"
//#define COLORBACKGROUND_USE_OPENGL
class BaseWindow;

/**
Implements and represents a solid color Background.
**/
class ColorBackground : public Background
{
#pragma region Data Members
private:
#ifdef COLORBACKGROUND_USE_OPENGL
	OpenGLContext m_context;
#endif
	union {
		unsigned long m_color;
		unsigned char color[3];
	};
#pragma endregion
#pragma region Constructors/Destructors
private:
/**
a ColorBackground큦 constructor.

@param r ColorBackground큦 Color큦 red value. [0-255]
@param g ColorBackground큦 Color큦 green value. [0-255]
@param b ColorBackground큦 Color큦 blue value. [0-255]
@param a ColorBackground큦 Color큦 alpha value. [0-255]
**/
	ColorBackground(unsigned char r,unsigned char g,unsigned char b);
public:
/**
ColorBackground큦 destructor.
**/
	~ColorBackground();
#pragma endregion
#pragma region Others
public:
/**
Creates a ColorBackground instance from RGB color values.

@param r Color큦 red value. [0-255]
@param g Color큦 green value. [0-255]
@param b Color큦 blue value. [0-255]
@return A pointer to the created ColorBackground instance.
**/
	static ColorBackground* fromRGB(unsigned char r, unsigned char g, unsigned char b);

/**
Sets ColorBackground큦 color.

@param r The new ColorBackground큦 color큦 red value. [0-255]
@param g The new ColorBackground큦 color큦 green value. [0-255]
@param b The new ColorBackground큦 color큦 blue value. [0-255]
**/
	void setColor(unsigned char r,unsigned char g,unsigned char b);

/**
Sets ColorBackground큦 window.

@param window A pointer to the ColorBackground큦 new window.
**/
	void setWindow(BaseWindow* window);

/**
Updates ColorBackground.
**/
	void update();
#pragma endregion
};

