/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		window_application.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the WindowApplication class for 
			managing a Windows application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "window_application.hpp"

//===================//
//  DEFINITIONS
//===================//

// Anonymous namespace
namespace
{
	LRESULT WINAPI messageHandler(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
			case WM_DESTROY:
				PostQuitMessage(0);
				return 0;
		}

		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}
}

Engine::WindowApplication::Config::Config()
	: className(), windowName(), width(800), height(600)
{
}

Engine::WindowApplication::Config::Config(std::wstring const& className,
	std::wstring const& windowName, int width, int height)
	: className(className), windowName(windowName), width(width), height(height)
{

}

bool Engine::WindowApplication::Config::load(std::wstring const& filePath)
{
	WCHAR fileHeader[]{ L"WindowSettings" };
	WCHAR buffer[256];
	DWORD bufferSize = sizeof(buffer) / sizeof(WCHAR);

	// Load window class name	
	GetPrivateProfileStringW(fileHeader, L"className", L"DefaultWindowClass", buffer, 
		bufferSize, filePath.c_str());
	className = buffer;

	// Load window name
	GetPrivateProfileStringW(fileHeader, L"windowName", L"DefaultWindowApplication", buffer, 
		bufferSize, filePath.c_str());
	windowName = buffer;

	// Load window dimensions
	width = GetPrivateProfileInt(fileHeader, L"windowWidth", 800, filePath.c_str());
	height = GetPrivateProfileInt(fileHeader, L"windowHeight", 600, filePath.c_str());

	// Return true if configuration was successfully loaded
	return (className != L"DefaultWindowClass" && windowName != L"DefaultWindowApplication");
}

bool Engine::WindowApplication::init(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
	LPWSTR lpCmdLine, int nShowCmd, Config const& config)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	width = config.width;
	height = config.height;
	windowName = config.windowName;

	// Setup window rect
	RECT fullWinRect = { 0, 0, width, height };
	AdjustWindowRect(&fullWinRect, WS_OVERLAPPEDWINDOW, FALSE);

	// Setup window class
	windowClass = WNDCLASS{};
	windowClass.lpfnWndProc = messageHandler;
	windowClass.hInstance = hInstance;
	windowClass.lpszClassName = config.className.c_str();

	// Register window class
	if (!RegisterClass(&windowClass)) 
	{
		MessageBox(nullptr, L"Window Class Registration Failed!", L"Error", MB_ICONERROR);
		return false;
	}

	// Create window
	windowHandle = CreateWindow
	(
		config.className.c_str(),
		config.windowName.c_str(),
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		fullWinRect.right - fullWinRect.left,
		fullWinRect.bottom - fullWinRect.top,
		GetDesktopWindow(),
		nullptr,
		hInstance,
		nullptr
	);

	if (windowHandle == nullptr)
	{
		MessageBox(nullptr, L"Window Creation Failed!", L"Error", MB_ICONERROR);
		return false;
	}

	// Show window
	ShowWindow(windowHandle, nShowCmd);

	// Successful initialisation
	return true;
}

void Engine::WindowApplication::frameStart()
{
	lastFrameTime = std::chrono::high_resolution_clock::now();
}

void Engine::WindowApplication::frameEnd()
{
	std::chrono::high_resolution_clock::time_point currentFrameTime = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> frameDuration = currentFrameTime - lastFrameTime;
	deltaTime = frameDuration.count();
	frameRate = 1.0 / deltaTime;
}

bool Engine::WindowApplication::run()
{
	MSG msg;

	while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);

		if (msg.message == WM_QUIT)
		{
			return false;
		}
	}

	return true;
}

void Engine::WindowApplication::terminate()
{
	// Destroy window handle
	if (windowHandle) 
	{
		DestroyWindow(windowHandle);
		windowHandle = nullptr;
	}

	// Unregister window class
	UnregisterClass(windowClass.lpszClassName, windowClass.hInstance);
}

void Engine::WindowApplication::appendWindowTitle(std::wstring const& appendText)
{
	SetWindowText(windowHandle, (windowName + appendText).c_str());
}

int Engine::WindowApplication::getWidth() const
{
	return width;
}

int Engine::WindowApplication::getHeight() const
{
	return height;
}

double Engine::WindowApplication::getFrameRate() const
{
	return frameRate;
}

double Engine::WindowApplication::getDeltaTime() const
{
	return deltaTime;
}
