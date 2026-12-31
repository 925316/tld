#pragma once

#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

#include "game/abi.hpp"

// The contract between the backend and views/: a command fills this scene with
// what should appear on screen, and the view does the projection and the ImGui
// calls. No ImGui type may appear here, or the backend stops being frontend
// agnostic.
//
// The scene is rebuilt every frame: registry::tick() clears it, the enabled
// commands append to it, and views::overlays::draw() consumes it.

struct world_marker
{
	Vector3 m_world;
	unsigned m_color;
	std::string m_text;
};

struct overlay_circle
{
	float m_center_x = 0.5f;
	float m_center_y = 0.5f;
	float m_radius = 0.0f;
	float m_thickness = 1.5f;
	unsigned m_color = 0;
};

// Windows the backend wants the view to draw on top of the game. They are
// readouts: the command that publishes one is its only switch, so the view
// passes no close button to imgui.
struct overlay_window
{
	const char* m_title = nullptr;
	float m_x = 0.0f;
	float m_y = 0.0f;
	float m_width = 0.0f;
	std::vector<std::string> m_rows;
};

// Packed like IM_COL32, so the view can hand it to ImGui without conversion.
inline unsigned marker_color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha = 255)
{
	return static_cast<unsigned>(red) | (static_cast<unsigned>(green) << 8) |
		(static_cast<unsigned>(blue) << 16) | (static_cast<unsigned>(alpha) << 24);
}

inline std::string format_text(const char* format, ...)
{
	char buffer[256];
	va_list args;
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	return buffer;
}

inline std::vector<world_marker>& world_markers()
{
	static std::vector<world_marker> markers;
	return markers;
}

inline void publish_marker(const Vector3& world_pos, const std::string& text, unsigned color)
{
	world_marker marker;
	marker.m_world = world_pos;
	marker.m_color = color;
	marker.m_text = text;
	world_markers().push_back(marker);
}

inline std::vector<overlay_window>& overlay_windows()
{
	static std::vector<overlay_window> windows;
	return windows;
}

inline std::vector<overlay_circle>& overlay_circles()
{
	static std::vector<overlay_circle> circles;
	return circles;
}

inline void clear_scene()
{
	world_markers().clear();
	overlay_windows().clear();
	overlay_circles().clear();
}
