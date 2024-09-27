////////////////////////////////////////////////////////////////////////////////////////////
// DEPRECATED                                                                             //
// A PLACEHOLDER IMPLEMENTATION FOR WINDOWS APPLICATION, REPLACED BY GLFW                 //
////////////////////////////////////////////////////////////////////////////////////////////

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		window_application.cpp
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

namespace
{
    // lambda function for exit confirmation
    auto confirmExit = [](HWND hWnd) -> void
    { 
        if (MessageBox(hWnd, L"Are you sure you want to exit?", L"Exit", MB_OKCANCEL) == IDOK)
        {
            PostQuitMessage(0);
        }
    };

    // Window callbacks
    LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
            case WM_DESTROY:
                PostQuitMessage(0);
                break;

            case WM_KEYDOWN:
                switch(wParam)    
                {
                    case VK_ESCAPE:
                        confirmExit(hWnd);
                        break;
                }
                break;

            case WM_CLOSE:
                confirmExit(hWnd);
                break;

            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
        }

        return 0;
    }
}

bool Window::WindowApplication::LoadConfig(std::wstring const& configFilePath)
{
    WCHAR fileHeader[]{ L"WindowSettings" };
    WCHAR buffer[256];
    DWORD bufferSize = sizeof(buffer) / sizeof(WCHAR);
    
    // Load window class name	
    GetPrivateProfileStringW(fileHeader, L"className", L"DefaultWindowClass", buffer,
        bufferSize, configFilePath.c_str());
    windowClassName_ = buffer;
    
    // Load window name
    GetPrivateProfileStringW(fileHeader, L"windowName", L"DefaultWindowApplication", buffer,
        bufferSize, configFilePath.c_str());
    windowTitle_ = buffer;
    
    // Load window dimensions
    width_ = GetPrivateProfileInt(fileHeader, L"windowWidth", 800, configFilePath.c_str());
    height_ = GetPrivateProfileInt(fileHeader, L"windowHeight", 600, configFilePath.c_str());
    
    // Return true if configuration was successfully loaded
    return (windowClassName_ != L"DefaultWindowClass" && windowTitle_ != L"DefaultWindowApplication");
}

bool Window::WindowApplication::Initialise(HINSTANCE hInstance, int nCmdShow)
{
    hInstance_ = hInstance;

    // Default application parameters
    if (windowClassName_.empty() || windowTitle_.empty())
    {
        windowClassName_ = L"DefaultWindowClass";
        windowTitle_ = L"DefaultWindowApplication";
        width_ = 800;
        height_ = 600;
    }

    // Create window handle
    windowHandle_ = CreateWindowW(windowClassName_.c_str(), windowTitle_.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, width_, height_, nullptr, nullptr, hInstance, nullptr);

    SetWindowLong(windowHandle_, GWL_STYLE, GetWindowLong(windowHandle_, GWL_STYLE) & ~WS_MAXIMIZEBOX 
        & ~WS_SIZEBOX);

    if (!windowHandle_)
    {
        return false;
    }

    ShowWindow(windowHandle_, nCmdShow);
    UpdateWindow(windowHandle_);

    return true;
}

ATOM Window::WindowApplication::RegisterWindowClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, IDI_WINLOGO);
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
    wcex.lpszMenuName = IDI_WINLOGO;
    wcex.lpszClassName = windowClassName_.c_str();
    wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_WINLOGO);

    return RegisterClassExW(&wcex);
}

bool Window::WindowApplication::Run()
{
    while (PeekMessage(&windowMessage_, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&windowMessage_);
        DispatchMessage(&windowMessage_);

        if (windowMessage_.message == WM_QUIT)
        {
            return false;
        }
    }
 
    return true;
}

void Window::WindowApplication::Terminate()
{
    // Destroy window handle
    if (windowHandle_)
    {
        DestroyWindow(windowHandle_);
        windowHandle_ = nullptr;
    }

    // Unregister window class
    UnregisterClass(windowClassName_.c_str(), hInstance_);
}

int Window::WindowApplication::GetWindowWidth() const
{
    return width_;
}

int Window::WindowApplication::GetWindowHeight() const
{
    return height_;
}
