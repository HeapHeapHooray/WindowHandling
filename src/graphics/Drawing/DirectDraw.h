#pragma once
#include "..\Contexts\OpenGLContext.h"
#include "DrawScreen.h"

/**
Handles direct image data drawing using OpenGL.
**/
class DirectDrawOGL
{
#pragma region Data Members
private:
	OpenGLContext m_context;
	DrawScreen m_drawScreen;
	float r, g, b, a;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
A DirectDrawOGL Constructor.

@param drawingToWindow The window that DirectDrawOGL will draw in.
**/
	DirectDrawOGL(BaseWindow* drawingToWindow) : m_context(drawingToWindow), m_drawScreen(1, 1) {}

#pragma endregion
#pragma region Size and Position
public:
/**
Sets DirectDrawOGL DrawScreen큦 position.

@param x DirectDrawOGL DrawScreen큦 position큦 new x coordinate.
@param y DirectDrawOGL DrawScreen큦 position큦 new y coordinate.
**/
	inline void setPos(float x, float y) { m_drawScreen.setPos(x, y); }

/**
Sets DirectDrawOGL DrawScreen큦 Size.

@param width DirectDrawOGL DrawScreen큦 new width.
@param height DirectDrawOGL DrawScreen큦 new height.
**/
	inline void setSize(float width, float height) { m_drawScreen.setSize(width, height); }

/**
Gets DirectDrawOGL DrawScreen큦 width.

@return DirectDrawOGL DrawScreen큦 width.
**/
	inline float getWidth() { return m_drawScreen.getWidth(); }

/**
Gets DirectDrawOGL DrawScreen큦 height.

@return DirectDrawOGL DrawScreen큦 height.
**/
	inline float getHeight() { return m_drawScreen.getHeight(); }

/**
Gets DirectDrawOGL DrawScreen큦 position큦 x coordinate.

@return DirectDrawOGL DrawScreen큦 position큦 x coordinate.
**/
	inline float getX() { return m_drawScreen.getX(); }

/**
Gets DirectDrawOGL DrawScreen큦 position큦 y coordinate.

@return DirectDrawOGL DrawScreen큦 position큦 y coordinate.
**/
	inline float getY() { return m_drawScreen.getY(); }
#pragma endregion
#pragma region Drawing
public:
/**
Sets DirectDrawOGL image data.

@param data DirectDrawOGL큦 new image data.
@param width Image data큦 width.
@param height Image data큦 height.
**/
	inline void setData(const unsigned char* data, unsigned int width, unsigned int height) { m_drawScreen.setData(data, width, height); }
	
/**
Sets Drawing window큦 background color.

@param r Background color큦 red value. [0.0-1.0]
@param g Background color큦 green value. [0.0-1.0]
@param b Background color큦 blue value. [0.0-1.0]
@param a Background color큦 alpha value. [0.0-1.0]
**/
	void setBackgroundColor(float r, float g, float b, float a)
	{
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}

/**
Sets Drawing window큦 background color.

@param r Background color큦 red value. [0.0-1.0]
@param g Background color큦 green value. [0.0-1.0]
@param b Background color큦 blue value. [0.0-1.0]
**/
	inline void setBackgroundColor(float r, float g, float b) { setBackgroundColor(r, g, b, 1.0f); }

/**
Sets viewport큦 size.

@param width Viewport큦 new width.
@param height Viewport큦 new height.
**/
	inline void setViewportSize(unsigned int width, unsigned int height) { m_context.setViewportSize(width, height); }

/**
Draws Image data.
**/
	void draw()
	{
		m_context.clearColor(r, g, b, a);
		m_drawScreen.draw();
		m_context.swapBuffers();
	}
#pragma endregion
#pragma region Others
public:
/**
Resets DirectDrawOGL to a standard state.
**/
	inline void reset() { m_drawScreen.reset(); }
#pragma endregion
};

typedef DirectDrawOGL DirectDraw;

#include <vector>

