#pragma once

namespace my_eng {
	class Application {
	public:
		virtual bool Init() = 0;
		//deltaTime in seconds
		virtual void RegisterTypes();
		virtual void update(float deltaTime) = 0;
		virtual void Destroy() = 0;

		void SetNeedsToBeClosed(bool value);
		bool NeedsToBeClosed() const;

	private:
		bool m_needsToBeClosed = false;
	};
}