#pragma once
#ifndef MULTISHOT_H
#define MULTISHOT_H
#include "Level.h"
#include "IWeapon.h"
#include <unordered_map>

class MultiShot : public IWeapon {
private:
	Level& level;
	int damage;
	char ch;
	unordered_map<IENTITY*, int> ammo;

public:
	MultiShot(Level& level, int damage, char ch);

	virtual void Attach(IENTITY& entity);
	virtual void Fire(IENTITY& entity, const Position& dir);
	virtual bool IsActive(IENTITY& entity);
private:
	void CreateProjectile(const Position& pos, const Position& dir);
};

#endif // !MultiShot_H