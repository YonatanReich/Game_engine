#pragma once
#include <eng.h>
#include<memory>

class Game : public my_eng::Application {
public:
	bool Init() override;
	void update(float deltaTime) override;
	void Destroy() override;

private:
	my_eng::Material my_mat;
	my_eng::Material my_grassMat;
	std::unique_ptr<my_eng::Mesh> my_mesh;
	std::unique_ptr<my_eng::Mesh> my_grass;
	float my_offSetX = 0.0f;
	float my_offSetY = 0.0f;
	float my_time = 0.0f;
};