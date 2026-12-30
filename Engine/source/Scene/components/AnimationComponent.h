#pragma once
#include "Scene/Component.h"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
namespace my_eng {
	class GameObject;

	// One snapshot of a 3D value at a moment in time.
	// Used for both position and scale.
	struct KeyFrameVec3 {
		float time = 0.0f;                // when, in seconds from the clip's start
		glm::vec3 val = glm::vec3(0.0f);  // the value at that time
	};

	// One snapshot of a rotation at a moment in time.
	struct KeyFrameQuat {
		float time = 0.0f;
		glm::quat val = glm::quat(1.0f, 0.0f, 0.0f, 0.0f); // (w, x, y, z) = no rotation
	};

	// All the keyframes that move ONE object.
	// The three lists are separate, so each can have its own number of keys.
	struct TransformTrack {
		std::string targetName;           // name of the object to move
		std::vector <KeyFrameVec3> pos;
		std::vector <KeyFrameVec3> scales;
		std::vector <KeyFrameQuat> rot;
	};

	// One complete animation, such as "walk" or "reload".
	// Holds one track for each object that moves.
	struct AnimationClip {
		std::string name;
		float duration = 0.0f;            // length, in seconds
		bool looping = true;              // start again when it ends?
		std::vector<TransformTrack> tracks;
	};

	struct ObjBinding {
		GameObject* obj = nullptr;
		std::vector<size_t> trackIndices;
	};

	class AnimationComponent : public Component {
		COMPONENT(AnimationComponent)
	public:
		void Update(float deltaTime) override;
		void SetClip(AnimationClip* clip);
		void RegisterClip(const std::string& nmae, const std::shared_ptr<AnimationClip>& clip);
		void Play(const std::string& name, bool loop = true);
		bool IsPlaying() const;
	private:
		void BuildBindings();
		glm::vec3 Interpolate(const std::vector<KeyFrameVec3>& keys, float time);
		glm::quat Interpolate(const std::vector<KeyFrameQuat>& keys, float time);

	private:
		AnimationClip* my_clip = nullptr;
		float my_time = 0.0f;
		bool my_loop = true;
		bool my_isPlaying = false;

		std::unordered_map<std::string, std::shared_ptr<AnimationClip>> my_clips;
		std::unordered_map<GameObject*, std::unique_ptr<ObjBinding>> my_bindings;

	};
}