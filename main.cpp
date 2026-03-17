#include <windows.h>
#include "src\graphics\GUI\Window.h"
#include "src\graphics\GUI\Button.h"
#include "src\graphics\GUI\BaseWindow.h"
#include "src\graphics\GUI\Backgrounds\ColorBackground.h"
#include "src\graphics\GUI\Backgrounds\BitmapBackground.h"
#include <string>
#include <chrono>
#include <random>
#include <thread>
#include "src\graphics\Contexts\OpenGLContext.h"
#include "src\graphics\Drawing\DrawScreen.h"
#include "src\graphics\Drawing\DirectDraw.h"
#include "src\graphics\Capture\WindowCapturer.h"
#include "src\graphics\Display.h"
void testing2()
{
	while (TRUE); 
}
void testing(Button* bt2)
{
	clock_t start = clock();
	unsigned int fps = 0;
	while (TRUE) {
		double time_elapsed = (clock() - start)/(double)CLOCKS_PER_SEC;
		if (time_elapsed > 1.0)
		{
			if (fps > 75)
			{
				int n = 555;
			}
			fps = 0;
			start = clock();
		}
	//	std::pair<unsigned int, unsigned char*> test_ = ((BitmapBackground*)((bt2)->getBackground()))->test();
		//delete test_.second;
		++fps;
	}
}
static WindowCapture capture;
static WindowCapture capture2;
WindowCapturer windowCapturer;
WindowCapturer windowCapturer2;
static void capture_()
{
	while (TRUE)
	{
		capture = windowCapturer.capture(Screen(System::getPrimaryDisplay()));
		capture2 = windowCapturer2.capture(Screen(System::getDisplays()[0]));
	}
}
static std::pair<std::pair<unsigned int, RECT>, unsigned char*> d;
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE prevInstance, PWSTR pCmdLine, int nCmdShow)
{
	Window* wnd = Window::createPopupWindow("WindowTest");
	Window* wnd2 = Window::createPopupWindow("WindowTest2");
	Button* bt = Button::createNativeButton("Not Pressed", 50, 150);
	Button* bt2 = Button::createButton("Test", 30, 50);
	bt->show();
	srand(time(NULL));
	wnd->show();
	//wnd->setBackground(ColorBackground::fromRGB(0, 255, 120));
	//wnd2->show();
	//wnd->addChild(wnd2);
	wnd->setBorderStyle(BORDER_STYLE_DEFAULT);
	//wnd2->setBorderStyle(BORDER_STYLE_NO_BUTTONS);
	//wnd->setBackground(BitmapBackground::fromPath("rws.bmp"));
	//	wnd2->setSize(500, 500);
	//wnd2->setPosition(0, 0);
	//OpenGLContext* context = new OpenGLContext((HWND)wnd->getHandler());
	MultipleDirectDraw directDraw(wnd);
		directDraw.createDrawScreen(0.5f, 0.5f,-0.5f, -0.5f);
		directDraw.createDrawScreen(0.5f, 0.5f, -0.5f, 0.5f);
		directDraw.createDrawScreen(0.5f, 0.5f,0.5f,0.5f);
		directDraw.createDrawScreen(0.5f, 0.5f, 0.5f, -0.5f);
	//DrawScreenOGL screen(1, 1);
	//wnd->addChild(bt);
	//wnd->setBackground(ColorBackground::fromRGB(0,255,0));
	//wnd->setBackground(BitmapBackground::fromPath("rws.bmp"));
	//bt->show();
	//bt->addChild(bt2);
	//wnd->addChild(bt2);
    //bt->enableBorders(true);
	//bt2->enableBorders(true);
	//bt2->show();
	//bt2->setPosition(0, 0);
	//bt2->setSize(100, 200);
	//bt2->setBackground(BitmapBackground::fromPath("resources\rws.bmp"));

	
	//AllocConsole();
	//HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	//unsigned int written = 0;
//	unsigned char* data = new unsigned char[test_.first];
//	for (unsigned int i = 0; i < test_.first; i++)
//		data[test_.first-i-1] = test_.second[i];
///	FILE* file;
	//fopen_s(&file, "data.txt", "wb");
	//fwrite(test_.second, sizeof(char), test_.first, file);
//	fflush(file);
	//fclose(file);
	//wnd->enableBorders(false);
	MSG msg = {};
	//HBITMAP hbmp;
	//HBITMAP src = (HBITMAP)LoadImage(NULL, L"rws.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
	//BITMAP bmp;
	//GetObject(src, sizeof(bmp), &bmp);
	clock_t start = clock();
	clock_t last_frame = clock();
	unsigned int fps = 0;
	//HDC hdc = GetWindowDC((HWND)wnd->getHandler());
	//HWND wndow = FindWindowA(NULL, "File Explorer");
	//HDC srcDC = GetDC(wndow);//CreateCompatibleDC(NULL);
	//HDC backbuffer = CreateCompatibleDC(NULL);
	//HBITMAP test = CreateCompatibleBitmap(srcDC, wnd->getWidth(), wnd->getHeight());
	//SelectObject(backbuffer, test);
	//StretchBlt(backbuffer, 0, 0, wnd->getWidth(), wnd->getHeight(), srcDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);
	////SelectObject(frontbuffer, test);
	//StretchBlt(hdc, 0, 0, wnd->getWidth(), wnd->getHeight(), backbuffer, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);
	//int dc = SaveDC(hdc);
	//BitBlt(hdc, 0, 0, wnd->getWidth(),wnd->getHeight(), NULL, 0, 0, BLACKNESS);
    //BitBlt(frontbuffer, 0, 0, wnd->getWidth(), wnd->getHeight(), backbuffer, 0, 0, SRCCOPY);
	//HDC wndDC = GetDC(wndow);
	//wnd->drawBitmap(hdc,srcDC);
	int width = 0;
	int height = 0;
	unsigned int counter = 0;
	//data = BitmapBackground::test(counter);
	//std::thread thr(testing,bt2);
	//std::thread thr(testing2);
	//wnd2->setBorderStyle(BORDER_STYLE_DEFAULT);
    //wnd->setTransparency(50);
		if (!wnd->isTopMost())
			wnd->setTopMost();
		clock_t ini = clock();
		//HWND hwnd_ = FindWindowA(NULL, "Second Life");
		std::thread thr(capture_);
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_SIZE)
			{
		  // StretchBlt(frontbuffer, 0, 0, wnd->getWidth(), wnd->getHeight(), backbuffer, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		//wnd->enableClickThrough(TRUE);
		//wnd2->setSize(wnd->getClientWidth(), wnd->getClientHeight());
	    //wnd->setTransparency(50*(sinf((clock()-ini)/(float)CLOCKS_PER_SEC)+1.0f));
		//	test_struct n_data = BitmapBackground::test(hwnd_);
		  //  wnd->getBackground()->update();
			//memcpy_s(ibuffer, n_data.width * 4 * n_data.height, n_data.buffer + n_data.width * 4 * n_data.height / 5 * (counter % 5), n_data.width * 4 * n_data.height/5 );
		      
		        
		
		      directDraw.setViewportSize(wnd->getWidth(), wnd->getHeight());
			  if (counter % 2 == 0)
			  directDraw.getDrawScreen(0)->setData(capture.data, capture.width, capture.height);
			  if (counter % 3 == 0)
			  directDraw.getDrawScreen(1)->setData(capture2.data, capture2.width, capture2.height);
			  if (counter % 5 == 0)
			  directDraw.getDrawScreen(2)->setData(capture.data, capture.width, capture.height);
			  if (counter % 7 == 0)
			  directDraw.getDrawScreen(3)->setData(capture2.data, capture2.width, capture2.height);
			  directDraw.draw();

			//directDraw->setViewportSize(wnd2->getWidth(), wnd2->getHeight());
			//directDraw->setData(n_data.buffer,n_data.width,n_data.height);
			//directDraw->draw();
			//context->drawImage(d.buffer, d.size, d.width, d.height);
			//context->clearColor(0.0f, 0.0f, 0.0f);
			//screen.setData(d.buffer, d.width, d.height);
			//screen.draw();
			//context->swapBuffers();
		//context->draw();
		//delete[] d.second;
		//bt2->setPosition(wnd->getWidth() / 3 + ((cos(counter % 180) + 0.5) / 2)*wnd->getWidth()/3, wnd->getHeight() / 3+((sin(counter%180)+0.5)/2)*wnd->getHeight()/3);
			//width = bt2->getWidth();
			//height = bt2->getHeight();
		//	bt2->getBackground()->update();
			++counter;
			//if (counter > 360) counter = 00;
			if (bt->isPressed())
				bt->setText("Pressed");
			else
				bt->setText("Not Pressed");
		/*std::string bt_text = bt->isPressed() ? "Pressed" : "Not Pressed";
		char* current_text = new char[20];
		GetWindowTextA((HWND)bt->getHandler(), current_text, 20);
		if (bt_text != current_text)
			bt->setText(bt_text);
		delete[] current_text;*/
		double time_elapsed = (clock() - start) / (double)CLOCKS_PER_SEC;
		//wnd->drawBitmap(hdc,srcDC);
		//wnd->getBackground()->draw();
		if (time_elapsed >= 1.0)
		{
			wnd->setText("FPS: " + std::to_string(fps));
			fps = 0;
			start = clock();
		}
		else
		++fps;
	}
	//while (!thr.joinable());
	//thr.join();
   //delete context;
//	delete directDraw;
	delete wnd;
	return 0;
}
