#pragma once
#include "BaseWindow.h"
class Button : public BaseWindow
{
private:
	bool is_pressed = false;
	Button(const char* window_title,unsigned int width,unsigned int height,const SystemStyle style);
	Button(const char* window_title) { Button(window_title, 300, 150,SYSTEM_STYLE_DEFAULT); }
protected:
	void onEvent(const WindowEvent& windowEvent)
	{
		if (windowEvent.hasPressedLeftMouseButton()) press();
		else if(windowEvent.hasReleasedLeftMouseButton()) release();
	}
public:
	void press() { is_pressed = true; }
	void release() { is_pressed = false; }
	bool isPressed() { return is_pressed; }
	static Button* createButton(const char* title) { return new Button(title); }
	static Button* createButton(const char* title, const unsigned int width, const unsigned int height) { return new Button(title, width, height,SYSTEM_STYLE_DEFAULT); }
	static Button* createNativeButton(const char* title, const unsigned int width, const unsigned int height)
	{
		return new Button(title, width, height, SYSTEM_STYLE_BUTTON);
	}
	~Button();

};

