#include "scene/GameObject.h"
#include "Engine.h"
#include "graphics/VertexLayout.h"
#include "graphics/Texture.h"
#include "render/Material.h"
#include "render/Mesh.h"
#include "scene/components/MeshComponent.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

#define CGLTF_IMPLEMENTATION
#include <cgltf.h>


namespace my_eng{
		void GameObject::Update(float deltaTime) {

			for(auto& component : my_components) {
				component->Update(deltaTime);
			}

			for (auto it = my_children.begin(); it != my_children.end();) {
				if ((*it)->IsAlive()) {
					(*it)->Update(deltaTime);
					++it;
				}
				else {
					it = my_children.erase(it);
				}
			}
          }

        bool GameObject::SetParent(GameObject* parent) {
            if (!my_scene) {
                return false;
            }
            return my_scene->SetParent(this, parent);
        }

        Scene* GameObject::GetScene() {
            return my_scene;
        }

		const std::string& GameObject::GetName() const {
			return my_name;
			
		}
		//Add a component to the game object, and make the game object its owner
		void GameObject::AddComponent(Component* component){
			my_components.emplace_back(component);
			component->my_owner = this;
		}

		void GameObject::SetName(const std::string& name) {
			my_name = name;
		}
		GameObject* GameObject::GetParent() {
			return my_parent;
		}
		void GameObject::MarkForDestrcution() {
			my_isAlive = false;
		}
		bool GameObject::IsAlive() const {
			return my_isAlive;
		}

		const glm::vec3& GameObject::GetPos() const {
			return my_position;
		}
		void GameObject::SetPos(const glm::vec3& pos) {
			my_position = pos;
		}

		const glm::quat& GameObject::GetRot() const {
			return my_rotation;
		}
		void GameObject::SetRot(const glm::quat& rot) {
			my_rotation = rot;
		}

		const glm::vec3& GameObject::GetScale() const {
			return my_scale;
		}
		void GameObject::SetScale(const glm::vec3& scale) {
			my_scale = scale;
		}

		glm::mat4 GameObject::GetLocalTransform() const {
			glm::mat4 mat = glm::mat4(1.0f);
			//Apply translation
			mat = glm::translate(mat, my_position);
			//Apply rotation
			mat = mat * glm::mat4_cast(my_rotation);

			//Scale

			mat = glm::scale(mat, my_scale);
			return mat;
		}
		glm::mat4 GameObject::GetWorldTransform() const {
			if (my_parent) {
				return my_parent->GetWorldTransform() * GetLocalTransform();
			}
			else {
				return GetLocalTransform();
			}
		}

		// Returns this object's origin in world space, including all parent transforms.
		glm::vec3 GameObject::GetWorldPosition() const {
			// The object's own origin is (0, 0, 0) in local space.
			// w = 1 marks it as a point, so the matrix's translation applies to it.
			glm::vec4 hom = GetWorldTransform() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

			// Convert from homogeneous (x, y, z, w) back to 3D: drop w, then divide by it.
			return glm::vec3(hom) / hom.w;
		}


