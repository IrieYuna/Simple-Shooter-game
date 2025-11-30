#pragma once
#ifndef PLAYER_H
#define PLAYER_H

#include "Actor.h"

class Player: public Actor {
public:
	Player(char ch, Level& level, int health);

	void FireProjectile();

	virtual void Collide(IENTITY* entity);
	virtual void TakeDamage(int damage);
	virtual void Update();
};

#endif // !PLAYER_H
