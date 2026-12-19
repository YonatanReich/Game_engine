#pragma once
#include <eng.h>
#include<memory>

class Game : public my_eng::Application {
public:
	bool Init() override;
	void update(float deltaTime) override;
	void Destroy() override;

private:
	my_eng::Scene* my_scene = nullptr;
};