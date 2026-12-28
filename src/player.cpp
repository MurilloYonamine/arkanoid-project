// Author: Murillo Yonamine
// Date: 27/12/2026

#include "player.h"
#include "config.h"

#include <iostream>

void Player::Init() {
	SetInitialPosition();

	m_Collision.width = SIZE.x;
	m_Collision.height = SIZE.y;
}

void Player::Draw() {
	DrawRectangleV(m_Position, SIZE, m_Color);
	DrawRectangleLinesEx(m_Collision, 1.0f, LIME);
}

void Player::Update() {
	Move();
}

void Player::Reset() {
	SetInitialPosition();
}

void Player::Move() {
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
		if (m_Position.x > 0)
		{
			m_Position.x -= m_Speed;
		}
		else {
			m_Position.x = 0;
		}
	}

	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
		if (m_Position.x < Config::SCREEN_WIDTH - SIZE.x)
		{
			m_Position.x += m_Speed;
		}
		else {
			m_Position.x = Config::SCREEN_WIDTH - SIZE.x;
		}
	}

	UpdateCollisionPosition();
}

void Player::UpdateCollisionPosition() {
	m_Collision.x = m_Position.x;
	m_Collision.y = m_Position.y;
}

void Player::SetInitialPosition() {
	float screenWidth = Config::SCREEN_WIDTH;
	float screenHeight = Config::SCREEN_HEIGHT;

	constexpr float offsetY = 10.0f;

	m_Position.x = (screenWidth - SIZE.x) / 2.0f;
	m_Position.y = screenHeight - SIZE.y - offsetY;

	UpdateCollisionPosition();
}