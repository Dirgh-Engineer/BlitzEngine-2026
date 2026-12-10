#pragma once

#include <Core/Inc/Core.h>
#include <Math/Inc/EngineMath.h>

#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#include <DirectXTK/Inc/CommonStates.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")

namespace BlitzEngine::Graphics
{
	template <class T>
	inline void SafeRelease(T*& resource)
	{
		if (resource != nullptr)
		{
			resource->Release();
			resource = nullptr;
		}
	}
}
