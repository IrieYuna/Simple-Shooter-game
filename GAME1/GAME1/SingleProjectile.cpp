#include "SingleProjectile.h"
#include "IActor.h"

SingleProjectile::SingleProjectile(Level& level, int damage, char ch, const Position& velocity): 
	level(level), damage(damage), character(ch), velocity(velocity), frameCount(0) {

}

int SingleProjectile::GetDamage() {
	return damage;
}

char SingleProjectile::GetCharacter() const {
	return character;
}

const Position& SingleProjectile::GetPosition() const {
	return pos;
}

void SingleProjectile::SetPosition(const Position& pos) {
	this->pos = pos;
}

void SingleProjectile::Collide(IENTITY* entity) {
	auto actor = dynamic_cast<IActor*>(entity);
	if (actor != NULL) actor->TakeDamage(10);
	level.RemoveEntity(entity);
}

void SingleProjectile::Update() {
	if (++frameCount < 0) return;

	frameCount = 0;
	if (!level.MoveEntity(*this, pos + velocity)) Collide(this);
}