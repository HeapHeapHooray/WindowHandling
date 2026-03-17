#pragma once
#include <vector>
#include "..\graphics\Display.h"
#include "..\graphics\Screen.h"

/**
Implements and Organizes functions and procedures related to the Operational System.
**/
namespace System
{
	/**
	Gets a Screen that represents the whole virtual screen.

	@return a Screen that represents the whole virtual screen.
	**/
	Screen getVirtualScreen(); 

	/**
	Gets the system큦 number of displays.

	@return the system큦 number of displays.
	**/
	unsigned int getNumberOfDisplays();

	/**
	Gets the system큦 displays.

	@return the system큦 displays.
	**/
	std::vector<Display> getDisplays();

	/**
	Gets the system큦 primary display.

	@return the system큦 primary display.
	**/
	static Display getPrimaryDisplay()
	{
		std::vector<Display> displays = getDisplays();

		for (unsigned int i = 0; i < displays.size(); i++) 
		if (displays[i].isPrimaryDisplay()) return displays[i];

		return Display(0, 0, 0, 0, false, "");
	}

	/**
	Searches for a window that its text matches with the param windowText.

	@param windowText The text of the window being searched.
	@return A Screen that represents the found window.
	**/
	Screen searchWindowByText(const char* windowText);
}
