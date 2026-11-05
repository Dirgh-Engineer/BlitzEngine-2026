#pragma once

namespace BlitzEngine
{
    class AppState
    {
    public:
        virtual ~AppState() = default;
        virtual void Initialize() {}
        virtual void Terminate() {}
        virtual void Update(float) {}
        virtual void Render() {}
        virtual void DebugUI() {}
    };
}
