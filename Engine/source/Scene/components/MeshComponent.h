#pragma once
#include"Scene/Component.h"
#include<memory>
namespace my_eng {
	class Material;
	class Mesh;

	class MeshComponent : public Component {
		COMPONENT(MeshComponent)

	public:
		MeshComponent(std::shared_ptr<Material>& material, std::shared_ptr<Mesh>& mesh);
		void Update(float deltaTime) override;
	private:
		std::shared_ptr<Material> my_mat;
		std::shared_ptr<Mesh> my_mesh;
	};

}