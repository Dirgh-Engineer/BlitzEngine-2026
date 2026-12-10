#pragma once

namespace BlitzEngine
{
	// One screen or mode of an application. The App calls these in order:
	// Initialize once on entry, then Update, Render and DebugUI every frame, Terminate on exit.
	class AppState
	{
	public:
		virtual ~AppState() = default;

		virtual void Initialize() {}
		virtual void Terminate() {}
		virtual void Update(float deltaTime) {}
		virtual void Render() {}
		virtual void DebugUI() {}	// ImGui calls go here; runs after Render, drawn on top
	};
}
