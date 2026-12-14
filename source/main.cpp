#include "Game.h"
#include <eng.h>
#include"Engine.h"
int main() {
	Game* game = new Game();
	my_eng::Engine& engine = my_eng::Engine::getInstance();
	//Pass the game to the engine
	engine.SetApplication(game);
	//Initalize and run the game
	if (engine.Init(2000,1440)) {
		engine.Run();
	}

	engine.Destroy();
	return 0;
}