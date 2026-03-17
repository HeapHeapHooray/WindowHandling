#include <windows.h>
#include "Screen.h"


static RECT get_HDC_rect(HDC hdc)
{
	HWND hwnd = WindowFromDC(hdc);

	RECT rect = {};
	GetWindowRect(hwnd, &rect);

	return rect;
}

unsigned int DynamicScreen::getWidth() const
{
	RECT rect = get_HDC_rect((HDC)m_handler);

	return ((rect.right - rect.left)*percentage_width)/100.0f;
}

unsigned int DynamicScreen::getHeight() const
{
	RECT rect = get_HDC_rect((HDC)m_handler);

	return ((rect.bottom - rect.top)*percentage_height) / 100.0f;
}

unsigned int DynamicScreen::getX() const
{
	RECT rect = get_HDC_rect((HDC)m_handler);

	return (rect.left*percentage_xOffset) / 100.0f;
}

unsigned int DynamicScreen::getY() const
{
	RECT rect = get_HDC_rect((HDC)m_handler);

	return (rect.top*percentage_yOffset) / 100.0f;
}