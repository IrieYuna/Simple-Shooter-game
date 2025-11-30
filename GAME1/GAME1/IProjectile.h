#pragma once
#ifndef IPROJECTILE_H
#define IPROJECTILE_H

#include "IEntity.h"

class IProjectile :public IENTITY {
public:
	virtual int GetDamage() = 0;
	virtual char GetCharacter() const = 0;
	virtual const Position& GetPosition() const = 0;
	virtual void SetPosition(const Position& pos) = 0;
	virtual void Collide(IENTITY* entity) = 0;
	virtual void Update() = 0;
};

#endif
