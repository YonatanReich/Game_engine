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

	void InputManager::SetMouseButtunPressed(int button, bool pressed) {
		if (button < 0 || button >= static_cast<int>(my_mouseKeys.size())) {
			return;
		}
		my_mouseKeys[button] = pressed;
	}
	bool InputManager::IsMouseButtonPressed(int button) {
		if (button < 0 || button >= static_cast<int>(my_mouseKeys.size())) {
			return false;
		}
		return my_mouseKeys[button];
	}

	void  InputManager::setMousePosOld(const glm::vec2& oldPos) {
		my_mousePosOld = oldPos;
	}
	const glm::vec2& InputManager::GetMousePosOld() const {
		return my_mousePosOld;
	}

	void  InputManager::setMousePosNew(const glm::vec2& newPos) {
		my_mousePosNew = newPos;
	}
	const glm::vec2& InputManager::GetMousePosNew() const {
		return my_mousePosNew;
	}

	void InputManager::SetMousePosChanged(bool changed) {
		my_mousePosChanged = changed;
	}
	bool InputManager::IsMousePosChanged() const  {
		return my_mousePosChanged;
	}

}
