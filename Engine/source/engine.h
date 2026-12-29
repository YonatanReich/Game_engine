#pragma once
#include "input/InputManager.h"
#include "graphics/GraphicsAPI.h"
#include "graphics/Texture.h"
#include"render/RenderQueue.h"
#include"Scene/Scene.h"
#include <memory>
#include <chrono>
#include "io/FileSystem.h"
#include "physics/PhysicsManager.h"



struct GLFWwindow;

namespace my_eng
{
	class Application;
	class Engine
	{
	public:
		static Engine& getInstance();

	private:
		// Default constructor: private so nobody outside the class can create an
	// InputManager. Only the class itself can (via a static accessor), which
	// is what makes it a singleton.
		Engine() = default;

		// Copy constructor: deleted so the single instance can't be duplicated.
		// A copy would have its own key/mouse state, out of sync with the real one.
		Engine(const Engine&) = delete;

		// Move constructor: deleted so the instance can't be "moved out" into a
		// new object, which would leave the original in a moved-from, invalid state.
		Engine(Engine&&) = delete;

		// Copy assignment: deleted so one InputManager can't overwrite another's
		// state. Returns a reference (the standard signature) so it truly
		// replaces the implicit one.
		Engine& operator=(const Engine&) = delete;

		// Move assignment: deleted for the same reason as the move constructor.
		Engine& operator=(Engine&&) = delete;
	public:

		bool Init(int width,int height);
		void Run();
		void Destroy();

		void SetApplication(Application* app);
		Application* GetApplication();
		InputManager& GetInputManager();
		GraphicsAPI& GetGraphicsAPI();
		RenderQueue& GetRenderQueue();
		FileSystem& GetFileSys();
		TextureManager& GetTextureManager();
		PhysicsManager& GetPhysicsManager();


		//Scene functions
		void SetScene(Scene* scene);
		Scene* GetScene();

	private:
		std::unique_ptr<Application> my_application;
		std::chrono::steady_clock::time_point my_lastTimePoint;
		GLFWwindow* my_window = nullptr;
		InputManager my_inputManager;
		GraphicsAPI my_graphicsAPI;
		RenderQueue my_renderQueue;
		TextureManager my_textureManager;
		std::unique_ptr<Scene> my_curScene;
		FileSystem my_fileSys;
		PhysicsManager my_physicsManager;
	};
}