  // node   = the glTF node we are reading
 // parent = the GameObject the new object is attached to
 // folder = where the .gltf file is, used to find its textures
        void ParseGLTFNode(cgltf_node* node, GameObject* parent, const std::filesystem::path& folder)
        {
            // ===== 1. CREATE THE OBJECT =====
            auto object = parent->GetScene()->CreateGameObject(node->name, parent);

            // ===== 2. POSITION / ROTATION / SCALE =====
            if (node->has_matrix)   // Case A: everything is mixed into one 4x4 matrix
            {
                // Turn the raw array of 16 floats into a glm::mat4
                auto mat = glm::make_mat4(node->matrix);

                // Empty variables that decompose will fill in
                glm::vec3 translation, scale, skew;
                glm::vec4 perspective;
                glm::quat orentation;

                // Split the matrix into its parts. The outputs are passed by reference,
                // so the function writes straight into our variables.
                // skew and perspective are required by the function but we ignore them.
                glm::decompose(mat, scale, orentation, translation, skew, perspective);

                object->SetPos(translation);
                object->SetRot(orentation);
                object->SetScale(scale);
            }
            else                    // Case B: the values are stored separately
            {
                // Each is optional. If missing, the object keeps its default.
                if (node->has_translation)
                {
                    object->SetPos(glm::vec3(node->translation[0],   // x
                        node->translation[1],                             // y
                        node->translation[2]));                           // z
                }

                if (node->has_rotation)
                {
                    // glTF order: x,y,z,w. glm::quat order: w,x,y,z. So [3] goes first.
                    object->SetRot(glm::quat(node->rotation[3],      // w
                        node->rotation[0],                                // x
                        node->rotation[1],                                // y
                        node->rotation[2]));                              // z
                }

                if (node->has_scale)
                {
                    object->SetScale(glm::vec3(node->scale[0],
                        node->scale[1],
                        node->scale[2]));
                }
            }

            // ===== 3. MESH =====
            // Some nodes have no mesh (empty groups, for example), so this can be null
            if (node->mesh)
            {
                // A mesh is made of "primitives": pieces that each have their own material.
                for (cgltf_size pi = 0; pi < node->mesh->primitives_count; ++pi)
                {
                    auto& primitive = node->mesh->primitives[pi];

                    // We only draw triangles. "continue" = skip to the next primitive.
                    if (primitive.type != cgltf_primitive_type_triangles)
                    {
                        continue;
                    }

                    // An "accessor" is glTF's description of one list of data: where it
                    // starts, how many items, what type. This reads item number i into out.
                    auto readFloats = [](const cgltf_accessor* acc, cgltf_size i, float* out, int n)
                        {
                            std::fill(out, out + n, 0.0f);   // start with zeros in case reading fails
                            return cgltf_accessor_read_float(acc, i, out, n) == 1;  // true = success
                        };

                    // Reads one index (a vertex number)
                    auto readIndex = [](const cgltf_accessor* acc, cgltf_size i)
                        {
                            cgltf_uint out = 0;
                            cgltf_bool ok = cgltf_accessor_read_uint(acc, i, &out, 1);
                            // "a ? b : c" = if a then b, otherwise c
                            return ok ? static_cast<uint32_t>(out) : 0;
                        };

                    // ----- 3b. Find out what data each vertex has -----
                    VertexLayout vertexLayout;      // describes one "house"

                    // One slot per attribute: position, color, UV, normal.
                    // Only 3 nullptrs are written, but C++ sets the 4th to null too.
                    cgltf_accessor* accessors[4] = { nullptr, nullptr, nullptr };

                    for (cgltf_size ai = 0; ai < primitive.attributes_count; ++ai)
                    {
                        auto& attr = primitive.attributes[ai];
                        auto acc = attr.data;
                        if (!acc)                   // no data, skip it
                        {
                            continue;
                        }

                        VertexElement element;      // describes one "room" in the house
                        element.type = GL_FLOAT;

                        // Inside this switch, "break" leaves the switch,
                        // but "continue" jumps to the next attribute of the for loop.
                        switch (attr.type)
                        {
                        case cgltf_attribute_type_position:
                        {
                            accessors[VertexElement::posIndex] = acc;    // remember where the data is
                            element.index = VertexElement::posIndex;     // which shader input it feeds
                            element.size = 3;                            // x, y, z
                        }
                        break;
                        case cgltf_attribute_type_color:
                        {
                            // A model can have several color sets. Use only the first.
                            if (attr.index != 0)
                            {
                                continue;
                            }
                            accessors[VertexElement::colorIndex] = acc;
                            element.index = VertexElement::colorIndex;
                            element.size = 3;                            // r, g, b   BUG 2
                        }
                        break;
                        case cgltf_attribute_type_texcoord:
                        {
                            if (attr.index != 0)                         // first UV set only
                            {
                                continue;
                            }
                            accessors[VertexElement::UVIndex] = acc;
                            element.index = VertexElement::UVIndex;
                            element.size = 2;                            // u, v
                        }
                        break;
                        case cgltf_attribute_type_normal:
                        {
                            accessors[VertexElement::normalIndex] = acc;
                            element.index = VertexElement::normalIndex;
                            element.size = 3;                            // direction x, y, z
                        }
                        break;
                        default:                    // tangents, bone weights...: not supported, skip
                            continue;
                        }

                        if (element.size > 0)
                        {
                            // This room starts where the house currently ends...
                            element.offset = vertexLayout.stride;
                            // ...and the house grows by the size of this room (in bytes)
                            vertexLayout.stride += element.size * sizeof(float);
                            vertexLayout.elements.push_back(element);
                        }
                    }

                    // Without positions there is nothing to draw
                    if (!accessors[VertexElement::posIndex])
                    {
                        continue;
                    }
                    // One position per vertex, so number of positions = number of vertices
                    auto vertexCount = accessors[VertexElement::posIndex]->count;

                    // ----- 3c. Copy the data into one interleaved array -----
                    std::vector<float> vertices;
                    // floats per vertex * number of vertices
                    vertices.resize((vertexLayout.stride / sizeof(float)) * vertexCount);

                    for (cgltf_size vi = 0; vi < vertexCount; ++vi)      // each house
                    {
                        for (auto& el : vertexLayout.elements)           // each room in it
                        {
                            if (!accessors[el.index])
                            {
                                continue;
                            }

                            // The "street of houses" formula, converted from bytes to floats
                            auto index = (vi * vertexLayout.stride + el.offset) / sizeof(float);
                            // "&" = the address of that slot, so readFloats can write into it
                            float* outData = &vertices[index];
                            readFloats(accessors[el.index], vi, outData, el.size);
                        }
                    }

                    // ----- 3d. Create the Mesh -----
                    // shared_ptr = a pointer that frees the object when nobody uses it anymore
                    std::shared_ptr<Mesh> mesh;
                    if (primitive.indices)
                    {
                        // Indices let triangles share vertices.
                        // A square = 4 vertices + 6 indices, instead of 6 vertices.
                        auto indexCount = primitive.indices->count;
                        std::vector<uint32_t> indices(indexCount);
                        for (cgltf_size i = 0; i < indexCount; ++i)
                        {
                            indices[i] = readIndex(primitive.indices, i);
                        }
                        mesh = std::make_shared<Mesh>(vertexLayout, vertices, indices);
                    }
                    else
                    {
                        // No indices: every 3 vertices in a row make a triangle
                        mesh = std::make_shared<Mesh>(vertexLayout, vertices);
                    }

                    // ----- 3e. Create the Material -----
                    auto mat = std::make_shared<Material>();
                    mat->SetShaderProgram(Engine::getInstance().GetGraphicsAPI().GetDefaultShaderProgram());

                    if (primitive.material)
                    {
                        auto gltfMat = primitive.material;

                        // glTF has two ways to describe a surface. This is the standard one.
                        if (gltfMat->has_pbr_metallic_roughness)
                        {
                            auto pbr = gltfMat->pbr_metallic_roughness;
                            auto texture = pbr.base_color_texture.texture;  // the main color picture
                            // Check each pointer before using it, any of them can be null
                            if (texture && texture->image)
                            {
                                if (texture->image->uri)    // uri = the image's file name   BUG 4
                                {
                                    // For filesystem::path, "/" means "join": folder/file.png
                                    auto path = folder / std::string(texture->image->uri);
                                    auto tex = Texture::Load(path.string());
                                    // Give the texture to the shader under this name
                                    mat->setParam("baseColorTexture", tex);
                                }
                            }
                        }
                        // The older way. Same steps, but the color picture is called "diffuse".
                        else if (gltfMat->has_pbr_specular_glossiness)
                        {
                            auto pbr = gltfMat->pbr_specular_glossiness;
                            auto texture = pbr.diffuse_texture.texture;
                            if (texture && texture->image)
                            {
                                if (texture->image->uri)
                                {
                                    auto path = folder / std::string(texture->image->uri);
                                    auto tex = Texture::Load(path.string());
                                    mat->setParam("baseColorTexture", tex);
                                }
                            }
                        }

                        // Attach mesh + material to the object so it gets drawn
                        object->AddComponent(new MeshComponent(mat, mesh));   // BUG 1
                    }
                }
            }

            // ===== 4. CHILDREN =====
            // Do the same for each child. "object" is now the parent.
            for (cgltf_size ci = 0; ci < node->children_count; ++ci)
            {
                ParseGLTFNode(node->children[ci], object, folder);
            }
        }

