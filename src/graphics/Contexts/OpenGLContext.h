#pragma once
#include "..\Screen.h"
#include "..\GUI\BaseWindow.h"

/**
Represents,Abstracts and Implements an OpenGL Context.
**/
class OpenGLContext {
#pragma region Data Members
private:
	void* m_context;
	void* m_handler;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
An OpenGLContext Constructor.

@param drawingToWindow The window that the OpenGL Context will be set.
**/
	OpenGLContext(BaseWindow* drawingToWindow)
	{
		setContextWindow(drawingToWindow);
		enableVsync(false);
	}

	~OpenGLContext()
	{
		releaseContext();
	}
#pragma endregion 
#pragma region Context
private:
/**
Releases OpenGL Context.
**/
	void releaseContext();

public:
/**
Sets OpenGL Context큦 new window.

@param window OpenGL Context큦 new window.
**/
	void setContextWindow(BaseWindow* window);

/**
Checks if the OpenGL Context is active.

@return TRUE if the OpenGL Context is active, or FALSE otherwise.
**/
	bool isActive();

/**
Sets the OpenGL Context as active.
**/
	void setActive();

/**
Swaps Context Window큦 buffers.
**/
	void swapBuffers();
#pragma endregion
#pragma region OpenGL
public:
/**
Clears Context Window with specified color.

@param r Color큦 red value. [0.0-1.0]
@param g Color큦 green value. [0.0-1.0]
@param b Color큦 blue value. [0.0-1.0]
@param a Color큦 alpha value. [0.0-1.0]
**/
	void clearColor(float r, float g, float b, float a);

/**
Clears Context Window with specified color.

@param r Color큦 red value. [0.0-1.0]
@param g Color큦 green value. [0.0-1.0]
@param b Color큦 blue value. [0.0-1.0]
**/
	inline void clearColor(float r, float g, float b) { clearColor(r, g, b, 1.0f); }

/**
Enables/Disables V-sync.

@param enable if TRUE V-sync is enabled, or FALSE otherwise.
**/
	void enableVsync(bool enable);

/**
Sets OpenGL Viewport큦 size.

@param width OpenGL Viewport큦 new width.
@param height OpenGL Viewport큦 new height.
**/
	void setViewportSize(unsigned int width, unsigned int height);
#pragma endregion
};


