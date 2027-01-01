// Author: Murillo Yonamine
// Date: 28/12/2026

#pragma once
#include "menu/menu_states.h"
#include "game_state.h"

#include <memory>

class Menu {

public:
	Menu(GameStateManager& stateManager);
	~Menu() = default;

	void Draw();
	void ResumeGame();
	void ExitGame();

	void ChangeState(MenuState& newState);
	MenuState* GetCurrentState() { return m_CurrentState; }
	MenuMain& GetMenuMain() { return m_MenuMain; }
	MenuOptions& GetMenuOptions() { return m_MenuOption; }

	GameStateManager& m_StateManager;

private:
	MenuState* m_CurrentState = nullptr;

	MenuMain m_MenuMain;
	MenuOptions m_MenuOption;
};