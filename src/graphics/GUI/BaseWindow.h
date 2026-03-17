#pragma once
#include <vector>
#include <map>

#include "..\Commons\common_types.h"
#include "Backgrounds\Background.h"

/**
Specifies The Style of Border used by BaseWindow.
**/
enum BorderStyle
{
	BORDER_STYLE_DEFAULT,BORDER_STYLE_NO_BORDER,BORDER_STYLE_NO_BUTTONS,BORDER_STYLE_CLOSE_BUTTON,
	BORDER_STYLE_NO_MAXIMIZE_BUTTON,BORDER_STYLE_NO_MINIMIZE_BUTTON,BORDER_STYLE_ALL_BUTTONS
};

/**
Represents and Abstracts native event messages.
**/
class WindowEvent
{
private:
	const unsigned long m_data;
public:
	WindowEvent(unsigned long data) : m_data(data) {}
	bool hasPressedRightMouseButton() const;
	bool hasPressedLeftMouseButton() const;
	bool hasReleasedLeftMouseButton() const;
	bool hasReleasedRightMouseButton() const;
	bool isResizing() const;
	bool hasResized() const;
	inline bool changedSize() const { return isResizing() || hasResized(); }
	bool isMoving() const;
	bool hasMoved() const;
	inline bool changedPosition() const { return isMoving() || hasMoved(); }
	bool isInvalid() const;
};

enum SystemStyle
{
	SYSTEM_STYLE_DEFAULT,SYSTEM_STYLE_WINDOW,SYSTEM_STYLE_BUTTON
};

typedef Point WINDOW_POSITION;
typedef WINDOW_POSITION WPOS;

typedef Size WINDOW_SIZE;
typedef WINDOW_SIZE WSIZE;

/**
Represents,Manipulates and Abstracts The Concept of a Window GUI.
**/
class BaseWindow
{
#pragma region Data Members
protected:
	/**
	Stores handles to the native window GUI and instances of BaseWindow.
	**/
	static std::map<const void*,BaseWindow*> windows_table;

	/**
	A Handler to the native window GUI that a instance of BaseWindow represents.
	**/
	void* m_handler;

	Background* m_background = NULL;

	BaseWindow* m_parent=NULL;

	std::vector<BaseWindow*> m_children;
#pragma endregion
#pragma region Destruction
protected:
	/**
	BaseWindow큦 Destructor.
	**/
	virtual ~BaseWindow();

	/**
	Frees BaseWindow큦 resources, destroying it큦 children and updating it큦 parent.
	**/
	void destroy();
#pragma endregion
#pragma region Native Window Creation
protected:
	/**
	Creates a native window GUI.

	@param wnd_title The native window큦 title.
	@param wnd_width The native window큦 width.
	@param wnd_height The native window큦 height.
	@param wnd_style The native window큦 style.
	@param wnd_sys_style The native style of the native window.
	@return A handler to the native window GUI.
	**/
	static void* create_window(const char* wnd_title, const unsigned int wnd_width,
		const unsigned int wnd_height, const BorderStyle wnd_style, const SystemStyle wnd_sys_style);
	/**
	Creates a native window GUI.

	@param wnd_title The native window큦 title.
	@param wnd_width The native window큦 width.
	@param wnd_height The native window큦 height.
	@param wnd_style The native window큦 style.
	@return A handler to the native window GUI.
	**/
	static void* create_window(const char* wnd_title, const unsigned int wnd_width,
	const unsigned int wnd_height,const BorderStyle wnd_style);

	/**
	Creates a native window GUI.

	@param wnd_title The native window큦 title.
	@param wnd_style The native window큦 style.
	@return A handler to the native window GUI.
	**/
	static void* create_window(const char* wnd_title,const BorderStyle wnd_style);

	/**
	Registers a BaseWindow instance with a handler to a native window GUI,storing them in BaseWindow큦 static windows table.

	@param windowHandler A handler to a native window GUI.
	@param window A pointer to a BaseWindow instance.
	**/
    inline static void register_window(void* windowHandler, BaseWindow* window)
	{
		windows_table[windowHandler] = window;
	}

