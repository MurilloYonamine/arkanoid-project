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
