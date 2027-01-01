// Author: Murillo Yonamine
// Date: 28/12/2026
#pragma once

#include <string>
#include <iostream>

enum class GameState {
	None = 0,
	MainMenu,
	Playing,
	Paused,
	GameOver,
	Victory,
	Exit
};

class GameStateManager {

public:
	void ChangeState(GameState newState) {
		if (m_CurrentState == newState) return;
		m_CurrentState = newState;
		std::cout << "Game state changed to: " << GameStateToString(m_CurrentState) << std::endl;
	}
	GameState GetState() const { return m_CurrentState; }

private:
	GameState m_CurrentState = GameState::Playing;

	std::string GameStateToString(GameState state) {
		switch (state) {
			case GameState::None: return "None";
			case GameState::MainMenu: return "Main Menu";
			case GameState::Playing: return "Playing";
			case GameState::Paused: return "Paused";
			case GameState::GameOver: return "Game Over";
			case GameState::Victory: return "Victory";
			default: return "Unknown";
		}
	}
};
