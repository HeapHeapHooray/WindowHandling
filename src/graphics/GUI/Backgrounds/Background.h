#pragma once
class BaseWindow;

/**
Implements,Represents and Abstracts a native window큦 background.
**/
class Background
{
#pragma region Data Members
protected:
	BaseWindow* m_window;
#pragma endregion
#pragma region Constructors/Destructors
public:
/**
Background큦 destructor.
**/
	virtual ~Background() {}
#pragma endregion
#pragma region Others
public:

/**
Updates background.
**/
	virtual void update() = 0;

/**
Sets Background큦 window.

@param window A pointer to the Background큦 new window.
**/
	virtual void setWindow(BaseWindow* window) = 0;
#pragma endregion
};