		GameObject* GameObject::LoadGLTF(const std::string& path) {
			auto contents = Engine::getInstance().GetFileSys().LoadAssetFileText(path);
			if (path.empty()) {
				return nullptr;
			}
		// Parse the file contents into a cgltf_data structure (the node/mesh/accessor description).
		// Default options let cgltf auto-detect glTF (json) vs GLB (binary).
			cgltf_options options = {};
			cgltf_data* data = nullptr;
			cgltf_result res = cgltf_parse(&options, contents.data(), contents.size(), &data);
			if (res != cgltf_result_success) {
				return nullptr;
			}

			auto fullPath = Engine::getInstance().GetFileSys().GetAssetsFolder() / path;
			auto fullFolderPath = fullPath.remove_filename();
			auto relFolderPath = std::filesystem::path(path).remove_filename(); 
			res = cgltf_load_buffers(&options, data, fullPath.remove_filename().string().c_str());
			if (res != cgltf_result_success) {
				// Parsing allocated data, so free it before bailing out
				cgltf_free(data);
				return nullptr;
			}

			//GLTF stores data in nodes. each node may contain 0 or 1 meshes, and children of said nodes.
			//each node is mapped to 1 game object
			//Each GLTF mesh can have multiple primitives, and each primitive has Geometry and Material properties

			auto resObj = Engine::getInstance().GetScene()->CreateGameObject("Result");
			auto& scene = data->scenes[0];

			for (cgltf_size i = 0; i < scene.nodes_count; ++i) {
				auto node = scene.nodes[i];
				ParseGLTFNode(node, resObj, relFolderPath);
			}

            cgltf_free(data);

            return resObj;
		}
}