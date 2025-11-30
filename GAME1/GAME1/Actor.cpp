#include "Actor.h"

Actor::Actor(char ch, Level& level, int health):ch(ch), level(level), health(health) {

}

char Actor::GetCharacter() const {
	return ch;
}

const Position& Actor::GetPosition() const {
	return pos;
}

void Actor::SetPosition(const Position& pos) {
	this->pos = pos;
}

void Actor::Move(const Position& direction) {
	auto newPos = pos + direction;
	level.MoveEntity(*this, newPos);
	dir = direction;
}

void Actor::SetWeapon(IWeapon* weapon) {
	weapons.push(weapon);
	weapon->Attach(*this);
}

IWeapon* Actor::GetWeapon() {
	return !weapons.empty() ? weapons.top() : NULL;
}

int Actor::GetHealth() const {
	return health;
}

void Actor::TakeDamage(int damage) {
	health -= damage;
	if (health <= 0) level.RemoveEntity(this);
}

