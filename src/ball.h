// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include "raylib.h"
#include "player.h"
#include "brick.h"
#include <vector>

class Ball {

public:
	Ball(const Player& player, std::vector<Brick>& bricks);
	~Ball() = default;

	void Init();
	void Draw() const;
	void Update();
	void Reset();

	void DrawDebug(int x, int y, int textSize);

	inline float GetRadius() const { return RADIUS; }
	inline Vector2 GetPosition() const { return m_Position; }
	void CheckBrickCollision();

private:
	static constexpr float RADIUS = 4.0f;

	const Player& m_Player;

	Vector2 m_Position = { 0, 10 };
	Vector2 m_Direction = { 0, 0.8f };
	Vector2 m_Speed = { 2.0f, 1.0f };

	std::vector<Brick>& m_Bricks;

	Color m_Color = { 255, 255, 255, 255 };

	bool m_WasColliding = false;

	void CheckPlayerCollision();
	void CheckWallCollisions();

	void SetInitialPosition();
	void DrawArrow(Vector2 origin, Vector2 direction, float length, Color color);
};