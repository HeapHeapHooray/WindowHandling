#include <windows.h>
#include "system.h"


Screen System::getVirtualScreen()
{
	return Screen(NULL, GetSystemMetrics(SM_CXVIRTUALSCREEN), GetSystemMetrics(SM_CYVIRTUALSCREEN));
}

unsigned int System::getNumberOfDisplays()
{
	return GetSystemMetrics(SM_CMONITORS);
}

BOOL CALLBACK windows_monitor_enum_procedure(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor,LPARAM dwData)
{
	MONITORINFOEXA monitorInfo = {};
	monitorInfo.cbSize = sizeof(MONITORINFOEXA);

	if(!GetMonitorInfoA(hMonitor,&monitorInfo)) return FALSE;

	RECT monitorRect = monitorInfo.rcMonitor;

	Display display(monitorRect.right - monitorRect.left, monitorRect.bottom - monitorRect.top,
		monitorRect.left, monitorRect.top, monitorInfo.dwFlags == MONITORINFOF_PRIMARY,
		monitorInfo.szDevice);

	((std::vector<Display>*)dwData)->push_back(display);

	return TRUE;
}


std::vector<Display> System::getDisplays()
{
	std::vector<Display> displays;

	if (!EnumDisplayMonitors(NULL, NULL, windows_monitor_enum_procedure, (LONG_PTR)&displays));

	return displays;
}
