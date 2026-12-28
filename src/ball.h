#pragma once
#include "raylib.h"
#include "player.h"

class Ball {

public:
	Ball(const Player& player);
	~Ball() = default;

	void Init();
	void Draw();
	void Update();
	void Reset();

	void DrawDebug(int x, int y, int textSize);

private:
	static constexpr float RADIUS = 4.0f;

	const Player& m_Player;

	Vector2 m_Position = { 0, 0 };
	Vector2 m_Direction = { 0, 0.8f };
	Vector2 m_Speed = { 2.0f, 1.0f };
	Color m_Color = { 255, 255, 255, 255 };
	Rectangle m_Collision = { 0 };

	bool m_WasColliding = false;

	void UpdateCollisionPosition();
	void SetInitialPosition();
	void DrawArrow(Vector2 origin, Vector2 direction, float length, Color color);
};