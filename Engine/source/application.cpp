#include "Application.h"

namespace my_eng {
	void Application::SetNeedsToBeClosed(bool value) {
		m_needsToBeClosed = value;
	}

	bool Application::NeedsToBeClosed() const {
		return m_needsToBeClosed;
	}

	 void Application::RegisterTypes() {

	}

}