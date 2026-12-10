#pragma once

#include "Common.h"

namespace BlitzEngine
{
	// Free-fly controls any state can reuse:
	//   W/S walk, A/D strafe, E/Q rise and fall, hold Left Shift to go faster,
	//   hold the right mouse button and drag to look around, mouse wheel to zoom.
	void UpdateFlyCamera(Graphics::Camera& camera, float deltaTime);
}
