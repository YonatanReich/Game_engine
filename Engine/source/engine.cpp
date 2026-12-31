#include "Engine.h"
#include "Application.h"
#include<GL/glew.h> // must come before glfw3.h
#include<GLFW/glfw3.h>
#include <iostream>
#include "Scene/Component.h"
#include"Scene/components/CameraComponent.h"

namespace my_eng {


	void keyCallBack(GLFWwindow* windoe, int key, int, int action, int) {
		auto& InputManager = my_eng::Engine::getInstance().GetInputManager();
		if (action == GLFW_PRESS) {
			InputManager.SetKeyPressed(key, true);
		}
		if (action == GLFW_RELEASE) {
			InputManager.SetKeyPressed(key, false);
		}
	}

	void mouseButtonCalback(GLFWwindow* window, int button, int action, int) {
		auto& InputManager = my_eng::Engine::getInstance().GetInputManager();
		if (action == GLFW_PRESS) {
			InputManager.SetMouseButtunPressed(button, true);
		}
		if (action == GLFW_RELEASE) {
			InputManager.SetMouseButtunPressed(button, false);
		}
	}

	void cursorPosCallback(GLFWwindow* window, double xPos, double yPos) {
		auto& InputManager = my_eng::Engine::getInstance().GetInputManager();
		// Old pos is advanced once per frame in Run(), so several events per frame accumulate
		glm::vec2 curPos(static_cast<float>(xPos), static_cast<float>(yPos));
		InputManager.setMousePosNew(curPos);
		InputManager.SetMousePosChanged(true);
	}

	Engine& Engine::getInstance() {
		static Engine instance;
		return instance;
	}

	bool Engine::Init(int width,int height) {
		if (!my_application) {
			return false;
		}

		Scene::RegisterTypes();
		my_application->RegisterTypes();

		if (!glfwInit()) {
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		


		my_window = glfwCreateWindow(width,height, "Game Engine", NULL, NULL);

		//If the window fails to be created, print an error message and return -1
		if (my_window == nullptr) {
			std::cout << "Error opening window" << std::endl;
			glfwTerminate();
			return false;
		}
		//register Keyboard, cursor and curser pos functions
		glfwSetInputMode(my_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		glfwSetKeyCallback(my_window, keyCallBack);
		glfwSetMouseButtonCallback(my_window, mouseButtonCalback);
		glfwSetCursorPosCallback(my_window, cursorPosCallback);

		glfwMakeContextCurrent(my_window);

		if (glewInit() != GLEW_OK) {
			std::cout << "Failed to initialize GLEW" << std::endl;
			glfwTerminate();
			return false;
		}
		my_graphicsAPI.Init();
		my_physicsManager.Init();
		return my_application->Init();
	}


	void Engine::Run() {
		if (!my_application) {
			return;
		}
		my_lastTimePoint = std::chrono::high_resolution_clock::now();
		//Window loop
		while (!glfwWindowShouldClose(my_window) && !my_application->NeedsToBeClosed()) {
			//Process events
			glfwPollEvents();
			//Update 
			auto now = std::chrono::high_resolution_clock::now();
			float deltaTime = std::chrono::duration<float>(now - my_lastTimePoint).count();
			my_lastTimePoint = std::chrono::high_resolution_clock::now();

			my_physicsManager.Update(deltaTime);
			my_application->update(deltaTime);
			//Render
			my_graphicsAPI.SetClearColor(1.0f, 1.0f, 1.0f, 1.0f);
			my_graphicsAPI.ClearBuffers();

			//Update the Camera
			CameraData camData;
			std::vector<LightData> lights;
			int width;
			int height;
			glfwGetWindowSize(my_window, &width, &height);
			float aspect = static_cast<float>(width) / static_cast<float>(height);
			if (my_curScene) {
				if (auto camObj = my_curScene->GetMainCamera()) {
					//We will implement logic for camera matrix update here
					auto camComp = camObj->GetComponent<CameraComponent>();
					if (camComp) {
						camData.viewMatrix = camComp->GetViewMatrix();
						camData.projMatrix = camComp->GetProjectionMatrix(aspect);
						camData.pos = camObj->GetWorldPosition();
					}
				}

				lights = my_curScene->CollectLights();
			}

			my_renderQueue.Draw(my_graphicsAPI, camData,lights);
			glfwSwapBuffers(my_window);

			//Update the poisiton of the cursor
			my_inputManager.setMousePosOld(my_inputManager.GetMousePosNew());
			my_inputManager.SetMousePosChanged(false);
		}

	}
	void Engine::Destroy() {
		if (my_application) {
			my_application->Destroy();
			my_application.reset();
			glfwTerminate();
			my_window = nullptr;
		}

	}

	void Engine::SetApplication(Application* app) {
		//The poin
		my_application.reset(app);
	}
	Application* Engine::GetApplication() {
		return my_application.get();
	}

	InputManager& Engine::GetInputManager(){
		return my_inputManager;
}
	GraphicsAPI& Engine::GetGraphicsAPI() {
		return my_graphicsAPI;
	}

	RenderQueue& Engine::GetRenderQueue() {
		return my_renderQueue;
	}

	FileSystem& Engine::GetFileSys() {
		return my_fileSys;
	}

	TextureManager& Engine::GetTextureManager() {
		return my_textureManager;
	}

	PhysicsManager& Engine::GetPhysicsManager() {
		return my_physicsManager;
	}



	void Engine::SetScene(Scene* scene) {
		my_curScene.reset(scene);
	}
	Scene* Engine::GetScene() {
		return my_curScene.get();
	}

}
