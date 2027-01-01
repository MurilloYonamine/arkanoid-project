#include "menu_states.h"
// Author: Murillo Yonamine
// Date: 29/12/2026

#include "menu_states.h"
#include "menu.h"
#include "raygui.h"

#include <iostream>

void MenuMain::Enter() {
}

void MenuMain::Draw() {
	Vector2 labelSize = { 200.0f, 50.0f };
	Vector2 buttonSize = { 200.0f, 50.0f };

	Rectangle titleBounds = GetCenteredBounds(labelSize, -160);
	Rectangle resumeBounds = GetCenteredBounds(buttonSize, -80);
	Rectangle optionsBounds = GetCenteredBounds(buttonSize);
	Rectangle exitBounds = GetCenteredBounds(buttonSize, 80);

	GuiSetStyle(DEFAULT, TEXT_SIZE, 32);
	GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
	GuiSetStyle(LABEL, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
	GuiLabel(titleBounds, "Arkanoid");

	GuiSetStyle(DEFAULT, TEXT_SIZE, 24);
	if (GuiButton(resumeBounds, "Resume")) {
		std::cout << "Resume button clicked!" << std::endl;
		m_Menu.ResumeGame();
	}

	GuiSetStyle(DEFAULT, TEXT_SIZE, 24);
	if (GuiButton(optionsBounds, "Options")) {
		std::cout << "Options button clicked!" << std::endl;
		m_Menu.ChangeState(m_Menu.GetMenuOptions());
	}

	GuiSetStyle(DEFAULT, TEXT_SIZE, 24);
	if (GuiButton(exitBounds, "Exit")) {
		std::cout << "Exit button clicked!" << std::endl;
		m_Menu.ExitGame();
	}
}

void MenuMain::Exit() {
}

Rectangle MenuMain::GetCenteredBounds(Vector2 size, float offsetY) const {
	Rectangle bounds{};
	bounds.x = m_MidPoint.x - size.x / 2;
	bounds.y = m_MidPoint.y - size.y / 2 + offsetY;
	bounds.width = size.x;
	bounds.height = size.y;
	
	return bounds;
}
