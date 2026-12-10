#include "Precompiled.h"
#include "InputSystem.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Input;

namespace
{
	std::unique_ptr<InputSystem> sInputSystem;
	Core::WindowMessageHandler sMessageHandler;
}

void InputSystem::StaticInitialize(HWND window)
{
	ASSERT(sInputSystem == nullptr, "InputSystem: already initialized");
	sInputSystem = std::make_unique<InputSystem>();
	sInputSystem->Initialize(window);
}

void InputSystem::StaticTerminate()
{
	if (sInputSystem != nullptr)
	{
		sInputSystem->Terminate();
		sInputSystem.reset();
	}
}

InputSystem* InputSystem::Get()
{
	ASSERT(sInputSystem != nullptr, "InputSystem: not initialized");
	return sInputSystem.get();
}

InputSystem::~InputSystem()
{
	ASSERT(!mInitialized, "InputSystem: Terminate must be called first");
}

void InputSystem::Initialize(HWND window)
{
	mWindow = window;
	sMessageHandler.Hook(window, InputSystem::InputSystemMessageHandler);
	mInitialized = true;
}

void InputSystem::Terminate()
{
	if (mInitialized)
	{
		ClipCursor(nullptr);
		sMessageHandler.Unhook();
		mInitialized = false;
	}
	mWindow = nullptr;
}

