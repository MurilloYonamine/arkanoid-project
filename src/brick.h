// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include "raylib.h"

class Brick {

public:
	Brick() = default;
	~Brick() = default;

	void Init();
	void Draw() const;
	void Disable();
	void Reset();

	void DrawDebug(int x, int y, int textSize) const;

	inline Rectangle GetCollision() const { return m_Collision; }

private:
	static constexpr Vector2 SIZE = { 236, 8 };

	Color m_Color = { 0, 255, 0, 255 }; // green
	Vector2 m_Position = { 0, 0 };
	Rectangle m_Collision = { 0 };

	bool m_IsActive = true;
};