#include "Enemy.h"
#include <iostream>
#include <Windows.h>

Enemy::Enemy(char ch, Level& level, int health) :
	Actor(ch, level, health) {
	framecount = 0;
	dir = Position::North;
}


void Enemy::Collide(IENTITY* entity) {
	level.RemoveEntity(this);
}

void Enemy::Update() {

	if (rand() % 3 == 0 && !weapons.empty()) weapons.top()->Fire((*this), dir);

	if (framecount++ <= 6) return;

	auto fix = rand() % 4 + 1;

	if (fix == 1) Move(Position::North);
	else if (fix == 2) Move(Position::South);
	else if (fix == 3) Move(Position::West);
	else if (fix == 4) Move(Position::East);
	else return;

	framecount = 0;
}



void Enemy::FireProjectile() {
	if (weapons.empty()) return;

	if (!weapons.top()->IsActive(*this)) {
		weapons.pop();
		if (weapons.empty()) return;
	}

	if (weapons.empty()) return;

	weapons.top()->Fire(*this, dir);
}

