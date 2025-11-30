#pragma once
#ifndef IENTITY_H
#define IENTITY_H 

#include "Position.h"

class IENTITY {
public:
	virtual char GetCharacter() const = 0;
	virtual const Position& GetPosition() const = 0;
	virtual void SetPosition(const Position& pos) = 0;
	virtual void Collide(IENTITY* entity) = 0;
	virtual void Update() = 0;
};

#endif IENTITY_H
