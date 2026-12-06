#include "input/InputManager.h"

namespace my_eng {
	void InputManager::SetKeyPressed(int key, bool pressed) {
		if (key < 0 || key >= static_cast<int>(my_keys.size())) {
			return;
		}
		my_keys[key] = pressed;
	}

	bool InputManager::IsKeyPressed(int key) {
		if (key < 0 || key >= static_cast<int>(my_keys.size())) {
			return false;
		}
		return my_keys[key];
	}
}
