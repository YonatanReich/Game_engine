#pragma once
#include <array>
namespace my_eng {
	class InputManager {
	private:
		// Default constructor: private so nobody outside the class can create an
		// InputManager. Only the class itself can (via a static accessor), which
		// is what makes it a singleton.
		InputManager() = default;

		// Copy constructor: deleted so the single instance can't be duplicated.
		// A copy would have its own key/mouse state, out of sync with the real one.
		InputManager(const InputManager&) = delete;

		// Move constructor: deleted so the instance can't be "moved out" into a
		// new object, which would leave the original in a moved-from, invalid state.
		InputManager(InputManager&&) = delete;

		// Copy assignment: deleted so one InputManager can't overwrite another's
		// state. Returns a reference (the standard signature) so it truly
		// replaces the implicit one.
		InputManager& operator=(const InputManager&) = delete;

		// Move assignment: deleted for the same reason as the move constructor.
		InputManager& operator=(InputManager&&) = delete;

	public:
		//Input managemnt functions for key press proccessing
		void SetKeyPressed(int key, bool pressed);
		bool IsKeyPressed(int key);

	private:
		std::array<bool, 256> my_keys = { false };
		//Define the engine class as a friend class so it has access to our construcor
		friend class Engine;

	};
}
