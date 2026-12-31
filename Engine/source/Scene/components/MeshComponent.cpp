#include"Scene/components/MeshComponent.h"
#include "render/Material.h"
#include"render/mesh.h"
#include"render/RenderQueue.h"
#include "Scene/GameObject.h"
#include"Engine.h"
namespace my_eng {


	MeshComponent::MeshComponent(std::shared_ptr<Material>& material, std::shared_ptr<Mesh>& mesh)
		: my_mat(material), my_mesh(mesh)
	{}

	void MeshComponent::Update(float deltaTime) {
		if (!my_mat || !my_mesh) {
			return;
		}
		my_eng::RenderCommand command;
		command.mat = my_mat.get();
		command.mesh = my_mesh.get();
		command.modelMatrix = GetOwner()->GetWorldTransform();

		auto& renderQueue = Engine::getInstance().GetRenderQueue();
		renderQueue.Submit(command);
	}

	void MeshComponent::SetMat(std::shared_ptr<Material>& material) {
		my_mat = material;
	}

	void MeshComponent::SetMesh(std::shared_ptr<Mesh>& mesh) {
		my_mesh = mesh;
	}

}