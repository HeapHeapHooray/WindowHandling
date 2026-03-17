#include "Window.h"
#include "Backgrounds\Background.h"
#include <iostream>


Window* Window::createPopupWindow(const char* title, const unsigned int width, const unsigned int height, Display display)
{
	Window* window = new Window(title, width, height, BORDER_STYLE_NO_BORDER);
	unsigned int x, y;
	display.getCenterPosition(&x, &y);
	window->centralizeAt(display.getCenterPosition());
	return window;
}

Window* Window::createPopupWindow(const char* title,const unsigned int width,const unsigned int height)
{
	Window* window = new Window(title,width,height,BORDER_STYLE_NO_BORDER);
	return window;
}
Window::Window(const char* window_title, const unsigned int width, const unsigned int height, const BorderStyle style)
{
	m_handler = create_window(window_title, width, height, style);
	register_window(m_handler, this);
}
Window::Window(const char* window_title,const BorderStyle style)
{
	m_handler = create_window(window_title, style);
	register_window(m_handler, this);
}
Window::~Window()
{
	destroy();
}
