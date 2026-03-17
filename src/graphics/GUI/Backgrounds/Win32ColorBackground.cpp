#include "ColorBackground.h"
#include "..\BaseWindow.h"
#include <Windows.h>

/*TODO: Make multiple platform creating a platform specific procedure like "fillColor(BaseWindow* window,unsigned char r,unsigned
char g, unsigned char b);*/

#pragma region Constructors/Destructors
ColorBackground::ColorBackground(unsigned char r,unsigned char g,unsigned char b)
{
	m_color = RGB(r, g, b);
	m_window = NULL;
}
ColorBackground::~ColorBackground()
{
}
#pragma endregion
#pragma region Others
void ColorBackground::setColor(unsigned char r, unsigned char g, unsigned char b)
{
	color[0] = r;
	color[1] = g;
	color[2] = b;
}
void ColorBackground::setWindow(BaseWindow* window)
{
	m_window = window;
#ifdef COLORBACKGROUND_USE_OPENGL 
	m_context.setContextWindow((HWND)m_window->getHandler()); 
#endif
}
void ColorBackground::update() 
{
#ifdef COLORBACKGROUND_USE_OPENGL
	m_context.setViewportSize(m_window->getWidth(), m_window->getHeight());
	m_context.clearColor(color[0]/(float)255,color[1]/(float)255,color[2]/(float)255);
	m_context.swapBuffers();
#else
	HWND hwnd = (HWND)m_window->getHandler();
	HDC hdc = GetDC(hwnd);
	HBRUSH brush = CreateSolidBrush(m_color);
	RECT rect;

	GetClientRect(hwnd, &rect);
	FillRect(hdc, &rect, brush);
	DeleteObject(brush);
	ReleaseDC(hwnd, hdc);
#endif
}
ColorBackground* ColorBackground::fromRGB(unsigned char r, unsigned char g, unsigned char b)
{
	return new ColorBackground(r, g, b);
}
#pragma endregion
