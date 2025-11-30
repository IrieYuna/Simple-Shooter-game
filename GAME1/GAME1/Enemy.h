#pragma once
#ifndef ENEMY_H
#define ENEMY_H

#include "Actor.h"

class Enemy : public Actor {
private:
	int framecount;
public:
	Enemy(char ch, Level& level, int health);

	void FireProjectile();

	virtual void Collide(IENTITY* entity);
	virtual void Update();
};

#endif // !ENEMY_H
