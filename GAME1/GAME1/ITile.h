#pragma once
#ifndef ITILE_H
#define ITILE_H

#include "IEntity.h"

class ITile {
public:
	virtual char GetCharacter() const = 0;
	virtual bool CanEnter(IENTITY& entity) = 0;
	virtual void Enter(IENTITY& entity) = 0;
};

#endif ITILE_H
