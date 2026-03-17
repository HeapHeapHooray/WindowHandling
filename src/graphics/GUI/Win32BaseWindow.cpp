#include "..\..\system\Commons\native_commons.h"
#include "BaseWindow.h"
#include "Backgrounds\Background.h"
#define CLASS_NAME_MAX_SIZE 256
std::map<const void*, BaseWindow*> BaseWindow::windows_table;

namespace NativeProcedures //NOTE: Should be Handled in Application ?
{
	static WNDPROC buttonProcedure = 0;
}


#pragma region Window Procedure
static void default_procedure(HWND hwnd, UINT uMsg)
{
	BaseWindow* wnd = BaseWindow::GetBaseWindow(hwnd);

	if (wnd != NULL) BaseWindow::HandleEvent(wnd, WindowEvent(uMsg));
}
LRESULT CALLBACK window_procedure(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	default_procedure(hwnd, uMsg);
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
LRESULT CALLBACK native_button_procedure(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	default_procedure(hwnd, uMsg);
	return CallWindowProc(NativeProcedures::buttonProcedure, hwnd, uMsg, wParam, lParam);
}
#pragma endregion
#pragma region Window Event
bool WindowEvent::isInvalid() const
{
	return (m_data == 0) ? true : false;
}
bool WindowEvent::hasPressedRightMouseButton() const
{
	return m_data==WM_RBUTTONDOWN;
}
bool WindowEvent::hasPressedLeftMouseButton() const
{
	return m_data==WM_LBUTTONDOWN;
}
bool WindowEvent::hasReleasedLeftMouseButton() const
{
	return m_data == WM_LBUTTONUP;
}
bool WindowEvent::hasReleasedRightMouseButton() const
{
	return m_data == WM_RBUTTONUP;
}
bool WindowEvent::isResizing() const
{
	return m_data==WM_SIZE;
}
bool WindowEvent::hasResized() const
{
	return m_data==WM_SIZE;
}
bool WindowEvent::isMoving() const
{
	return m_data==WM_MOVING;
}
bool WindowEvent::hasMoved() const
{
	return m_data==WM_MOVE;
}
#pragma endregion

#pragma region Style
namespace DefaultStyle {
enum Style { WINDOW_BASE_STYLE = (WS_CLIPCHILDREN | WS_CLIPSIBLINGS),
		     DEFAULT_BORDER_STYLE = WS_OVERLAPPEDWINDOW };
}
inline static DWORD get_style(const HWND handler)
{
	return GetWindowLongPtr(handler, GWL_STYLE);
}
inline static DWORD get_ex_style(const HWND handler)
{
	return GetWindowLongPtr(handler, GWL_EXSTYLE);
}
inline static void set_style(const HWND handler, const DWORD style)
{
	SetWindowLongPtr(handler, GWL_STYLE,style);
}
inline static void set_ex_style(const HWND handler, const DWORD ex_style)
{
	SetWindowLongPtr(handler, GWL_EXSTYLE,ex_style);
}
inline static void add_style(const HWND handler,const DWORD style)
{
	set_style(handler,get_style(handler) | style);
}
inline static void add_ex_style(const HWND handler, const DWORD ex_style)
{
	set_ex_style(handler,get_ex_style(handler) | ex_style);
}
inline static void remove_style(const HWND handler, const DWORD style)
{
	set_style(handler, get_style(handler) & (~style));
}
inline static void remove_ex_style(const HWND handler, const DWORD ex_style)
{
	set_ex_style(handler, get_ex_style(handler) & (~ex_style));
}

static DWORD interpret_style(const BorderStyle style)
{
	DWORD wndStyle = DefaultStyle::WINDOW_BASE_STYLE;
	switch (style)
	{
	case BORDER_STYLE_NO_BORDER:
		wndStyle |= WS_POPUP;
		break;
    case BORDER_STYLE_NO_BUTTONS:
		wndStyle |= WS_THICKFRAME;
		break;
	case BORDER_STYLE_CLOSE_BUTTON:
		wndStyle |= WS_THICKFRAME | WS_SYSMENU;
		break;
	case BORDER_STYLE_NO_MINIMIZE_BUTTON:
		wndStyle |= WS_THICKFRAME | WS_SYSMENU | WS_MAXIMIZEBOX;
		break;
	case BORDER_STYLE_NO_MAXIMIZE_BUTTON:
		wndStyle |= WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX;
		break;
	case BORDER_STYLE_ALL_BUTTONS:
		wndStyle |= WS_OVERLAPPEDWINDOW;
		break;
	default:
		wndStyle |= DefaultStyle::DEFAULT_BORDER_STYLE;
		break;
	}
	
	return wndStyle;
}
void BaseWindow::enableClickThrough(const bool enable)
{
	if (enable)
		add_ex_style((HWND)m_handler, WS_EX_TRANSPARENT);
	else
		remove_ex_style((HWND)m_handler, WS_EX_TRANSPARENT);
}
void BaseWindow::setTransparency(const float& transparency)
{
	if (transparency == 0)
	{
		remove_ex_style((HWND)m_handler, WS_EX_LAYERED);
		return;
	}

	add_ex_style((HWND)m_handler, WS_EX_LAYERED);

	const unsigned char opacity = transparency >= 100.0f ? 0 : (255 - (255 * transparency) / 100);

	SetLayeredWindowAttributes((HWND)m_handler, 0, opacity, LWA_ALPHA);
}
void BaseWindow::setTopMost()
{
	SetWindowPos((HWND)m_handler, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}
bool BaseWindow::isTopMost() const
{
	return get_ex_style((HWND)m_handler)&WS_EX_TOPMOST;
}
#pragma endregion
#pragma region Size and Position
inline void set_window_pos(const HWND handler, const unsigned int x, const unsigned int y)
{
	SetWindowPos(handler, NULL,x,y, 0, 0, SWP_NOSIZE);
}
inline void set_window_pos(const HWND handler,const WPOS position)
{
	set_window_pos(handler, position.x, position.y);
}
inline void set_window_size(const HWND handler, const unsigned int width, const unsigned int height)
{
	SetWindowPos(handler, NULL, 0, 0,width,height, (SWP_NOREPOSITION | SWP_NOMOVE));
}
inline void set_window_size(const HWND handler, const WSIZE size)
{
	set_window_size(handler, size.width, size.height);
}

void BaseWindow::getPosition(unsigned int *x,unsigned int *y) const
{
	RECT wndRect = {};
	GetWindowRect((HWND)m_handler, &wndRect);

	*x = wndRect.left;
	*y = wndRect.top;
}
void BaseWindow::getSize(unsigned int *width, unsigned int *height) const
{
	RECT wndRect = {};
	GetWindowRect((HWND)m_handler,&wndRect);

	*width = wndRect.right - wndRect.left;
	*height = wndRect.bottom - wndRect.top;
}
void BaseWindow::getClientSize(unsigned int *width, unsigned int *height) const
{
	RECT wndRect = {};
	GetClientRect((HWND)m_handler, &wndRect);

	*width = wndRect.right - wndRect.left;
	*height = wndRect.bottom - wndRect.top;
}
void BaseWindow::setPosition(const unsigned int x,const unsigned int y)
{
	set_window_pos((HWND)m_handler,x,y);
}
void BaseWindow::setSize(const unsigned int width,const unsigned int height)
{
	set_window_size((HWND)m_handler, width, height);
}
unsigned long BaseWindow::getWidth() const
{
	RECT rect; 
	GetWindowRect((HWND)m_handler, &rect);  

	return rect.right - rect.left;
}
unsigned long BaseWindow::getHeight() const
{
	RECT rect; 
	GetWindowRect((HWND)m_handler, &rect); 

	return rect.bottom - rect.top;
}
unsigned long BaseWindow::getClientWidth() const
{
	RECT rect; 
	GetClientRect((HWND)m_handler, &rect);  

	return rect.right - rect.left;
}
unsigned long BaseWindow::getClientHeight() const
{
	RECT rect; 
	GetClientRect((HWND)m_handler, &rect); 

	return rect.bottom - rect.top;
}
#pragma endregion
#pragma region Native Window Creation
inline void reg_window_class(const HINSTANCE hInstance,const char* wnd_class_name)
{
	const size_t wnd_class_name_size = strnlen_s(wnd_class_name, CLASS_NAME_MAX_SIZE + 1);
	wchar_t* wchar_wnd_class_name = new wchar_t[wnd_class_name_size + 1];
	size_t out = 0;
	/* Writes wnd_class_name in wchar_wnd_class_name (char array to wchar array).*/
	mbstowcs_s(&out, wchar_wnd_class_name, wnd_class_name_size + 1, wnd_class_name, wnd_class_name_size);

	WNDCLASS wndClass = {};

	wndClass.hInstance = hInstance;
	wndClass.lpszClassName = wnd_class_name;
	wndClass.lpfnWndProc = window_procedure;

	RegisterClass(&wndClass);

	delete[] wchar_wnd_class_name;
}

void* native_create_window(const char* wnd_class_name,const char* wnd_title,const unsigned int wnd_width,
const unsigned int wnd_height,const BorderStyle wnd_style)
{
const HINSTANCE hInstance = (HINSTANCE)&__ImageBase;

reg_window_class(hInstance,wnd_class_name);

return CreateWindowA(wnd_class_name,wnd_title,interpret_style(wnd_style),
		CW_USEDEFAULT, CW_USEDEFAULT,wnd_width,wnd_height, NULL, NULL, hInstance, NULL);
}

void* native_create_window_no_reg(const char* wnd_class_name, const char* wnd_title, const unsigned int wnd_width,
	const unsigned int wnd_height, const BorderStyle wnd_style)
{
	const HINSTANCE hInstance = (HINSTANCE)&__ImageBase;

	return CreateWindowA(wnd_class_name, wnd_title, interpret_style(wnd_style),
		CW_USEDEFAULT, CW_USEDEFAULT, wnd_width, wnd_height, NULL, NULL, hInstance, NULL);
}

void* native_create_window_no_reg(const char* wnd_class_name, const char* wnd_title, const BorderStyle wnd_style)
{
	return native_create_window_no_reg(wnd_class_name, wnd_title, CW_USEDEFAULT, CW_USEDEFAULT, wnd_style);
}

void* BaseWindow::create_window(const char* wnd_title, const unsigned int wnd_width,
const unsigned int wnd_height, const BorderStyle wnd_style)
{
	return native_create_window("CustomWindow", wnd_title, wnd_width, wnd_height, wnd_style);
}

void* BaseWindow::create_window(const char* wnd_title, const unsigned int wnd_width,
const unsigned int wnd_height, const BorderStyle wnd_style, const SystemStyle wnd_sys_style)
{
	switch (wnd_sys_style)
	{
	case SYSTEM_STYLE_BUTTON:
	{
		void* handler =  native_create_window_no_reg("Button", wnd_title, wnd_width, wnd_height, wnd_style);
		WNDPROC proc = (WNDPROC)SetWindowLongPtr((HWND)handler, GWLP_WNDPROC, (LONG)native_button_procedure);
		if (!NativeProcedures::buttonProcedure) NativeProcedures::buttonProcedure = proc;
		return handler;
	}
	}
	return native_create_window("CustomWindow", wnd_title, wnd_width, wnd_height, wnd_style);
}

void* BaseWindow::create_window(const char* wnd_title, const BorderStyle wnd_style)
{
	return create_window(wnd_title, CW_USEDEFAULT, CW_USEDEFAULT, wnd_style);
}

void BaseWindow::recreateWindow(const char* wnd_class_name, const char* wnd_title, const BorderStyle wnd_style)
{
	const HWND new_window = (HWND)native_create_window_no_reg(wnd_class_name, wnd_title,wnd_style);

	if (m_parent != NULL) SetParent(new_window, (HWND)m_parent->getHandler());

	set_window_size(new_window, getSize());
	set_window_pos(new_window, getPosition());

	for (unsigned int i = 0; i < m_children.size(); i++)
	{
		/*To prevent child´s position and size from changing after setting the new parent window
		they are saved and restored in the end of the loop.*/
		const WPOS childPos = m_children[i]->getPosition();
		const WSIZE childSize = m_children[i]->getSize();

		SetParent((HWND)m_children[i]->getHandler(), new_window);

		m_children[i]->setSize(childSize.width, childSize.height);
		m_children[i]->setPosition(childPos.x, childPos.y);
	}
	/*Checks if window is visible before destroying it.*/
	const bool wasVisible = isVisible();

	windows_table.erase(m_handler);

	DestroyWindow((HWND)m_handler);

	register_window(new_window, this);
	m_handler = new_window;


	if(m_background!=NULL) m_background->setWindow(this);

	if (wasVisible) show();
}
#pragma endregion
#pragma region Destruction
BaseWindow::~BaseWindow()
{
	destroy();
}
void BaseWindow::destroy()
{
	delete m_background;

	for (unsigned int i = 0; i < m_children.size(); i++)
		delete m_children[i];

	if (m_parent != NULL) m_parent->removeChild(this);

	windows_table.erase(m_handler);

	DestroyWindow((HWND)m_handler);
}
#pragma endregion
#pragma region Hierarchy
void BaseWindow::setParent(BaseWindow* parent)
{
	if (m_parent != NULL) m_parent->removeChild(this);

	SetParent((HWND)m_handler, (HWND)parent->getHandler());
	m_parent = parent;
}
void BaseWindow::addChild(BaseWindow* child)
{
	add_style((HWND)m_handler, WS_CHILD);

	child->setParent(this);
	m_children.push_back(child);
}
#pragma endregion
#pragma region Visibility
void BaseWindow::show()
{
	ShowWindow((HWND)m_handler, SW_SHOW);

	if(m_background!=NULL) m_background->update();
}
void BaseWindow::hide()
{
	ShowWindow((HWND)m_handler, SW_HIDE);
}
bool BaseWindow::isVisible()
{
	return IsWindowVisible((HWND)m_handler);
}
#pragma endregion
#pragma region Others
std::string BaseWindow::getClassName() const
{
	char* data = new char[CLASS_NAME_MAX_SIZE + 1];

	GetClassNameA((HWND)m_handler, (LPSTR)data, CLASS_NAME_MAX_SIZE);

	const unsigned int classNameSize = strnlen_s(data, CLASS_NAME_MAX_SIZE + 1);

	std::string className;
	className.assign(data, classNameSize + 1);

	delete[] data;

	return className;
}
std::string BaseWindow::getText() const
{
	const unsigned int textSize = GetWindowTextLengthA((HWND)m_handler);
	std::string text(textSize+1,'\0');

	GetWindowTextA((HWND)m_handler,(LPSTR)&text[0], textSize+1);

	return text;
}
void BaseWindow::setText(const char* text)
{
	const std::string currentText = getText();
	if (strncmp(&currentText[0], text, currentText.size()))
	SetWindowTextA((HWND)m_handler, (LPCSTR)text);
}
void BaseWindow::setBackground(Background* background)
{
	delete m_background; 

	m_background = background; 
	m_background->setWindow(this);
	m_background->update();
}
#pragma endregion
