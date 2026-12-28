#include "ball.h"
#include "config.h"
#include "raymath.h"
#include <iostream>

Ball::Ball(const Player & player) : m_Player(player) {
	m_Collision.height = RADIUS;
	m_Collision.width = RADIUS;
}

void Ball::Init() {
	SetInitialPosition();
}

void Ball::Draw() {
	DrawCircleV(m_Position, RADIUS, m_Color);
}

void Ball::DrawDebug(int x, int y, int textSize) {
	int scale = Config::SCREEN_SCALE;
	Vector2 position = Vector2Scale(m_Position, scale);

	DrawCircleLinesV(position, RADIUS * scale, LIME);
	DrawArrow(position, m_Direction, 20.0f * scale, LIME);

	DrawText(
		TextFormat("Ball Direction: (%.2f, %.2f)", m_Direction.x, m_Direction.y),
		x, y, textSize, LIME
	);
}

void Ball::Update() {
	Rectangle playerCollision = m_Player.GetCollision();
	bool isColliding = CheckCollisionCircleRec(m_Position, RADIUS, playerCollision);

	m_Position.y = m_Position.y + (m_Direction.y * m_Speed.y);
	m_Position.x = m_Position.x + (m_Direction.x * m_Speed.x);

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

	UpdateCollisionPosition();
}

void Ball::Reset() {
	SetInitialPosition();
}

void Ball::UpdateCollisionPosition() {
	m_Collision.x = m_Position.x;
	m_Collision.y = m_Position.y;
}

void Ball::SetInitialPosition() {
	float screenWidth = Config::SCREEN_WIDTH;
	float screenHeight = Config::SCREEN_HEIGHT;

	m_Position.x = (screenWidth - RADIUS) / 2;
	m_Position.y = (screenHeight / 2) - RADIUS;

	UpdateCollisionPosition();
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