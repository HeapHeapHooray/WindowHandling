#pragma once
#include <string>
#include "Commons\common_types.h"

typedef Point DISPLAY_POSITION;
typedef Size DISPLAY_SIZE;

/**
Represents,Implements and Abstracts a Display Device.
**/
class Display
{
#pragma region Data Members
private:
	unsigned int m_width, m_height;
	unsigned int m_xPos, m_yPos;
	std::string m_displayName;
	bool primaryDisplay;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
A Display큦 constructor.

@param width Display큦 width.
@param height Display큦 height.
@param xPos Display큦 x coordinate.
@param yPos Display큦 y coordinate.
@param primaryDisplay TRUE if Display is System큦 primary display, or FALSE otherwise.
@param displayName Display큦 name.
@return A Display instance.
**/
	Display(unsigned int width, unsigned int height, unsigned int xPos, unsigned int yPos,bool primaryDisplay,
	const char* displayName) :
    m_width(width), m_height(height), m_xPos(xPos), m_yPos(yPos), primaryDisplay(primaryDisplay),
	m_displayName(displayName){}
#pragma endregion
#pragma region Size and Position
public:

	/**
	Gets Display큦 width.

	@return Display큦 width.
	**/
	inline unsigned int getWidth() { return m_width; }

	/**
	Gets Display큦 height.

	@return Display큦 height.
	**/
	inline unsigned int getHeight() { return m_height; }

	/**
	Gets Display큦 size.

    @param width A pointer to where display큦 width will be stored.
	@param height A pointer to where display큦 height will be stored.
	**/
	inline void getSize(unsigned int *width, unsigned int *height)
	{
		*width = m_width;
		*height = m_height;
	}

	/**
	Gets Display큦 size.

	@return Display큦 size.
	**/
	inline DISPLAY_SIZE getSize() { return DISPLAY_SIZE{ m_width,m_height }; }

	/**
	Gets Display큦 position.

	@param x A pointer to where Display큦 x coordinate will be stored.
	@param y A pointer to where Display큦 y coordinate will be stored.
	**/
	inline void getPosition(unsigned int *x, unsigned int *y)
	{
		*x = m_xPos;
		*y = m_yPos;
	}

	/**
	Gets Display큦 position.

	@return Display큦 position.
	**/
	inline DISPLAY_POSITION getPosition() { return DISPLAY_POSITION{ m_xPos,m_yPos }; }

	/**
	Gets Display큦 center position.

	@param x A pointer to where Display큦 center x coordinate will be stored.
	@param y A pointer to where Display큦 center y coordinate will be stored.
	**/
	inline void getCenterPosition(unsigned int *x, unsigned int *y)
	{
		*x = m_xPos + (m_width*0.5f);
		*y = m_yPos + (m_height*0.5f);
	}

	/**
	Gets Display큦 center position.

	@return Display큦 center position.
	**/
	inline DISPLAY_POSITION getCenterPosition() 
	{ 
		return DISPLAY_POSITION{ m_xPos + (unsigned int)(m_width*0.5f),m_yPos + (unsigned int)(m_height*0.5f) }; 
	}
#pragma endregion
#pragma region Others
public:

	/**
	Checks if Display is System큦 primary display.

	@return TRUE if Display is System큦 primary display, or FALSE otherwise.
	**/
	inline bool isPrimaryDisplay() { return primaryDisplay; }

	/**
	Gets Display큦 name.

	@return Display큦 name.
	**/
	inline std::string getDisplayName() { return m_displayName; }
#pragma endregion
};

