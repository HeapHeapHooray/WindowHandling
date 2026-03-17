#pragma once
#include "Display.h"

class DynamicScreen
{
private:
	void* m_handler;
	float percentage_width, percentage_height, percentage_xOffset, percentage_yOffset;
public:
	DynamicScreen(void* handler, float percentage_width, unsigned int percentage_height) 
	: m_handler(handler), percentage_width(percentage_width),percentage_height(percentage_height),
	percentage_xOffset(0),percentage_yOffset(0){}
	DynamicScreen(Display display) :m_handler(NULL), percentage_width(100), percentage_height(100)
	,percentage_xOffset(0), percentage_yOffset(0) {}
	unsigned int getWidth() const;
	unsigned int getHeight() const;
	unsigned int getX() const;
	unsigned int getY() const;
	inline unsigned int getNumberOfPixels() const { return getWidth()*getHeight(); }
	void* getHandler() { return m_handler; }
};

class StaticScreen
{
private:
	void* m_handler;
	unsigned int m_width,m_height,m_xOffset,m_yOffset;
public:
	StaticScreen(void* handler, unsigned int width, unsigned int height) :m_handler(handler), m_width(width), m_height(height) {}
	StaticScreen(Display display):m_handler(NULL)
	{
		display.getSize(&m_width, &m_height);
		display.getPosition(&m_xOffset, &m_yOffset);
	}
	unsigned int getWidth() const { return m_width; } 
	unsigned int getHeight() const { return m_height; }
	unsigned int getX() const { return m_xOffset; }
	unsigned int getY() const { return m_yOffset; }
	unsigned int getNumberOfPixels() const { return m_width*m_height; }
	void* getHandler() { return m_handler; }
};

typedef StaticScreen Screen;