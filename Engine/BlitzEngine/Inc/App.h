#pragma once

#include "Common.h"
#include "AppState.h"

namespace BlitzEngine
{
	struct AppConfig
	{
		std::wstring appName = L"BlitzEngine";
		uint32_t winWidth = 1200;
		uint32_t winHeight = 720;
	};

	class App final
	{
	public:
		// the first state added becomes the starting state
		template <class StateType>
		void AddState(const std::string& name)
		{
			static_assert(std::is_base_of_v<AppState, StateType>, "App: states must derive from AppState");

			auto [iter, inserted] = mAppStates.try_emplace(name);
			if (inserted)
			{
				iter->second = std::make_unique<StateType>();
				if (mCurrentState == nullptr)
				{
					mCurrentState = iter->second.get();
				}
			}
		}

		// takes effect at the start of the next frame
		void ChangeState(const std::string& name);

		void Run(const AppConfig& config);
		void Quit();

	private:
		using AppStateMap = std::map<std::string, std::unique_ptr<AppState>>;
		AppStateMap mAppStates;
		AppState* mCurrentState = nullptr;
		AppState* mNextState = nullptr;
		bool mIsRunning = false;
	};
}
