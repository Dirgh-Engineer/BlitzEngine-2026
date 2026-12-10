#pragma once

#include "MeshTypes.h"

namespace BlitzEngine::Graphics
{
	// Builds ready-to-render meshes. Triangles are wound clockwise when seen from the outside
	// (Direct3D's default front face). Sizes are in world units, shapes are centered on the origin.
	class MeshBuilder
	{
	public:
		// cube with edge length 'size'
		static MeshPC CreateCubePC(float size);
		static MeshPC CreateCubePC(float size, const Color& color);	// one color, shaded per face
		static MeshPX CreateCubePX(float size);	// every face shows the whole texture
		static MeshPC CreateRectanglePC(float width, float height, float depth);

		// grid of rows x columns cells; horizontal lies on XZ facing up, otherwise on XY facing -Z
		static MeshPC CreatePlanePC(int rows, int columns, float spacing, bool horizontal = true);
		static MeshPX CreatePlanePX(int rows, int columns, float spacing, bool horizontal = true);

		// regular pyramid: 'sides' triangles around a base of the given radius, centered vertically
		static MeshPC CreatePyramidPC(int sides, float radius, float height);
		// radius 0.5, height 1, capped; 'rings' splits the side vertically
		static MeshPC CreateCylinderPC(int slices, int rings);

		static MeshPC CreateSpherePC(int slices, int rings, float radius);
		static MeshPX CreateSpherePX(int slices, int rings, float radius);

		// sphere whose faces point inward, for drawing a sky around the camera
		static MeshPX CreateSkySpherePX(int slices, int rings, float radius);
	};
}
