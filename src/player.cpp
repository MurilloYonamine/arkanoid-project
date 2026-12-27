// Author: Murillo Yonamine
// Date: 27/12/2026

#include "player.h"
#include <iostream>

void Player::Init() {
	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());

	float offsetY = 50.0f;

	m_Position.x = (screenWidth - SIZE.x) / 2;
	m_Position.y = screenHeight - SIZE.y - offsetY;
}

void Player::Draw() {
	DrawRectangleV(
		m_Position,
		SIZE,
		m_Color
	);
}

void Player::Update() {
	Move();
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
		if (m_Position.x < GetScreenWidth() - SIZE.x)
		{
			m_Position.x += m_Speed;
		}
		else {
			m_Position.x = static_cast<float>(GetScreenWidth()) - SIZE.x;
		}
	}
}
