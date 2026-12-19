#pragma once
#include<eng.h>
#include<memory>
class TestObject : public my_eng::GameObject {
	class Material;
public:
	TestObject();

	void Update(float deltaTime) override;

private:
	
};