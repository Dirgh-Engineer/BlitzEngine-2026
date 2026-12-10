#pragma once

namespace BlitzEngine::Graphics
{
	struct Color
	{
		float r = 0.0f;
		float g = 0.0f;
		float b = 0.0f;
		float a = 1.0f;

		constexpr Color() = default;
		constexpr Color(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}

		constexpr Color operator+(const Color& rhs) const { return { r + rhs.r, g + rhs.g, b + rhs.b, a + rhs.a }; }
		constexpr Color operator-(const Color& rhs) const { return { r - rhs.r, g - rhs.g, b - rhs.b, a - rhs.a }; }
		constexpr Color operator*(float s) const { return { r * s, g * s, b * s, a }; }	// scales brightness, keeps alpha
	};

	namespace Colors
	{
		inline constexpr Color Black{ 0.00f, 0.00f, 0.00f };
		inline constexpr Color White{ 1.00f, 1.00f, 1.00f };
		inline constexpr Color Red{ 0.90f, 0.10f, 0.10f };
		inline constexpr Color Green{ 0.10f, 0.75f, 0.20f };
		inline constexpr Color Blue{ 0.15f, 0.25f, 0.90f };
		inline constexpr Color Yellow{ 1.00f, 0.92f, 0.20f };
		inline constexpr Color Cyan{ 0.10f, 0.90f, 0.90f };
		inline constexpr Color Magenta{ 0.90f, 0.15f, 0.80f };
		inline constexpr Color Orange{ 1.00f, 0.55f, 0.05f };
		inline constexpr Color Gold{ 1.00f, 0.80f, 0.10f };
		inline constexpr Color Amber{ 1.00f, 0.75f, 0.00f };
		inline constexpr Color Crimson{ 0.85f, 0.08f, 0.24f };
		inline constexpr Color Maroon{ 0.45f, 0.05f, 0.12f };
		inline constexpr Color Coral{ 1.00f, 0.50f, 0.40f };
		inline constexpr Color Tomato{ 1.00f, 0.38f, 0.28f };
		inline constexpr Color Pink{ 1.00f, 0.60f, 0.75f };
		inline constexpr Color Teal{ 0.00f, 0.55f, 0.55f };
		inline constexpr Color Turquoise{ 0.25f, 0.85f, 0.78f };
		inline constexpr Color SkyBlue{ 0.45f, 0.75f, 0.95f };
		inline constexpr Color Navy{ 0.04f, 0.06f, 0.30f };
		inline constexpr Color Indigo{ 0.28f, 0.10f, 0.52f };
		inline constexpr Color Purple{ 0.50f, 0.15f, 0.70f };
		inline constexpr Color Lime{ 0.65f, 0.95f, 0.15f };
		inline constexpr Color Forest{ 0.08f, 0.40f, 0.15f };
		inline constexpr Color Sand{ 0.88f, 0.78f, 0.55f };
		inline constexpr Color Slate{ 0.35f, 0.40f, 0.48f };
		inline constexpr Color Charcoal{ 0.12f, 0.13f, 0.15f };
	}
}
