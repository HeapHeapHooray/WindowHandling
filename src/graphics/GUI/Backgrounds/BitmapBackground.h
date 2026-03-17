#pragma once
#include "Background.h"
#include "..\..\Drawing\DirectDraw.h"
#define BITMAPBACKGROUND_USE_OPENGL

/**
Implements and represents a bitmap image background.
**/
class BitmapBackground : public Background
{
#pragma region Data Members
private:
#ifdef BITMAPBACKGROUND_USE_OPENGL
	DirectDraw* m_directDraw = NULL;
#endif
	void* m_handler;
#pragma endregion
#pragma region Constructors/Destructors
private:
/**
A BitmapBackground큦 constructor.
**/
	BitmapBackground() {}
public:
/**
BitmapBackground큦 destructor.
**/
	~BitmapBackground();
#pragma endregion
#pragma region Others
public:
/**
Updates BitmapBackground.
**/
	void update();

/**
Sets BitmapBackground큦 window.

@param window A pointer to the BitmapBackground큦 new window.
**/
	void setWindow(BaseWindow* window);

/**
Creates a BitmapBackground instance from a path to a bitmap file.

@param path Path to the bitmap file.
@return A pointer to the created BitmapBackground instance.
**/
	static BitmapBackground* fromPath(const char* path);
#pragma endregion
};