	/**
	Recreates the native window GUI.
	
	@param wnd_class_name The native window큦 new class name.
	@param wnd_title The native window큦 new title.
	@param wnd_style The native window큦 new border style.
	**/
	void recreateWindow(const char* wnd_class_name,const char* wnd_title,const BorderStyle wnd_style);

	/**
	Recreates the native window GUI.

	@param wnd_class_name The native window큦 new class name.
	@param wnd_title The native window큦 new title.
	@param wnd_style The native window큦 new border style.
	**/
	inline void recreateWindow(const std::string& wnd_class_name,const std::string& wnd_title, const BorderStyle wnd_style)
	{
		recreateWindow(&wnd_class_name[0], &wnd_title[0], wnd_style);
	}
#pragma endregion
#pragma region Size and Position
public:
	/**
	Gets native window큦 width.
	
	@return native window큦 width.
	**/
	unsigned long getWidth() const;

    /**
	Gets native window큦 height.
	
	@return native window큦 height.
	**/
	unsigned long getHeight() const;

	/**
	Gets width of native window큦 client.
	
	@return width of native window큦 client.
	**/
	unsigned long getClientWidth() const;

	/**
	Gets height of native window큦 client.
	
	@return height of native window큦 client.
	**/
	unsigned long getClientHeight() const;

	/**
	Gets size of native window큦 client.
	
	@param width A pointer to where client큦 width will be stored.
	@param height A pointer to where client큦 height will be stored.
	**/
	void getClientSize(unsigned int *width, unsigned int *height) const;

	/**
	Gets size of native window큦 client.
	
	@return size of native window큦 client.
	**/
	inline WSIZE getClientSize()
	{
		WSIZE clientSize = {};
		getClientSize(&clientSize.width, &clientSize.height);

		return clientSize;
	}

	/**
	Sets native window큦 size.

	@param size The native window큦 new size.
	**/
	inline void setSize(const WINDOW_SIZE size) { setSize(size.width, size.height); }

	/**
	Sets native window큦 size.
	
	@param width The native window큦 new width.
	@param height The native window큦 new height.
	**/
	void setSize(const unsigned int width,const unsigned int height);

	/**
	Gets native window큦 size.

	@param width A pointer to where native window큦 width will be stored.
	@param height A pointer to where native window큦 height will be stored.
	**/
	void getSize(unsigned int *width, unsigned int *height) const;

	/**
	Gets native window큦 size.
	
	@return native window큦 size.
	**/
	inline WSIZE getSize() const
	{
		WSIZE windowSize = {};
		getSize(&windowSize.width, &windowSize.height);

		return windowSize;
	}

	/**
	Sets native window큦 position.
	
	@param x native window큦 new x coordinate.
	@param y native window큦 new y coordinate.
	**/
	void setPosition(unsigned int x, unsigned int y);

	/**
	Gets native window큦 position.
	
	@param x A pointer to where native window큦 x coordinate will be stored.
	@param y A pointer to where native window큦 y coordinate will be stored.
	**/
	void getPosition(unsigned int *x,unsigned int *y) const;
	/**
	Centralizes display at position.

	@param x Center position큦 x coordinate.
	@param y Center position큦 y coordinate.
	**/
	inline void centralizeAt(unsigned int x,unsigned int y)
	{ 
		WSIZE windowSize = getSize();

		setPosition(x - (windowSize.width*0.5f), y - (windowSize.height*0.5f));
	}

	/**
	Centralizes display at position.

	@param pos Center position.
	**/
	inline void centralizeAt(WINDOW_POSITION pos) { centralizeAt(pos.x, pos.y); }

