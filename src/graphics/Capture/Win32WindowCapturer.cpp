#include <windows.h>
#include "WindowCapturer.h"

static BITMAPINFO get_default_bitmap_info(const unsigned int bitmapWidth,const unsigned int bitmapHeight)
{
	BITMAPINFO bmpInfo = {};

	bmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo.bmiHeader.biBitCount = 32;
	bmpInfo.bmiHeader.biCompression = BI_RGB;
	bmpInfo.bmiHeader.biWidth = bitmapWidth;
	bmpInfo.bmiHeader.biHeight = bitmapHeight;
	bmpInfo.bmiHeader.biSizeImage = 0;
	bmpInfo.bmiHeader.biPlanes = 1;

	return bmpInfo;
}

WindowCapture WindowCapturer::capture(Screen screen, unsigned char* out_buffer)
{
	WindowCapture m_capture = { out_buffer,screen.getWidth(),screen.getHeight(),screen.getNumberOfPixels()*4};

	HDC hdc = GetDC((HWND)screen.getHandler());

	HBITMAP hbmp = CreateCompatibleBitmap(hdc, m_capture.width, m_capture.height);
	HDC memDC = CreateCompatibleDC(NULL);
	HGDIOBJ oldOBJ =SelectObject(memDC, hbmp);

	BitBlt(memDC, 0, 0, m_capture.width, m_capture.height, hdc, screen.getX(), screen.getY(), SRCCOPY);

	ReleaseDC((HWND)screen.getHandler(),hdc);

	BITMAPINFO bmpInfo = get_default_bitmap_info(m_capture.width, m_capture.height);

	if (!GetDIBits(memDC, hbmp, 0, bmpInfo.bmiHeader.biHeight, out_buffer, &bmpInfo, DIB_RGB_COLORS));
	
	SelectObject(memDC, oldOBJ);

	DeleteDC(memDC);
	DeleteObject(hbmp);

	return m_capture;
}

WindowCapture WindowCapturer::capture(std::string windowName)
{
	WindowCapture m_capture = {};

	HWND hwnd = FindWindowA(NULL, &windowName[0]);

	if (hwnd == NULL) return m_capture;

	RECT rect = {};
	GetClientRect(hwnd, &rect);

	Screen screen(hwnd, rect.right - rect.left, rect.bottom - rect.top);

	return capture(screen, changeBuffer());

}