void InputSystem::Update()
{
	ASSERT(mInitialized, "InputSystem: not initialized");

	for (int i = 0; i < 512; ++i)
	{
		mPressedKeys[i] = mCurrKeys[i] && !mPrevKeys[i];
		mPrevKeys[i] = mCurrKeys[i];
	}

	for (int i = 0; i < 3; ++i)
	{
		mPressedMouseButtons[i] = mCurrMouseButtons[i] && !mPrevMouseButtons[i];
		mPrevMouseButtons[i] = mCurrMouseButtons[i];
	}

	mMouseMoveX = mCurrMouseX - mPrevMouseX;
	mMouseMoveY = mCurrMouseY - mPrevMouseY;
	mPrevMouseX = mCurrMouseX;
	mPrevMouseY = mCurrMouseY;

	mMouseWheel = mMouseWheelAccumulated;
	mMouseWheelAccumulated = 0.0f;

	// which sides of the window is the pointer touching?
	RECT client{};
	GetClientRect(mWindow, &client);
	mMouseLeftEdge = (mCurrMouseX <= client.left);
	mMouseRightEdge = (mCurrMouseX >= client.right - 1);
	mMouseTopEdge = (mCurrMouseY <= client.top);
	mMouseBottomEdge = (mCurrMouseY >= client.bottom - 1);

	if (mClipMouseToWindow)
	{
		POINT corners[2] = { { client.left, client.top }, { client.right, client.bottom } };
		ClientToScreen(mWindow, &corners[0]);
		ClientToScreen(mWindow, &corners[1]);
		const RECT clip{ corners[0].x, corners[0].y, corners[1].x, corners[1].y };
		ClipCursor(&clip);
	}

	// game pads
	for (DWORD player = 0; player < 4; ++player)
	{
		GamePadState& state = mGamePadState[player];
		XINPUT_STATE raw{};
		if (XInputGetState(player, &raw) != ERROR_SUCCESS)
		{
			state = GamePadState{};
			continue;
		}

		auto stick = [](SHORT value, SHORT deadZone)
		{
			const float magnitude = std::abs(static_cast<float>(value));
			if (magnitude <= static_cast<float>(deadZone))
			{
				return 0.0f;
			}
			const float scaled = (magnitude - static_cast<float>(deadZone)) / (32767.0f - static_cast<float>(deadZone));
			return (value < 0) ? -scaled : scaled;
		};

		state.connected = true;
		state.buttons = raw.Gamepad.wButtons;
		state.leftTrigger = static_cast<float>(raw.Gamepad.bLeftTrigger) / 255.0f;
		state.rightTrigger = static_cast<float>(raw.Gamepad.bRightTrigger) / 255.0f;
		state.leftX = stick(raw.Gamepad.sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
		state.leftY = stick(raw.Gamepad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
		state.rightX = stick(raw.Gamepad.sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
		state.rightY = stick(raw.Gamepad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
	}
}

bool InputSystem::IsKeyDown(KeyCode key) const
{
	return mCurrKeys[static_cast<uint32_t>(key) & 0x1FF];
}

bool InputSystem::IsKeyPressed(KeyCode key) const
{
	return mPressedKeys[static_cast<uint32_t>(key) & 0x1FF];
}

bool InputSystem::IsMouseDown(MouseButton button) const
{
	return mCurrMouseButtons[static_cast<uint32_t>(button)];
}

bool InputSystem::IsMousePressed(MouseButton button) const
{
	return mPressedMouseButtons[static_cast<uint32_t>(button)];
}

int InputSystem::GetMouseMoveX() const { return mMouseMoveX; }
int InputSystem::GetMouseMoveY() const { return mMouseMoveY; }
float InputSystem::GetMouseMoveZ() const { return mMouseWheel; }

int InputSystem::GetMouseScreenX() const { return mCurrMouseX; }
int InputSystem::GetMouseScreenY() const { return mCurrMouseY; }

bool InputSystem::IsMouseLeftEdge() const { return mMouseLeftEdge; }
bool InputSystem::IsMouseRightEdge() const { return mMouseRightEdge; }
bool InputSystem::IsMouseTopEdge() const { return mMouseTopEdge; }
bool InputSystem::IsMouseBottomEdge() const { return mMouseBottomEdge; }

void InputSystem::ShowSystemCursor(bool show)
{
	ShowCursor(show ? TRUE : FALSE);
}

void InputSystem::SetMouseClipToWindow(bool clip)
{
	mClipMouseToWindow = clip;
	if (!clip)
	{
		ClipCursor(nullptr);
	}
}

bool InputSystem::IsMouseClipToWindow() const
{
	return mClipMouseToWindow;
}

// ---------------------------------------------------------------- game pads

namespace
{
	constexpr float kPressThreshold = 0.5f;	// how far a trigger or stick must move to count as pressed
}

bool InputSystem::IsGamePadConnected(int player) const { return mGamePadState[player].connected; }
bool InputSystem::IsAPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_A) != 0; }
bool InputSystem::IsBPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_B) != 0; }
bool InputSystem::IsXPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_X) != 0; }
bool InputSystem::IsYPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_Y) != 0; }
bool InputSystem::IsLeftShoulderPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0; }
bool InputSystem::IsLeftTriggerPressed(int player) const { return mGamePadState[player].leftTrigger > kPressThreshold; }
bool InputSystem::IsRightShoulderPressed(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0; }
bool InputSystem::IsRightTriggerPressed(int player) const { return mGamePadState[player].rightTrigger > kPressThreshold; }
bool InputSystem::IsDPadUp(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_DPAD_UP) != 0; }
bool InputSystem::IsDPadDown(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_DPAD_DOWN) != 0; }
bool InputSystem::IsDPadLeft(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_DPAD_LEFT) != 0; }
bool InputSystem::IsDPadRight(int player) const { return (mGamePadState[player].buttons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0; }
bool InputSystem::IsLeftThumbStickUp(int player) const { return mGamePadState[player].leftY > kPressThreshold; }
bool InputSystem::IsLeftThumbStickDown(int player) const { return mGamePadState[player].leftY < -kPressThreshold; }
bool InputSystem::IsLeftThumbStickLeft(int player) const { return mGamePadState[player].leftX < -kPressThreshold; }
bool InputSystem::IsLeftThumbStickRight(int player) const { return mGamePadState[player].leftX > kPressThreshold; }
bool InputSystem::IsRightThumbStickUp(int player) const { return mGamePadState[player].rightY > kPressThreshold; }
bool InputSystem::IsRightThumbStickDown(int player) const { return mGamePadState[player].rightY < -kPressThreshold; }
bool InputSystem::IsRightThumbStickLeft(int player) const { return mGamePadState[player].rightX < -kPressThreshold; }
bool InputSystem::IsRightThumbStickRight(int player) const { return mGamePadState[player].rightX > kPressThreshold; }
float InputSystem::GetLeftAnalogX(int player) const { return mGamePadState[player].leftX; }
float InputSystem::GetLeftAnalogY(int player) const { return mGamePadState[player].leftY; }
float InputSystem::GetRightAnalogX(int player) const { return mGamePadState[player].rightX; }
float InputSystem::GetRightAnalogY(int player) const { return mGamePadState[player].rightY; }

LRESULT CALLBACK InputSystem::InputSystemMessageHandler(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (sInputSystem != nullptr)
	{
		InputSystem& input = *sInputSystem;

		switch (message)
		{
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
			if (wParam < 512)
			{
				input.mCurrKeys[wParam] = true;
			}
			break;

		case WM_KEYUP:
		case WM_SYSKEYUP:
			if (wParam < 512)
			{
				input.mCurrKeys[wParam] = false;
			}
			break;

		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
		{
			const int index = (message == WM_LBUTTONDOWN) ? 0 : (message == WM_RBUTTONDOWN) ? 1 : 2;
			input.mCurrMouseButtons[index] = true;
			SetCapture(window);	// keep receiving mouse messages while dragging outside the window
			break;
		}

		case WM_LBUTTONUP:
		case WM_RBUTTONUP:
		case WM_MBUTTONUP:
		{
			const int index = (message == WM_LBUTTONUP) ? 0 : (message == WM_RBUTTONUP) ? 1 : 2;
			input.mCurrMouseButtons[index] = false;
			if (!input.mCurrMouseButtons[0] && !input.mCurrMouseButtons[1] && !input.mCurrMouseButtons[2])
			{
				ReleaseCapture();
			}
			break;
		}

		case WM_MOUSEMOVE:
			input.mCurrMouseX = static_cast<short>(LOWORD(lParam));
			input.mCurrMouseY = static_cast<short>(HIWORD(lParam));
			if (input.mPrevMouseX == -1)
			{
				// first sample: start from here so the first frame does not report a jump
				input.mPrevMouseX = input.mCurrMouseX;
				input.mPrevMouseY = input.mCurrMouseY;
			}
			break;

		case WM_MOUSEWHEEL:
			input.mMouseWheelAccumulated += static_cast<float>(GET_WHEEL_DELTA_WPARAM(wParam)) / static_cast<float>(WHEEL_DELTA);
			break;

		case WM_KILLFOCUS:
			// avoid keys or buttons staying "down" when focus is lost
			std::fill(std::begin(input.mCurrKeys), std::end(input.mCurrKeys), false);
			std::fill(std::begin(input.mCurrMouseButtons), std::end(input.mCurrMouseButtons), false);
			break;

		default:
			break;
		}
	}

	return sMessageHandler.Forward(window, message, wParam, lParam);
}
