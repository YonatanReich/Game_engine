#include "Engine.h"
#include "Application.h"
#include<GL/glew.h> // must come before glfw3.h
#include<GLFW/glfw3.h>
#include <iostream>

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

	Engine& Engine::getInstance() {
		static Engine instance;
		return instance;
	}

	bool Engine::Init(int width,int height) {
		if (!my_application) {
			return false;
		}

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

		glfwSetKeyCallback(my_window, keyCallBack);

		glfwMakeContextCurrent(my_window);

		if (glewInit() != GLEW_OK) {
			std::cout << "Failed to initialize GLEW" << std::endl;
			glfwTerminate();
			return false;
		}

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
			my_application->update(deltaTime);
			//Render
			my_graphicsAPI.SetClearColor(1.0f, 1.0f, 1.0f, 1.0f);
			my_graphicsAPI.ClearBuffers();
			my_renderQueue.Draw(my_graphicsAPI);
			glfwSwapBuffers(my_window);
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


}
