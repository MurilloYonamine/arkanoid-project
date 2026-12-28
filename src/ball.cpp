// Author: Murillo Yonamine
// Date: 27/12/2026

#include "ball.h"
#include "config.h"
#include "raymath.h"
#include <iostream>

Ball::Ball(const Player & player, std::vector<Brick>& bricks)
	: m_Player(player), m_Bricks(bricks)
{
}

void Ball::Init() {
	SetInitialPosition();
}

void Ball::Draw() const {
	DrawCircleV(m_Position, RADIUS, m_Color);
}

void Ball::DrawDebug(int x, int y, int textSize) {
	float scale = static_cast<float>(Config::SCREEN_SCALE);
	Vector2 position = Vector2Scale(m_Position, scale);

	DrawCircleLinesV(position, RADIUS * scale, LIME);
	DrawArrow(position, m_Direction, 20.0f * scale, LIME);

	DrawText(
		TextFormat("Ball Direction: (%.2f, %.2f)", m_Direction.x, m_Direction.y),
		x, y, textSize, LIME
	);

	DrawText(
		TextFormat("Ball Position: (%.2f, %.2f)", m_Position.x, m_Position.y),
		x, y + textSize + 40, textSize, LIME
	);
}

void Ball::Update() {
	// ball movement
	m_Position.y = m_Position.y + (m_Direction.y * m_Speed.y);
	m_Position.x = m_Position.x + (m_Direction.x * m_Speed.x);

	// Collisions
	CheckPlayerCollision();
	CheckWallCollisions();
	CheckBrickCollision();
}

void Ball::Reset() {
	SetInitialPosition();
	m_Direction = { 0, 0.8f };
}

void Ball::CheckPlayerCollision() {
	Rectangle playerCollision = m_Player.GetCollision();
	bool isColliding = CheckCollisionCircleRec(m_Position, RADIUS, playerCollision);

	if (isColliding && !m_WasColliding)
	{
		float directionY = -1;

		float mid = playerCollision.width / 2;
		float directionX = (m_Position.x - (mid + playerCollision.x)) / mid;

		double magnitude = sqrt(pow(directionX, 2) + pow(directionY, 2));
		m_Direction.x = directionX / static_cast<float>(magnitude);
		m_Direction.y = directionY / static_cast<float>(magnitude);
	}
	m_WasColliding = isColliding;
}

void Ball::CheckWallCollisions() {
	if (m_Position.y > Config::SCREEN_HEIGHT - RADIUS) {
		m_Direction.y *= -1;
	}

	if (m_Position.y < RADIUS) {
		m_Direction.y *= -1;
	}

	if (m_Position.x > Config::SCREEN_WIDTH - RADIUS) {
		m_Direction.x *= -1;
	}

	if (m_Position.x < RADIUS) {
		m_Direction.x *= -1;
	}
}

void Ball::CheckBrickCollision() {
	for (size_t i = 0; i < m_Bricks.size(); i++) {
		Brick& brick = m_Bricks[i];
		if (!brick.IsActive()) continue;

		Rectangle brickCollision = brick.GetCollision();
		bool isColliding = CheckCollisionCircleRec(m_Position, RADIUS, brickCollision);
		if (isColliding && !m_WasColliding)
		{
			std::cout << "Collision with brick " << i << std::endl;
			float directionY = 1;

			float mid = brickCollision.width / 2;
			float directionX = (m_Position.x - (mid + brickCollision.x)) / mid;

			double magnitude = sqrt(pow(directionX, 2) + pow(directionY, 2));
			m_Direction.x = directionX / static_cast<float>(magnitude);
			m_Direction.y = directionY / static_cast<float>(magnitude);

			brick.Disable();
		}
		m_WasColliding = isColliding;
	}
}

void Ball::SetInitialPosition() {
	float screenWidth = Config::SCREEN_WIDTH;
	float screenHeight = Config::SCREEN_HEIGHT;

	m_Position.x = (screenWidth - RADIUS) / 2;
	m_Position.y = (screenHeight / 2) - RADIUS;
}

void Ball::DrawArrow(Vector2 origin, Vector2 direction, float length, Color color) {
	if (Vector2LengthSqr(direction) == 0.0f) return;

	direction = Vector2Normalize(direction);

	Vector2 end = Vector2Add(origin, Vector2Scale(direction, length));

	constexpr float arrowSize = 5.0f;
	constexpr float angle = 30.0f * DEG2RAD;

	Vector2 left = Vector2Subtract(end, Vector2Scale(Vector2Rotate(direction, angle), arrowSize));
	Vector2 right = Vector2Subtract(end, Vector2Scale(Vector2Rotate(direction, -angle), arrowSize));

	DrawLineEx(origin, end, 1.0f, color);
	DrawLineEx(end, left, 1.0f, color);
	DrawLineEx(end, right, 1.0f, color);
}