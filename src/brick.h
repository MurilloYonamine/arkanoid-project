// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include "raylib.h"

class Brick {

public:
	Brick(float x, float y);
	~Brick() = default;

	void Draw() const;
	void Disable();
	void Reset();

	void DrawDebug() const;

	Rectangle GetCollision() const { return m_Collision; }
	bool IsActive() const { return m_IsActive; }

	static constexpr Vector2 SIZE = { 14, 6 };

private:

	Color m_Color = { 0, 255, 0, 255 }; // green
	Vector2 m_Position = { 0, 0 };
	Rectangle m_Collision = { 0 };

	bool m_IsActive = true;
};