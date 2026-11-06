#pragma once

#include "player.h"
#include <glm/glm.hpp>
#include <vector>

const int CollectibleValue = 10;

struct Collectible {
	glm::vec2 position;
	int lane;
	int value;
	bool collected = false;};

extern std::vector<Collectible> collectibles;

void spawnCollectible(const glm::vec2 position, int lane, int value);
bool playerCollidesWithCollectible(const Player player,const Collectible collectible);
int collectCollidingCollectibles(const std::vector<Player> players);
//void removeCollectedCollectibles();
