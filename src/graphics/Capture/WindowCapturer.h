#pragma once
#include <string>
#include "..\..\system\system.h"
#include "..\Screen.h"

struct WindowCapture
{
	unsigned char* data;
	unsigned int width;
	unsigned int height;
	unsigned int size;
};

class WindowCapturer
{
private:
	unsigned char *buf1, *buf2;
	bool selected_buffer = false;
	inline unsigned char* changeBuffer() { return (selected_buffer = !selected_buffer) ? buf2 : buf1; }
public:
	WindowCapturer() 
	{
		Screen virtualScreen = System::getVirtualScreen();
		buf1 = new unsigned char[virtualScreen.getNumberOfPixels()*4];
		buf2 = new unsigned char[virtualScreen.getNumberOfPixels()*4];
	}
	WindowCapture capture(std::string windowName);
	WindowCapture capture(Screen screen) { return capture(screen, changeBuffer()); }
	static WindowCapture capture(Screen screen, unsigned char* out_buffer);
};