	/**
	Gets native window큦 position.
	
	@return native window큦 position.
	**/
	inline WPOS getPosition() const
	{
		WPOS windowPos = {};
		getPosition(&windowPos.x, &windowPos.y);

		return windowPos;
	}
#pragma endregion
#pragma region Hierarchy
protected:
	/**
	Sets BaseWindow큦 parent.
	
	@param parent A pointer to BaseWindow큦 new parent.
	**/
	void setParent(BaseWindow* parent);
public:
	/**
	Adds a child to BaseWindow.
	
	@param child A pointer to BaseWindow큦 new child.
	**/
	void addChild(BaseWindow* child);

	/**
	Removes a BaseWindow큦 child.
	
	@param child A pointer to a BaseWindow큦 child.
	**/
	void removeChild(const BaseWindow* child) 
	{
		for (unsigned int i = 0; i < m_children.size();i++)
			if (m_children[i] == child)
			{
				m_children.erase(m_children.begin() + i);
				return;
			}
	}
#pragma endregion
#pragma region Visibility
public: 
	/**
	Shows native window GUI.
	**/
	void show();

	/**
	Hides native window GUI.
	**/
	void hide();

	/**
	Checks if native window is visible.
	
	@return TRUE if native window is visible or FALSE otherwise.
	**/
	bool isVisible();
#pragma endregion
#pragma region Style
public:
	/**
	Sets BaseWindow큦 border style.
	
	@param style BaseWindow큦 new border style.
	**/
	inline void setBorderStyle(const BorderStyle style) { recreateWindow(getClassName(), getText(), style); }

	/**
	Sets native window GUI as top-most (above others that are not top-most).
	**/
	void setTopMost();
	/**
	Checks if native window GUI is top-most.
	
	@return TRUE if native window GUI is top-most or FALSE otherwise.**/
	bool isTopMost() const;

	/**
	Enable click inputs to stop interacting with the native window and are able to interact with the background.
	
	@param enable if TRUE click interactions are switched to the background or FALSE otherwise.
	**/
	void enableClickThrough(const bool enable);

	/**
	WP-WARNING: Doesnt work in Child Windows in Windows큦 versions below Windows 8.
	Sets native window GUI transparency.
	
	@param transparency native window큦 new transparency. [0% - 100%]
	**/
	void setTransparency(const float& transparency);
#pragma endregion
#pragma region Event Handling
protected:
	virtual void onEvent(const WindowEvent& windowEvent) {}
public:
	inline static void HandleEvent(BaseWindow* window, const WindowEvent& windowEvent)
	{
		if (windowEvent.isResizing())
		{
			Background* bk = window->getBackground();
			if (bk != NULL) bk->update();
		}

		window->onEvent(windowEvent);
	}
#pragma endregion
#pragma region Others
public:
	/**
	Sets native window큦 text.
	
	@param text native window큦 new text.
	**/
	inline void setText(const std::string& text) { setText(&text[0]); }
	/**
	Sets native window큦 text.

	@param text native window큦 new text.
	**/
	void setText(const char* text);

	/**
	Gets native window큦 text.
	
	@return native window큦 text.
	**/
	std::string getText() const;

	/**
	Gets native window큦 class name.
	
	@return native window큦 class name.
	**/
	std::string getClassName() const;

	/**
	Sets BaseWindow큦 background.
	
	@param background A pointer to BaseWindow큦 new background.
	**/
	void setBackground(Background* background);

	/**
	Gets BaseWindow큦 Background.
	
	@return A pointer to BaseWindow큦 Background.
	**/
	Background* getBackground() { return m_background; }
	
	/**
	Gets BaseWindow큦 parent.
	
	@return A pointer to BaseWindow큦 parent.
	**/
	BaseWindow* getParent() { return m_parent; }

	/**
	Gets the BaseWindow instance that represents a native window큦 handler.
	
	@param handler A native window큦 handler.
	@return A pointer to the BaseWindow instance that represents the native window큦 handler.
	**/
	inline static BaseWindow* GetBaseWindow(const void* handler) { return windows_table[handler]; }

	/**
	Gets BaseWindow큦 handler to the native window GUI that it represents.
	
	@return The handler to the native window GUI that the BaseWindow instance represents.
	**/
	void* getHandler() { return m_handler; }
#pragma endregion
};

