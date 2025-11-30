#pragma once
#ifndef FIREBALL_H
#define FIREBALL_H

#include "Level.h"
#include "IWeapon.h"

class FireBall : public IWeapon {
private:
	Level& level;
	int damage;
	char ch;

public:
	FireBall(Level& level, int damage, char ch);

	virtual void Attach(IENTITY& entity);
	virtual void Fire(IENTITY& entity, const Position& pos);
	virtual bool IsActive(IENTITY& entity);
};

#endif // !FIREBALL_H
