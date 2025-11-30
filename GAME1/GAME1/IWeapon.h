#pragma once
#ifndef IWEAPON_H
#define IWEAPON_H

#include "IEntity.h"

class IWeapon {
public:
	virtual void Attach(IENTITY& entity) = 0;
	virtual void Fire(IENTITY& entity, const Position& pos) = 0;
	virtual bool IsActive(IENTITY& entity) = 0;
};

#endif // !IWEAPON_H
