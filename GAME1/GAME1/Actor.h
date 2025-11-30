#pragma once
#ifndef ACTOR_H
#define ACTOR_H

#include "IEntity.h"
#include "Level.h"
#include "IWeapon.h"
#include <stack>
#include "IActor.h"

class Actor : public IENTITY, public IActor {
private:
	char ch;
	Position pos;
	int health;
protected:
	Position dir;
	Level& level;
	std::stack<IWeapon*> weapons;
public:
	bool EnableMove = true;

	Actor(char ch, Level& level, int health);

	virtual void Move(const Position& direction);

	virtual IWeapon* GetWeapon();
	void SetWeapon(IWeapon* weapon);
	virtual int GetHealth() const;
	virtual void TakeDamage(int damage);

	virtual char GetCharacter() const;
	virtual const Position& GetPosition() const;
	virtual void SetPosition(const Position& pos);
};

#endif // !ACTOR_H
