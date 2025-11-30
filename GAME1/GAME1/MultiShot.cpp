#include "MultiShot.h"
#include "SingleProjectile.h"

MultiShot::MultiShot(Level& level, int damage, char ch) : level(level), damage(damage), ch(ch) {

}

void MultiShot::Attach(IENTITY& entity) {
	ammo[&entity] = 10;
}

void MultiShot::Fire(IENTITY& entity, const Position& dir) {

	ammo[&entity]--;

	CreateProjectile(entity.GetPosition(), dir);
	Position pos = const_cast<Position&>(dir);
	
	if (pos == Position::North || pos == Position::South) {
		CreateProjectile(entity.GetPosition() + Position(1, 0), dir);
		CreateProjectile(entity.GetPosition() + Position(-1, 0), dir);
	}
	else {
		CreateProjectile(entity.GetPosition() + Position(0, 1), dir);
		CreateProjectile(entity.GetPosition() + Position(0, -1), dir);
	}
}

bool MultiShot::IsActive(IENTITY& entity) {
	auto iter = ammo.find(&entity);

	if (iter == ammo.end()) return false;

	if ((*iter).second <= 0) {
		ammo.erase(iter);
		return false;
	}

	return true;
}

void MultiShot::CreateProjectile(const Position& pos, const Position& dir) {
	level.SetEntity(new SingleProjectile(level, damage, ch, dir), dir + pos);
}