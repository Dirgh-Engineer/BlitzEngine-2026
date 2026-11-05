#pragma once
#include "InputTypes.h"

namespace BlitzEngine::Input
{
    class InputSystem final
    {
    public:
        static void StaticInitialize(HWND window);
        static void StaticTerminate();
        static InputSystem* Get();

        void Update();
        bool IsKeyDown(KeyCode key) const;
        bool IsKeyPressed(KeyCode key) const;
        bool IsMouseDown(MouseButton button) const;
        bool IsMousePressed(MouseButton button) const;
        int GetMouseScreenX() const { return mMouse.x; }
        int GetMouseScreenY() const { return mMouse.y; }
        int GetMouseMoveX() const { return mMouseMove.x; }
        int GetMouseMoveY() const { return mMouseMove.y; }
        int GetMouseMoveZ() const { return mWheel; }
        bool IsMouseLeftEdge() const { return mMouseLeftEdge; }
        bool IsMouseRightEdge() const { return mMouseRightEdge; }
        bool IsMouseTopEdge() const { return mMouseTopEdge; }
        bool IsMouseBottomEdge() const { return mMouseBottomEdge; }

    private:
        static LRESULT CALLBACK InputSystemMessageHandler(HWND, UINT, WPARAM, LPARAM);
        void SetButton(unsigned code, bool down);
        void ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam);

        HWND mWindow = nullptr;
        std::array<bool, 256> mDown{};
        std::array<bool, 256> mPendingPressed{};
        std::array<bool, 256> mPressed{};
        POINT mMouse{};
        POINT mMouseMove{};
        bool mHasMouse = false;
        bool mMouseLeftEdge = false;
        bool mMouseRightEdge = false;
        bool mMouseTopEdge = false;
        bool mMouseBottomEdge = false;
        POINT mPendingMove{};
        int mWheel = 0;
        int mPendingWheel = 0;
    };
}
