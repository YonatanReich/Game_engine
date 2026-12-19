#include "Scene/Component.h"

namespace my_eng {

	size_t Component::nextId = 1;

	GameObject* Component::GetOwner() {
		return my_owner;
	}

}