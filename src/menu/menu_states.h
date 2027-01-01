// Author: Murillo Yonamine
// Date: 29/12/2026

#pragma once
#include "config.h"
#include "raygui.h"
class Menu;

class MenuState {

public:
	MenuState(Menu& menu) : m_Menu(menu) {}
	virtual ~MenuState() = default;
	virtual void Enter() = 0;
	virtual void Draw() = 0;
	virtual void Exit() = 0;

protected:
	Vector2 m_MidPoint = { Config::WINDOW_WIDTH / 2.0f, Config::WINDOW_HEIGHT / 2.0f }; // 336x384
	Menu& m_Menu;
};

class MenuOptions : public MenuState {

public:
	using MenuState::MenuState;

	void Enter() override;
	void Draw() override;
	void Exit() override;
};

class MenuMain : public MenuState {

public:
	using MenuState::MenuState;

	void Enter() override;
	void Draw() override;
	void Exit() override;

private:
	Rectangle GetCenteredBounds(Vector2 size, float offsetY = 0.0f) const;
};
