#pragma once
#ifndef MULTIFIREBALL_H
#define MULTIFIREBALL_H

#include "Level.h"
#include "IWeapon.h"
#include <unordered_map>

class MultiFireBall : public IWeapon {
private:
	Level& level;
	int damage;
	char ch;
	unordered_map<IENTITY*, int> ammo;

public:
	MultiFireBall(Level& level, int damage, char ch);

	virtual void Attach(IENTITY& entity);
	virtual void Fire(IENTITY& entity, const Position& pos);
	virtual bool IsActive(IENTITY& entity);
private:
	void CreateProjectile(const Position& pos, const Position& dir);
};

#endif // !MULTIFIREBALL_H
