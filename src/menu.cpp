// Author: Murillo Yonamine
// Date: 28/12/2026

#include "menu.h"
#include "config.h"
#include "raygui.h"
#include "game.h"

#include <iostream>

Menu::Menu(GameStateManager& stateManager) : m_MenuMain(*this), m_MenuOption(*this), m_StateManager(stateManager) {
	m_CurrentState = &m_MenuMain;
	m_CurrentState->Enter();
}

void Menu::Draw() {
	int posX = 0;
	int posY = 0;

	// Dark background
	DrawRectangle(
		posX, posY,
		Config::WINDOW_WIDTH,
		Config::WINDOW_HEIGHT,
		Fade(BLACK, 0.9f)
	);

	m_CurrentState->Draw();
}

void Menu::ResumeGame() {
	m_StateManager.ChangeState(GameState::Playing);
}

void Menu::ExitGame() {
	m_StateManager.ChangeState(GameState::Exit);
}

void Menu::ChangeState(MenuState& newState) {
	if (m_CurrentState == &newState) return;

	std::cout << "Changing menu state from " << typeid(*m_CurrentState).name() << " to " << typeid(newState).name() << std::endl;

	if (m_CurrentState != nullptr)
		m_CurrentState->Exit();

	m_CurrentState = &newState;
	m_CurrentState->Enter();
}