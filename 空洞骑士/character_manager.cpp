#include "enemy.h"
#include "player.h"
#include "character_manager.h"
#include "bullet_time_manager.h"

CharacterManager* CharacterManager::instance = nullptr;

CharacterManager* CharacterManager::get_instance()
{
	if (!instance)
		instance = new CharacterManager();

	return instance;
}

void CharacterManager::on_input(const ExMessage& msg)
{
	player->on_input(msg);
}

void CharacterManager::on_update(float delta)
{
	enemy->on_update(delta);
	player->on_update(delta);
}

void CharacterManager::on_render()
{
	enemy->on_render();
	bullet_time_manager->post_process();
	player->on_render();
}

CharacterManager::CharacterManager()
{
	enemy = new Enemy();
	player = new Player();
}

CharacterManager::~CharacterManager()
{
	delete enemy;
	delete player;
}