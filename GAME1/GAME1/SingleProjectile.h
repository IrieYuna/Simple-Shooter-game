#pragma once
#ifndef SINGLEPROJECTILE_H
#define SINGLEPROJECTILE_H

#include "IProjectile.h"
#include "Position.h"
#include "Level.h"

class SingleProjectile :public IProjectile {
private:
	unsigned int frameCount;
	Level& level;
	char character;
	int damage;
	Position velocity;
	Position pos;
public:
	SingleProjectile(Level& level, int damage, char ch, const Position& velocity);

	virtual int GetDamage();
	virtual char GetCharacter() const;
	virtual const Position& GetPosition() const;
	virtual void SetPosition(const Position& pos);
	virtual void Collide(IENTITY* entity);
	virtual void Update();
};

#endif // !SINGLEPROJECTILE_H
