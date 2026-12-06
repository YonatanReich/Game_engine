#include "Game.h"
#include <eng.h>

int main() {
	Game* game = new Game();
	my_eng::Engine& engine = my_eng::Engine::getInstance();
	//Pass the game to the engine
	engine.SetApplication(game);
	//Initalize and run the game
	if (engine.Init(1200,720)) {
		engine.Run();
	}

	engine.Destroy();
	return 0;
}