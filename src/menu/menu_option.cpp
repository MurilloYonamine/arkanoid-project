// Author: Murillo Yonamine
// Date: 29/12/2026

#include "menu_states.h"

void MenuOptions::Enter() {
}

void MenuOptions::Draw() {
	Vector2 midPoint = { Config::WINDOW_WIDTH / 2.0f, Config::WINDOW_HEIGHT / 2.0f }; // 336x384
	Rectangle titleBounds = { midPoint.x - 100.0f, midPoint.y - 160.0f, 200.0f, 50.0f };

	GuiSetStyle(DEFAULT, TEXT_SIZE, 32);
	GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
	GuiSetStyle(LABEL, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
	GuiLabel(titleBounds, "Options");
}

void MenuOptions::Exit() {
}
