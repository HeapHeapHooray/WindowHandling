#pragma once
#include "..\Contexts\OpenGLContext.h"
#include <gl\GL.h>
#include <gl\GLU.h>
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib,"glu32.lib")

/**
Handles drawing a texture in a viewport, using OpenGL.
**/
class DrawScreenOGL
{
#pragma region Data Members
private:
	GLuint m_texture_id = 0;
	float m_width, m_height, x=0, y=0;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
A DrawScreenOGL큦 constructor.

@param width The DrawScreenOGL큦 width.
@param height The DrawScreenOGL큦 height.
@param xPos The DrawScreenOGL position큦 x coordinate.
@param yPos The DrawScreenOGL position큦 y coordinate.
**/
	DrawScreenOGL(float width, float height, float xPos, float yPos)
	{
		m_width = width;
		m_height = height;
		x = xPos;
		y = yPos;
		glGenTextures(1, &m_texture_id);
	}

/**
A DrawScreenOGL큦 constructor.

@param width The DrawScreenOGL큦 width.
@param height The DrawScreenOGL큦 height.
**/
	DrawScreenOGL(float width,float height)
	{
		DrawScreenOGL(width, height, 0, 0);
	}

/**
DrawScreenOGL큦 destructor.
**/
	~DrawScreenOGL()
	{
		glDeleteTextures(1, &m_texture_id);
	}
#pragma endregion
#pragma region Size and Position
/**
Gets DrawScreenOGL큦 width.

@return DrawScreenOGL큦 width.
**/
	inline float getWidth() { return m_width; }

/**
Gets DrawScreenOGL큦 height.

@return DrawScreenOGL큦 height.
**/
	inline float getHeight() { return m_height; }

/**
Gets DrawScreenOGL position큦 x coordinate.

@return DrawScreenOGL position큦 x coordinate.
**/
	inline float getX() { return x; }

/**
Gets DrawScreenOGL position큦 y coordinate.

@return DrawScreenOGL position큦 y coordinate.
**/
	inline float getY() { return y; }

/**
Sets DrawScreenOGL큦 position.

@param x DrawScreenOGL큦 position큦 new x coordinate.
@param y DrawScreenOGL큦 position큦 new y coordinate. 
**/
	void setPos(float x, float y)
	{
		this->x = x;
		this->y = y;
	}

/**
Sets DrawScreenOGL큦 size.

@param width DrawScreenOGL큦 new width.
@param height DrawScreenOGL큦 new height.
**/
	void setSize(float width, float height)
	{
		m_width = width;
		m_height = height;
	}
#pragma endregion
#pragma region Drawing
public:
/**
Sets texture data.

@param data The texture data.
@param width The texture data width.
@param height The texture data height.
**/
	void setData(const unsigned char* data,unsigned int width,unsigned int height)
	{
		glBindTexture(GL_TEXTURE_2D, m_texture_id);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0,4, width, height, 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, data);

		glBindTexture(GL_TEXTURE_2D, 0);
	}

/**
Draws texture data.
**/
	void draw()
	{
		glBindTexture(GL_TEXTURE_2D, m_texture_id);

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f);
		glVertex2f(x-m_width, y-m_height);
		glTexCoord2f(0.0f, 1.0f);
		glVertex2f(x-m_width,y+m_height);
		glTexCoord2f(1.0f, 1.0f);
		glVertex2f(x+m_width,y+m_height);
		glTexCoord2f(1.0f, 0.0f);
		glVertex2f(x+m_width, y-m_height);
		glEnd();
	}
#pragma endregion
#pragma region Others
/**
Resets a DrawScreenOGL instance to a standard state.
**/
	inline void reset()
	{
		setPos(0.0f, 0.0f);
		setSize(1.0f, 1.0f);
	}
#pragma endregion
};

typedef DrawScreenOGL DrawScreen;