// This file is meant for testing purposes
// It serves as a placeholder for the game state manager
// Use this file to test your features

#include "default_game_state.hpp"
#include "../GameEngine/Engine/engine.hpp"

struct Temp
{
	float x;
};

ObjectManager<1024> objectManager;

void DefaultGameState::load()
{

}

void DefaultGameState::initialise()
{
	objectManager.registerComponent<Temp>();

	Prefab prefab = objectManager.createPrefab();
	objectManager.addComponent<Temp>(prefab);
	objectManager.getComponent<Temp>(prefab).x = 10;

	Object obj1 = objectManager.createObjectInstance(prefab);

	Object obj2 = objectManager.createObjectInstance(prefab);
	objectManager.getComponent<Temp>(obj2).x = 20;

	for (size_t index : objectManager.getComponentPool<Temp>().getAllActiveIndexes())
	{
		objectManager.getComponentPool<Temp>().getComponent(index).x += 10;
	}

	for (size_t index : objectManager.getAllActiveIndexes())
	{
		LOG(std::to_string(objectManager.getComponent<Temp>(index).x));
	}
}

void DefaultGameState::update()
{

}

void DefaultGameState::draw()
{

}

void DefaultGameState::free()
{
	objectManager.reset();
}

void DefaultGameState::unload()
{

}