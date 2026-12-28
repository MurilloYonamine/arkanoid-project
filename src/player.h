// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include "raylib.h"
#include <cstdint>

class Player {

public:
	Player() = default;
	~Player() = default;

	void Init();
	void Draw() const;
	void Update();
	void Reset();

	void Move();

	void DrawDebug(int x, int y, int textSize) const;

	inline Rectangle GetCollision() const { return m_Collision; }

private:
	static constexpr Vector2 SIZE = { 32, 8 };

	Rectangle m_Collision = { 0 };

	Color m_Color = { 255, 0, 0, 255 }; // red
	Vector2 m_Position = { 0, 0 };
	float m_Speed = 3.0f;

	void UpdateCollisionPosition();
	void SetInitialPosition();
};