/**
Handles direct image data drawing with multiple DrawScreens, using OpenGL.
**/
class MultipleDirectDrawOGL
{
#pragma region Data Members
private:
	OpenGLContext m_context;
	std::vector<DrawScreen*> m_drawScreens;
	float r, g, b, a;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
A MultipleDirectDrawOGL Constructor.

@param drawingToWindow The window that MultipleDirectDrawOGL will draw in.
**/
	MultipleDirectDrawOGL(BaseWindow* drawingToWindow) :m_context(drawingToWindow) {}

/**
MultipleDirectDrawOGL Destructor.
**/
	~MultipleDirectDrawOGL() 
	{
		for (unsigned int i = 0; i < m_drawScreens.size(); i++) delete m_drawScreens[i];
	}
#pragma endregion
#pragma region DrawScreens
public:
/**
Adds a DrawScreen to a MultipleDirectDrawOGL instance.

@param drawScreen The DrawScreen that will be added.
**/
	inline void addDrawScreen(DrawScreen* drawScreen) { m_drawScreens.push_back(drawScreen); }

/**
Creates a DrawScreen in a MultipleDirectDrawOGL instance.

@param width New DrawScreen큦 width.
@param height New DrawScreen큦 height.
@param xPos New DrawScreen position큦 x coordinate.
@param yPos New DrawScreen position큦 y coordinate.
@return A pointer to the created DrawScreen.
**/
	inline DrawScreen* createDrawScreen(float width, float height, float xPos, float yPos)
	{
		DrawScreen* drawScreen = new DrawScreen(width, height, xPos, yPos);

		m_drawScreens.push_back(drawScreen);

		return drawScreen;
	}

/**
Gets the DrawScreen specified by the index parameter.

@param index The index of the DrawScreen.
@result A pointer to the DrawScreen specified by the index parameter.
**/
	inline DrawScreen* getDrawScreen(const unsigned int index) { return index < m_drawScreens.size() ? m_drawScreens[index] : m_drawScreens[0]; }
	
/**
Removes the DrawScreen specified by the index parameter.

@param index The index of the DrawScreen.
@result TRUE if the DrawScreen was removed sucessfully, or FALSE otherwise.
**/
	bool removeDrawScreen(const unsigned int index)
	{ 
		if (index < m_drawScreens.size())
		{
			delete m_drawScreens[index];

			m_drawScreens.erase(m_drawScreens.begin() + index);
			return true;
		}
		
		return false;
	}

/**
Gets MultipleDirectDrawOGL instance큦 DrawScreens.

@return A pointer to the MultipleDirectDrawOGL instance큦 DrawScreens.
**/
	inline std::vector<DrawScreen*>* getDrawScreens() { return &m_drawScreens; }
#pragma endregion
#pragma region Drawing
public:
/**
Sets Drawing window큦 background color.

@param r Background color큦 red value. [0.0-1.0]
@param g Background color큦 green value. [0.0-1.0]
@param b Background color큦 blue value. [0.0-1.0]
@param a Background color큦 alpha value. [0.0-1.0]
**/
	void setBackgroundColor(float r, float g, float b, float a)
	{
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}

/**
Sets Drawing window큦 background color.

@param r Background color큦 red value. [0.0-1.0]
@param g Background color큦 green value. [0.0-1.0]
@param b Background color큦 blue value. [0.0-1.0]
**/
	inline void setBackgroundColor(float r, float g, float b) { setBackgroundColor(r, g, b, 1.0f); }

/**
Sets viewport큦 size.

@param width Viewport큦 new width.
@param height Viewport큦 new height.
**/
	inline void setViewportSize(unsigned int width, unsigned int height) { m_context.setViewportSize(width, height); }

/**
Draws multiple DrawScreens.
**/
	void draw()
	{
		m_context.clearColor(r, g, b, a);
		for (unsigned int i = 0; i < m_drawScreens.size(); i++) m_drawScreens[i]->draw();
		m_context.swapBuffers();
	}
#pragma endregion
};

typedef MultipleDirectDrawOGL MultipleDirectDraw;
