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

	void Draw();
	void Update();
	void Move();

private:
	static constexpr Vector2 SIZE = { 100, 25 };

	Color m_Color = { 255, 0, 0, 255 }; // red
	Vector2 m_Position = { 0, 0 };
	float m_Speed = 6.0f;
};