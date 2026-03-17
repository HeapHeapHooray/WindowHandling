#include "Button.h"

Button::Button(const char* window_title,unsigned int width,unsigned int height,const SystemStyle style)
{
	m_handler = create_window(window_title, width, height, BORDER_STYLE_NO_BORDER,style);
	register_window(m_handler, this);
}

Button::~Button()
{
	destroy();
}
