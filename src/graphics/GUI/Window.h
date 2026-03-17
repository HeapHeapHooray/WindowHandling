#pragma once
#include "BaseWindow.h"
#include "..\Display.h"
class Window : public BaseWindow
{
private:
	inline Window::Window(const char* window_title) { Window(window_title, BORDER_STYLE_DEFAULT); }
	Window::Window(const char* window_title,const BorderStyle style);
	inline Window::Window(const char* window_title,const unsigned int width, const unsigned int height) {
	 Window(window_title, width, height,BORDER_STYLE_DEFAULT);
	}
	Window::Window(const char* window_title, const unsigned int width, const unsigned int height, const BorderStyle style);
public:
	static Window* createPopupWindow(const char* title, const unsigned int width, const unsigned int heigth,Display dísplay);
	static Window* createPopupWindow(const char* title, const unsigned int width, const unsigned int heigth);
	inline static Window* createPopupWindow(const char* title) { return createPopupWindow(title, 500, 500); }
	~Window();
};

