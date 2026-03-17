#include "OpenGLContext.h"
#include <windows.h>
#include <gl\GL.h>
#include <gl\GLU.h>
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib,"glu32.lib")

#pragma region Context
void OpenGLContext::releaseContext()
{
	wglMakeCurrent(NULL, NULL);
	wglDeleteContext((HGLRC)m_context);
	//ReleaseDC(WindowFromDC((HDC)m_screen.getHandler()),(HDC)m_screen.getHandler());
}
void OpenGLContext::setContextWindow(BaseWindow* window)
{
	releaseContext();

	m_handler = GetDC((HWND)window->getHandler());
	HDC drawingToHDC = (HDC)m_handler;

	PIXELFORMATDESCRIPTOR pfd = { 0 };
	pfd.dwFlags = PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER | PFD_DRAW_TO_WINDOW;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 24;
	pfd.cDepthBits = 32;
	
	const int pf = ChoosePixelFormat(drawingToHDC, &pfd);
	SetPixelFormat(drawingToHDC, pf, &pfd);

	m_context = wglCreateContext(drawingToHDC);

	setActive();

	glEnable(GL_TEXTURE_2D);
}
bool OpenGLContext::isActive()
{
	return wglGetCurrentContext() == (HGLRC)m_context;
}
void OpenGLContext::setActive()
{
	wglMakeCurrent((HDC)m_handler, (HGLRC)m_context);
}
#pragma endregion
#pragma region OpenGL
void OpenGLContext::enableVsync(bool enable)
{
	typedef BOOL(APIENTRY *PWGLSWAPINTERVALPROC) (int);
	PWGLSWAPINTERVALPROC wglSwapIntervalEXT = 0;

	wglSwapIntervalEXT = (PWGLSWAPINTERVALPROC)wglGetProcAddress("wglSwapIntervalEXT");

	wglSwapIntervalEXT(enable);
}

void OpenGLContext::setViewportSize(unsigned int width, unsigned int height)
{
	glViewport(0, 0, width, height);
}

void OpenGLContext::swapBuffers()
{
	SwapBuffers((HDC)m_handler);
}
void OpenGLContext::clearColor(float r, float g, float b, float a)
{
	glClearColor(r, g, b, a);
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
}
#pragma endregion