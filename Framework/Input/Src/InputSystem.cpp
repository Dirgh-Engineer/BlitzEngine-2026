#include "Precompiled.h"
#include "InputSystem.h"
#include <windowsx.h>

using namespace BlitzEngine::Input;

namespace
{
    std::unique_ptr<InputSystem> sInputSystem;
    BlitzEngine::Core::WindowMessageHandler sWindowMessageHandler;
    constexpr unsigned MouseKeys[] = { VK_LBUTTON, VK_RBUTTON, VK_MBUTTON };
}

void InputSystem::StaticInitialize(HWND window)
{
    sInputSystem = std::make_unique<InputSystem>();
    sInputSystem->mWindow = window;
    sWindowMessageHandler.Hook(window, InputSystemMessageHandler);
}

void InputSystem::StaticTerminate()
{
    sWindowMessageHandler.Unhook();
    if (sInputSystem && GetCapture() == sInputSystem->mWindow)
        ReleaseCapture();
    sInputSystem.reset();
}

InputSystem* InputSystem::Get()
{
    return sInputSystem.get();
}

LRESULT CALLBACK InputSystem::InputSystemMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (sInputSystem)
        sInputSystem->ProcessMessage(message, wParam, lParam);
    return sWindowMessageHandler.ForwardMessage(window, message, wParam, lParam);
}

void InputSystem::SetButton(unsigned code, bool down)
{
    if (code < mDown.size())
    {
        mPendingPressed[code] |= down && !mDown[code];
        mDown[code] = down;
    }
}

void InputSystem::ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
    case WM_KEYUP: case WM_SYSKEYUP:
        SetButton(static_cast<unsigned>(wParam), message == WM_KEYDOWN || message == WM_SYSKEYDOWN);
        break;
    case WM_LBUTTONDOWN: case WM_LBUTTONUP:
        SetButton(VK_LBUTTON, message == WM_LBUTTONDOWN);
        break;
    case WM_RBUTTONDOWN: case WM_RBUTTONUP:
        SetButton(VK_RBUTTON, message == WM_RBUTTONDOWN);
        break;
    case WM_MBUTTONDOWN: case WM_MBUTTONUP:
        SetButton(VK_MBUTTON, message == WM_MBUTTONDOWN);
        break;
    case WM_MOUSEMOVE:
    {
        POINT next{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        if (mHasMouse)
        {
            mPendingMove.x += next.x - mMouse.x;
            mPendingMove.y += next.y - mMouse.y;
        }
        mMouse = next;
        mHasMouse = true;
        RECT bounds{};
        if (GetClientRect(mWindow, &bounds))
        {
            mMouseLeftEdge = next.x <= 0;
            mMouseTopEdge = next.y <= 0;
            mMouseRightEdge = next.x >= bounds.right - 1;
            mMouseBottomEdge = next.y >= bounds.bottom - 1;
        }
        break;
    }
    case WM_MOUSEWHEEL:
        mPendingWheel += GET_WHEEL_DELTA_WPARAM(wParam);
        break;
    case WM_ACTIVATEAPP:
        if (wParam)
            SetCapture(mWindow);
        else if (GetCapture() == mWindow)
            ReleaseCapture();
        if (wParam)
            break;
        [[fallthrough]];
    case WM_KILLFOCUS:
        mDown.fill(false);
        mPendingPressed.fill(false);
        mPendingMove = {};
        mPendingWheel = 0;
        mHasMouse = false;
        mMouseLeftEdge = mMouseRightEdge = mMouseTopEdge = mMouseBottomEdge = false;
        break;
    }
}

void InputSystem::Update()
{
    mPressed = mPendingPressed;
    mPendingPressed.fill(false);
    mMouseMove = mPendingMove;
    mPendingMove = {};
    mWheel = mPendingWheel;
    mPendingWheel = 0;
}

bool InputSystem::IsKeyDown(KeyCode key) const
{
    const auto index = static_cast<unsigned>(key);
    return index < mDown.size() && mDown[index];
}

bool InputSystem::IsKeyPressed(KeyCode key) const
{
    const auto index = static_cast<unsigned>(key);
    return index < mPressed.size() && mPressed[index];
}

bool InputSystem::IsMouseDown(MouseButton button) const
{
    const auto index = static_cast<unsigned>(button);
    return index < ARRAYSIZE(MouseKeys) && mDown[MouseKeys[index]];
}

bool InputSystem::IsMousePressed(MouseButton button) const
{
    const auto index = static_cast<unsigned>(button);
    return index < ARRAYSIZE(MouseKeys) && mPressed[MouseKeys[index]];
}
