#pragma once

#include "character.h"
#define character_manager CharacterManager::get_instance()


class CharacterManager
{
private:
	static CharacterManager* instance;

	Character* enemy = nullptr;
	Character* player = nullptr;
public:
	static CharacterManager* get_instance();

	Character* get_enemy()
	{
		return enemy;
	}

	Character* get_player()
	{
		return player;
	}

	void on_input(const ExMessage& msg);
	void on_update(float delta);
	void on_render();
private:
	CharacterManager();
	~CharacterManager();
};