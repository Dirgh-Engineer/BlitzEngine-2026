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

	public:
		InputSystem() = default;
		~InputSystem();

		InputSystem(const InputSystem&) = delete;
		InputSystem(InputSystem&&) = delete;
		InputSystem& operator=(const InputSystem&) = delete;
		InputSystem& operator=(InputSystem&&) = delete;

		void Initialize(HWND window);
		void Terminate();

		// call once per frame, after the window messages have been processed
		void Update();

		bool IsKeyDown(KeyCode key) const;
		bool IsKeyPressed(KeyCode key) const;	// went down this frame

		bool IsMouseDown(MouseButton button) const;
		bool IsMousePressed(MouseButton button) const;	// went down this frame

		int GetMouseMoveX() const;		// pixels moved since last frame
		int GetMouseMoveY() const;
		float GetMouseMoveZ() const;	// wheel notches since last frame

		int GetMouseScreenX() const;	// position inside the window
		int GetMouseScreenY() const;

		bool IsMouseLeftEdge() const;	// pointer is touching that side of the window
		bool IsMouseRightEdge() const;
		bool IsMouseTopEdge() const;
		bool IsMouseBottomEdge() const;

		void ShowSystemCursor(bool show);
		void SetMouseClipToWindow(bool clip);
		bool IsMouseClipToWindow() const;

		// game pads: player is 0 to 3
		bool IsGamePadConnected(int player) const;
		bool IsAPressed(int player) const;
		bool IsBPressed(int player) const;
		bool IsXPressed(int player) const;
		bool IsYPressed(int player) const;
		bool IsLeftShoulderPressed(int player) const;
		bool IsLeftTriggerPressed(int player) const;
		bool IsRightShoulderPressed(int player) const;
		bool IsRightTriggerPressed(int player) const;
		bool IsDPadUp(int player) const;
		bool IsDPadDown(int player) const;
		bool IsDPadLeft(int player) const;
		bool IsDPadRight(int player) const;
		bool IsLeftThumbStickUp(int player) const;
		bool IsLeftThumbStickDown(int player) const;
		bool IsLeftThumbStickLeft(int player) const;
		bool IsLeftThumbStickRight(int player) const;
		bool IsRightThumbStickUp(int player) const;
		bool IsRightThumbStickDown(int player) const;
		bool IsRightThumbStickLeft(int player) const;
		bool IsRightThumbStickRight(int player) const;
		float GetLeftAnalogX(int player) const;		// -1 to 1, dead zone removed
		float GetLeftAnalogY(int player) const;
		float GetRightAnalogX(int player) const;
		float GetRightAnalogY(int player) const;

	private:
		static LRESULT CALLBACK InputSystemMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

		struct GamePadState
		{
			bool connected = false;
			WORD buttons = 0;
			float leftTrigger = 0.0f;
			float rightTrigger = 0.0f;
			float leftX = 0.0f;
			float leftY = 0.0f;
			float rightX = 0.0f;
			float rightY = 0.0f;
		};

		HWND mWindow = nullptr;
		bool mInitialized = false;

		bool mCurrKeys[512]{};
		bool mPrevKeys[512]{};
		bool mPressedKeys[512]{};

		bool mCurrMouseButtons[3]{};
		bool mPrevMouseButtons[3]{};
		bool mPressedMouseButtons[3]{};

		bool mClipMouseToWindow = false;
		int mCurrMouseX = -1;
		int mCurrMouseY = -1;
		int mPrevMouseX = -1;
		int mPrevMouseY = -1;
		int mMouseMoveX = 0;
		int mMouseMoveY = 0;
		float mMouseWheelAccumulated = 0.0f;
		float mMouseWheel = 0.0f;

		bool mMouseLeftEdge = false;
		bool mMouseRightEdge = false;
		bool mMouseTopEdge = false;
		bool mMouseBottomEdge = false;

		GamePadState mGamePadState[4]{};
	};
}
