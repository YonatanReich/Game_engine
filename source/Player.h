#pragma once
#include <eng.h>

class Player : public my_eng::GameObject {
public:
	void Init();
	void Update(float deltaTime) override;

private:
	my_eng::AnimationComponent* my_animComp = nullptr;
};