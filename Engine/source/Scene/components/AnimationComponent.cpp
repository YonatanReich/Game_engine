#include "Scene/components/AnimationComponent.h"
#include "Scene/GameObject.h"
#include <cmath>
namespace my_eng {
	// Runs once per frame. Moves the animation's clock forward, then
	// poses every animated object to match the new time.
	void AnimationComponent::Update(float deltaTime) {
		// Nothing to do if there is no clip, or it isn't playing
		if (!my_clip || !my_isPlaying) {
			return;
		}

		// Move the clock forward by the time the last frame took
		my_time += deltaTime;

		// Did we go past the end of the clip?
		if (my_time > my_clip->duration) {
			if (my_loop) {
				// Looping: wrap around, keeping the leftover time.
				// e.g. time 2.1 in a 2.0 second clip becomes 0.1
				my_time = std::fmod(my_time, my_clip->duration);
			}
			else {
				// Not looping: rewind the clock and stop
				my_time = 0.0f;
				my_isPlaying = false;
				return;
			}
		}

		// Each binding pairs one object with the tracks that move it
		for (auto& binding : my_bindings) {
			auto& obj = binding.first;                          // the object to move
			auto& trackIndices = binding.second->trackIndices;  // which tracks in the clip belong to it

			for (auto i : trackIndices) {
				auto& track = my_clip->tracks[i];

				// For each list that has keyframes, work out the value at
				// my_time and apply it. Empty list = leave that part alone.
				if (!track.pos.empty()) {
					auto pos = Interpolate(track.pos, my_time);
					obj->SetPos(pos);
				}
				if (!track.rot.empty()) {
					auto rot = Interpolate(track.rot, my_time);
					obj->SetRot(rot);
				}
				if (!track.scales.empty()) {
					auto scale = Interpolate(track.scales, my_time);
					obj->SetScale(scale);
				}
			}
		}
	}

	bool AnimationComponent::IsPlaying() const{
		return my_isPlaying;
	}



	void AnimationComponent::BuildBindings() {
		my_bindings.clear();
		if (!my_clip) {
			return;
		}

		for (size_t i = 0; i < my_clip->tracks.size(); ++i) {
			auto& track = my_clip->tracks[i];
			auto targetObj = my_owner->FindChildByNAme(track.targetName);
			if (targetObj) {
				auto it = my_bindings.find(targetObj);
				if (it != my_bindings.end()) {
					it->second->trackIndices.push_back(i);
				}
				else {
					auto binding = std::make_unique<ObjBinding>();
					binding->obj = targetObj;
					binding->trackIndices.push_back(i);
					my_bindings.emplace(targetObj, std::move(binding));
				}
			}
		}
	}

	void AnimationComponent::SetClip(AnimationClip* clip) {
		my_clip = clip;
		BuildBindings();
	}

	void AnimationComponent::RegisterClip(const std::string& name, const std::shared_ptr<AnimationClip>& clip) {
		my_clips[name] = clip;
	}

	void AnimationComponent::Play(const std::string& name, bool loop) {
		//Given clip was already playing
		if (my_clip && my_clip->name == name) {
			my_time = 0.0f;
			my_isPlaying = true;
			my_loop = loop;
		}
		else {
			auto it = my_clips.find(name);
			if (it != my_clips.end()) {
				SetClip(it->second.get());
				my_time = 0.0f;
				my_isPlaying = true;
				my_loop = loop;
			}
		}

	}
	
	// Returns the value at `time`, blending between the two nearest keyframes.
// Keys must be sorted by time, earliest first.
	glm::vec3 AnimationComponent::Interpolate(const std::vector<KeyFrameVec3>& keys, float time) {
		// No keyframes: nothing to blend, return a default
		if (keys.empty()) {
			return glm::vec3(0.0f);
		}

		// Only one keyframe: the value never changes
		if (keys.size() == 1) {
			return keys[0].val;
		}

		// Before the first keyframe: hold the first value
		if (time <= keys.front().time) {
			return keys.front().val;
		}

		// After the last keyframe: hold the last value
		if (time >= keys.back().time) {
			return keys.back().val;
		}

		size_t i0 = 0; // the keyframe just before `time`
		size_t i1 = 0; // the keyframe just after `time`

		// Find the first keyframe at or after `time`
		for (size_t i = 1; i < keys.size(); ++i) {
			if (time <= keys[i].time) {
				i1 = i;
				break;
			}
		}

		// The one before it (the check avoids going below index 0)
		i0 = i1 > 0 ? i1 - 1 : 0;

		// Safety check: `time` really is between the two keyframes
		if (time >= keys[i0].time && time <= keys[i1].time) {
			// Length of the gap between the two keyframes, in seconds
			float deltaTime = keys[i1].time - keys[i0].time;
			// How far through the gap we are: 0 = at i0, 1 = at i1
			float k = (time - keys[i0].time) / deltaTime;
			// Go that fraction of the way from the first value to the second
			return glm::mix(keys[i0].val, keys[i1].val, k);
		}

		// Fallback, not reached if the keys are sorted
		return keys.back().val;
	}

	glm::quat AnimationComponent::Interpolate(const std::vector<KeyFrameQuat>& keys, float time) {
		// No keyframes: nothing to blend, return a default
		if (keys.empty()) {
			return glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
		}

		// Only one keyframe: the value never changes
		if (keys.size() == 1) {
			return keys[0].val;
		}

		// Before the first keyframe: hold the first value
		if (time <= keys.front().time) {
			return keys.front().val;
		}

		// After the last keyframe: hold the last value
		if (time >= keys.back().time) {
			return keys.back().val;
		}

		size_t i0 = 0; // the keyframe just before `time`
		size_t i1 = 0; // the keyframe just after `time`

		// Find the first keyframe at or after `time`
		for (size_t i = 1; i < keys.size(); ++i) {
			if (time <= keys[i].time) {
				i1 = i;
				break;
			}
		}

		// The one before it (the check avoids going below index 0)
		i0 = i1 > 0 ? i1 - 1 : 0;

		// Safety check: `time` really is between the two keyframes
		if (time >= keys[i0].time && time <= keys[i1].time) {
			// Length of the gap between the two keyframes, in seconds
			float deltaTime = keys[i1].time - keys[i0].time;
			// How far through the gap we are: 0 = at i0, 1 = at i1
			float k = (time - keys[i0].time) / deltaTime;
			// Go that fraction of the way from the first value to the second
			return glm::slerp(keys[i0].val, keys[i1].val, k);
		}

		// Fallback, not reached if the keys are sorted
		return keys.back().val;
	}
}