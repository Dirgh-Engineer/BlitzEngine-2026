#include "Precompiled.h"
#include "FlyCamera.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Input;

void BlitzEngine::UpdateFlyCamera(Graphics::Camera& camera, float deltaTime)
{
	InputSystem* input = InputSystem::Get();

	const float speed = (input->IsKeyDown(KeyCode::LSHIFT) ? 14.0f : 4.0f) * deltaTime;
	if (input->IsKeyDown(KeyCode::W)) camera.Walk(speed);
	if (input->IsKeyDown(KeyCode::S)) camera.Walk(-speed);
	if (input->IsKeyDown(KeyCode::D)) camera.Strafe(speed);
	if (input->IsKeyDown(KeyCode::A)) camera.Strafe(-speed);
	if (input->IsKeyDown(KeyCode::E)) camera.Rise(speed);
	if (input->IsKeyDown(KeyCode::Q)) camera.Rise(-speed);

	if (input->IsMouseDown(MouseButton::RBUTTON))
	{
		constexpr float radiansPerPixel = 0.003f;
		camera.Yaw(static_cast<float>(input->GetMouseMoveX()) * radiansPerPixel);
		camera.Pitch(static_cast<float>(input->GetMouseMoveY()) * radiansPerPixel);
	}

	camera.Zoom(input->GetMouseMoveZ() * 0.05f);
}
