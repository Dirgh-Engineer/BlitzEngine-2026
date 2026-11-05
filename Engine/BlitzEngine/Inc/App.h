#pragma once
#include "Common.h"
#include "AppState.h"
#include <type_traits>

namespace BlitzEngine
{
    struct AppConfig
    {
        std::wstring appName = L"AppName";
        uint32_t winWidth = 1200;
        uint32_t winHeight = 720;
    };

    class App final
    {
    public:
        void Run(const AppConfig& config);
        void Quit();

        template<class StateType>
        void AddState(const std::string& stateName)
        {
            static_assert(std::is_base_of_v<AppState, StateType>,
                "App: AddState must be of type AppState");

            if (mAppStates.find(stateName) == mAppStates.end())
            {
                auto state = std::make_unique<StateType>();
                auto iter = mAppStates.emplace(stateName, std::move(state)).first;
                if (!mCurrentState)
                {
                    LOG("App: Current state %s", stateName.c_str());
                    mCurrentState = iter->second.get();
                }
            }
        }

        void ChangeState(const std::string& stateName);

    private:
        using AppStateMap = std::map<std::string, std::unique_ptr<AppState>>;
        AppStateMap mAppStates;
        AppState* mCurrentState = nullptr;
        AppState* mNextState = nullptr;

        bool mIsRunning = false;
    };
}