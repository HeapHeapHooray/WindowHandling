#include "..\..\..\system\Commons\native_commons.h"
#include "BitmapBackground.h"
#include <windows.h>

/*TODO: Make multi-platform, implementing a platform specific function unsigned char* loadBitmap(const char* bitmap_file_path) 
and a platform specific procedure fillWithImageData(unsigned char* image_data)*/


/**
NOTE: Unused!
**/
void stretchBltDraw(BaseWindow* window, HBITMAP hbmp)
{
	HWND hwnd = (HWND)window->getHandler();
	HDC hdc = GetDC(hwnd);
	HDC bitmapDC = CreateCompatibleDC(hdc);
	BITMAP bmp;
	GetObject(hbmp, sizeof(bmp), &bmp);
	SelectObject(bitmapDC, hbmp);

	SetStretchBltMode(hdc, HALFTONE);
	StretchBlt(hdc, 0, 0, window->getClientWidth(), window->getClientHeight(), bitmapDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);

	DeleteObject(bitmapDC);
	ReleaseDC(hwnd, hdc);
}

#pragma region Constructors/Destructors
BitmapBackground::~BitmapBackground()
{
#ifdef BITMAPBACKGROUND_USE_OPENGL
	delete m_directDraw;
#endif
DeleteObject((HBITMAP)m_handler);
}
#pragma endregion
#pragma region Others
void BitmapBackground::update()
{
#ifdef BITMAPBACKGROUND_USE_OPENGL
	m_directDraw->setViewportSize(m_window->getClientWidth(), m_window->getClientHeight());
	m_directDraw->draw();
#else
	HWND hwnd = (HWND)m_window->getHandler();
	HDC hdc = GetDC(hwnd);
	HDC bitmapDC = CreateCompatibleDC(hdc);
	BITMAP bmp;
	GetObject(m_bitmap, sizeof(bmp), &bmp);
	SelectObject(bitmapDC, m_bitmap);

	SetStretchBltMode(hdc, HALFTONE);
	StretchBlt(hdc, 0, 0, m_window->getWidth(), m_window->getHeight(), bitmapDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);

	DeleteObject(bitmapDC);
	ReleaseDC(hwnd,hdc);
#endif
}
BitmapBackground* BitmapBackground::fromPath(const char* path)
{
	HINSTANCE hinstance = (HINSTANCE)&__ImageBase;
	
	BitmapBackground* bitmapBackground = new BitmapBackground();
	
	bitmapBackground->m_handler = (HBITMAP)LoadImageA(hinstance, path, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	
	return bitmapBackground;
}
void BitmapBackground::setWindow(BaseWindow* window)
{
	m_window = window;
#ifdef BITMAPBACKGROUND_USE_OPENGL
	HWND hwnd = (HWND)m_window->getHandler();
	HDC hdc = GetDC(hwnd);
	HDC bitmapDC = CreateCompatibleDC(hdc);
	BITMAP bmp;
	GetObject((HBITMAP)m_handler, sizeof(bmp), &bmp);
	SelectObject(bitmapDC, (HBITMAP)m_handler);

	SetStretchBltMode(hdc, HALFTONE);

	/**
	Draws first BitmapBackground´s frame, this way there is a background image while OpenGL is loading.
	**/
	StretchBlt(hdc, 0, 0, m_window->getClientWidth(), m_window->getClientHeight(), bitmapDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);

	const unsigned int size = bmp.bmWidthBytes*bmp.bmHeight;
	unsigned char* buffer = new unsigned char[size + 1];
	memset(buffer, 0, size + 1);

	BITMAPINFO bmpInfo = { 0 };
	bmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo.bmiHeader.biBitCount = 32;
	bmpInfo.bmiHeader.biHeight = bmp.bmHeight;
	bmpInfo.bmiHeader.biWidth = bmp.bmWidth;
	bmpInfo.bmiHeader.biPlanes = 1;
	bmpInfo.bmiHeader.biCompression = BI_RGB;

	if (0 == GetDIBits(bitmapDC, (HBITMAP)m_handler, 0, bmpInfo.bmiHeader.biHeight, buffer, &bmpInfo, DIB_RGB_COLORS));
	DeleteObject(bitmapDC);
	ReleaseDC(hwnd, hdc);

	delete m_directDraw;
	m_directDraw = new DirectDraw(window);
	m_directDraw->setData(buffer, bmpInfo.bmiHeader.biWidth, bmpInfo.bmiHeader.biHeight);
	delete[] buffer;
#endif
}
#pragma endregion