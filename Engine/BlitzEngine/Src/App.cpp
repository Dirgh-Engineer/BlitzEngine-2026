#include "Precompiled.h"
#include "App.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Core;
using namespace BlitzEngine::Graphics;
using namespace BlitzEngine::Input;

void App::Run(const AppConfig& config)
{
	LOG("App: starting");

	const HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);	// needed to decode textures

	Window window;
	window.Initialize(GetModuleHandleW(nullptr), config.appName, config.winWidth, config.winHeight);

	const HWND handle = window.GetWindowHandle();
	GraphicsSystem::StaticInitialize(handle, false);
	InputSystem::StaticInitialize(handle);
	DebugUI::StaticInitialize(handle, false, false);
	DebugUI::SetTheme(DebugUI::Theme::Dark);
	TextureManager::StaticInitialize(L"../../Assets/Textures/");
	SimpleDraw::StaticInitialize(10000);

	GraphicsSystem* graphics = GraphicsSystem::Get();
	InputSystem* input = InputSystem::Get();

	if (mCurrentState != nullptr)
	{
		mCurrentState->Initialize();
	}
	TimeUtil::GetDeltaTime();	// restart the clock so loading time is not the first frame

	mIsRunning = true;
	while (mIsRunning)
	{
		window.ProcessMessage();
		if (!window.IsActive())
		{
			break;
		}

		input->Update();
		if (input->IsKeyPressed(KeyCode::ESCAPE))
		{
			break;
		}

		if (mNextState != nullptr)
		{
			if (mCurrentState != nullptr)
			{
				mCurrentState->Terminate();
			}
			mCurrentState = mNextState;
			mNextState = nullptr;
			mCurrentState->Initialize();
		}

		const float deltaTime = TimeUtil::GetDeltaTime();
#if defined(_DEBUG)
		if (deltaTime > 0.5f)
		{
			continue;	// sat on a breakpoint: skip the frame instead of simulating a huge step
		}
#endif
		if (mCurrentState != nullptr)
		{
			mCurrentState->Update(deltaTime);
		}

		graphics->BeginRender();
		if (mCurrentState != nullptr)
		{
			mCurrentState->Render();
		}

		DebugUI::BeginRender();
		if (mCurrentState != nullptr)
		{
			mCurrentState->DebugUI();
		}
		DebugUI::EndRender();
		graphics->EndRender();
	}
	mIsRunning = false;

	LOG("App: shutting down");
	if (mCurrentState != nullptr)
	{
		mCurrentState->Terminate();
	}

	SimpleDraw::StaticTerminate();
	TextureManager::StaticTerminate();
	DebugUI::StaticTerminate();
	InputSystem::StaticTerminate();
	GraphicsSystem::StaticTerminate();
	window.Terminate();

	if (SUCCEEDED(comResult))
	{
		CoUninitialize();
	}
}

void App::Quit()
{
	mIsRunning = false;
}

void App::ChangeState(const std::string& name)
{
	auto iter = mAppStates.find(name);
	ASSERT(iter != mAppStates.end(), "App: there is no state called %s", name.c_str());
	if (iter != mAppStates.end())
	{
		mNextState = iter->second.get();
	}
}
