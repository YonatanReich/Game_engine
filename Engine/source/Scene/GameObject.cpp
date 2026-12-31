#include "scene/GameObject.h"
#include "Engine.h"
#include "graphics/VertexLayout.h"
#include "graphics/Texture.h"
#include "render/Material.h"
#include "render/Mesh.h"
#include "scene/components/MeshComponent.h"
#include "scene/components/AnimationComponent.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

#define CGLTF_IMPLEMENTATION
#include <cgltf.h>


namespace my_eng{
		void GameObject::Update(float deltaTime) {

            if (!my_isActive) {
                return;
            }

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
            if (!component) {
                return;
            }
			my_components.emplace_back(component);
			component->my_owner = this;
			component->Init();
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

        void GameObject::SetWorldPos(const glm::vec3& pos) {
            if (my_parent) {
                //Get the parents location, orienation and scale
                glm::mat4 parentWorld = my_parent->GetWorldTransform();
                glm::mat4 invParentWorld = glm::inverse(parentWorld);
                glm::vec4 localPos = invParentWorld * glm::vec4(pos, 1.0f);
                SetPos(glm::vec3(localPos) / localPos.w);
            }
            else {
                SetPos(pos);
            }

        }

        glm::quat GameObject::GetWorldRot() const {
            if (my_parent) {
                return my_parent->GetWorldRot() * my_rotation;
            }
            else {
                return my_rotation;
            }
        }


        void GameObject::SetWorldRot(const glm::quat& rot) {
            if (my_parent) {
                // The parent's total rotation in the world
                glm::quat parentWorldRot = my_parent->GetWorldRot();

                // The opposite turn: undoes the parent's rotation
                glm::quat invParentWorldRot = glm::inverse(parentWorldRot);

                // world = parent * local, so local = inverse(parent) * world
                // Order matters: the inverse must be on the left
                glm::quat newLocalRot = invParentWorldRot * rot;

                SetRot(newLocalRot);
            }
            else {
                // No parent: local and world rotation are the same
                SetRot(rot);
            }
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
                                    auto tex = Engine::getInstance().GetTextureManager().GetOrLoadTexture(path.string());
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
                                    auto tex = Engine::getInstance().GetTextureManager().GetOrLoadTexture(path.string());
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

        auto ReadScalar = [](cgltf_accessor* acc, cgltf_size index)
            {
                float res = 0.0f;
                cgltf_accessor_read_float(acc, index, &res, 1);
                return res;
            };

        auto ReadVec3 = [](cgltf_accessor* acc, cgltf_size index)
            {
                glm::vec3 res;
                cgltf_accessor_read_float(acc, index, glm::value_ptr(res), 3);
                return res;
            };

        auto ReadQuat = [](cgltf_accessor* acc, cgltf_size index)
            {
                float res[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
                cgltf_accessor_read_float(acc, index, res, 4);
                return glm::quat(res[3], res[0], res[1], res[2]);
            };

        auto ReadTimes = [](cgltf_accessor* acc, std::vector<float>& outTimes)
            {
                outTimes.resize(acc->count);
                for (cgltf_size i = 0; i < acc->count; ++i)
                {
                    outTimes[i] = ReadScalar(acc, i);
                }
            };

        auto ReadOutputVec3 = [](cgltf_accessor* acc, std::vector<glm::vec3>& outValues)
            {
                outValues.resize(acc->count);
                for (cgltf_size i = 0; i < acc->count; ++i)
                {
                    outValues[i] = ReadVec3(acc, i);
                }
            };

        auto ReadOutputQuat = [](cgltf_accessor* acc, std::vector<glm::quat>& outValues)
            {
                outValues.resize(acc->count);
                for (cgltf_size i = 0; i < acc->count; ++i)
                {
                    outValues[i] = ReadQuat(acc, i);
                }
            };

        // Loads a glTF model file and turns it into GameObjects in the current scene.
 //
 // Responsible for:
 //   1. Reading and parsing the file (using the cgltf library)
 //   2. Creating a root object, with the model's parts as its children
 //   3. Converting each glTF animation into an AnimationClip
 //   4. Adding an AnimationComponent to the root, if there are any clips
 //
 // path:    file path, relative to the assets folder
 // returns: the root object, or nullptr if loading failed
 // Note:    this does not start an animation. Call Play() for that.
        GameObject* GameObject::LoadGLTF(const std::string& path)
        {
            // ---------- 1. Read and parse the file ----------
            auto contents = Engine::getInstance().GetFileSys().LoadAssetFileText(path);
            if (contents.empty())
            {
                return nullptr; // file is missing or empty
            }

            cgltf_options options = {};  // all defaults
            cgltf_data* data = nullptr;  // cgltf puts the parsed file here

            // Read the file's structure: nodes, meshes, animations...
            cgltf_result res = cgltf_parse(&options, contents.data(), contents.size(), &data);
            if (res != cgltf_result_success)
            {
                return nullptr;
            }

            // Folder of the file: full path for cgltf, relative path for our own loaders
            auto fullPath = Engine::getInstance().GetFileSys().GetAssetsFolder() / path;
            auto fullFolderPath = fullPath.remove_filename();
            auto relativeFolderPath = std::filesystem::path(path).remove_filename();

            // Load the raw numbers (vertices, keyframes), often kept in a separate .bin file
            res = cgltf_load_buffers(&options, data, fullFolderPath.string().c_str());
            if (res != cgltf_result_success)
            {
                cgltf_free(data); // parsing succeeded, so we must free it
                return nullptr;
            }

            // ---------- 2. Build the objects ----------
            // The root object that holds the whole model
            auto resultObject = Engine::getInstance().GetScene()->CreateGameObject("Result");
            auto scene = &data->scenes[0]; // use the file's first scene

            // Convert each top-level node into an object under the root
            for (cgltf_size i = 0; i < scene->nodes_count; ++i)
            {
                auto node = scene->nodes[i];
                ParseGLTFNode(node, resultObject, relativeFolderPath);
            }

            // ---------- 3. Convert the animations ----------
            std::vector<std::shared_ptr<AnimationClip>> clips;
            for (cgltf_size ai = 0; ai < data->animations_count; ++ai)
            {
                auto& anim = data->animations[ai];

                // One glTF animation becomes one AnimationClip
                auto clip = std::make_shared<AnimationClip>();
                clip->name = anim.name ? anim.name : "noname";
                clip->duration = 0.0f; // grows below as we read keyframes

                // Remembers which track belongs to which node
                std::unordered_map<cgltf_node*, size_t> trackIndexOf;

                // Returns the node's track, creating it the first time.
                // Needed because glTF stores position, rotation and scale as separate
                // channels, but we want all three in ONE track per object.
                auto GetOrCreateTrack = [&](cgltf_node* node) -> TransformTrack&
                    {
                        auto it = trackIndexOf.find(node);
                        if (it != trackIndexOf.end())
                        {
                            return clip->tracks[it->second]; // already exists
                        }

                        TransformTrack track;
                        track.targetName = node->name; // used later to find the object
                        clip->tracks.push_back(track);
                        size_t idx = clip->tracks.size() - 1;
                        trackIndexOf[node] = idx;
                        return clip->tracks[idx];
                    };

                // A channel = one property (position, rotation or scale) of one node
                for (cgltf_size ci = 0; ci < anim.channels_count; ++ci)
                {
                    auto& channel = anim.channels[ci];
                    auto sampler = channel.sampler; // holds the keyframes: input = times, output = values

                    // Skip channels with missing data
                    if (!channel.target_node || !sampler || !sampler->input || !sampler->output)
                    {
                        continue;
                    }

                    // When each keyframe happens, in seconds
                    std::vector<float> times;
                    ReadTimes(sampler->input, times);

                    auto& track = GetOrCreateTrack(channel.target_node);

                    // Which property does this channel animate?
                    // Each case pairs times[i] with values[i] to make keyframe i.
                    switch (channel.target_path)
                    {
                    case cgltf_animation_path_type_translation: // position
                    {
                        std::vector<glm::vec3> values;
                        ReadOutputVec3(sampler->output, values);
                        track.pos.resize(times.size());
                        for (size_t i = 0; i < times.size(); ++i)
                        {
                            track.pos[i].time = times[i];
                            track.pos[i].val = values[i];
                        }
                    }
                    break;
                    case cgltf_animation_path_type_rotation: // rotation (quaternion)
                    {
                        std::vector<glm::quat> values;
                        ReadOutputQuat(sampler->output, values);
                        track.rot.resize(times.size());
                        for (size_t i = 0; i < times.size(); ++i)
                        {
                            track.rot[i].time = times[i];
                            track.rot[i].val = values[i];
                        }
                    }
                    break;
                    case cgltf_animation_path_type_scale: // scale
                    {
                        std::vector<glm::vec3> values;
                        ReadOutputVec3(sampler->output, values);
                        track.scales.resize(times.size());
                        for (size_t i = 0; i < times.size(); ++i)
                        {
                            track.scales[i].time = times[i];
                            track.scales[i].val = values[i];
                        }
                    }
                    break;
                    default: // anything else (such as morph weights) is ignored
                        break;
                    }

                    // The clip lasts until its latest keyframe
                    clip->duration = std::max(clip->duration, times.back());
                }

                clips.push_back(std::move(clip));
            }

            // ---------- 4. Attach the animations to the root ----------
            if (!clips.empty())
            {
                auto animComp = new AnimationComponent();
                resultObject->AddComponent(animComp);
                for (auto& clip : clips)
                {
                    animComp->RegisterClip(clip->name, clip); // play later by name
                }
            }

            // Everything was copied into our own objects, so free cgltf's data
            cgltf_free(data);

            return resultObject;
        }



        GameObject* GameObject::FindChildByNAme(const std::string& name) {
            if (my_name == name) {
                return this;
            }

            for (auto& child : my_children) {
                if (auto res = child->FindChildByNAme(name)) {
                    return res;
                }
            }
            return nullptr;
        }

        void GameObject::SetActive(bool active) {
            my_isActive = active;
        }
        bool GameObject::IsActive() {
            return my_isActive;
        }

}