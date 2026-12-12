#pragma once
#include <eng.h>

class Game : public my_eng::Application {
public:
	bool Init() override;
	void update(float deltaTime) override;
	void Destroy() override;

private:
	my_eng::Material my_mat;
};