#include "MultiFireBall.h"
#include "SingleProjectile.h"

MultiFireBall::MultiFireBall(Level& level, int damage, char ch) : level(level), damage(damage), ch(ch) {

}

void MultiFireBall::Attach(IENTITY& entity) {
	ammo[&entity] = 10;
}

void MultiFireBall::Fire(IENTITY& entity, const Position& pos) {

	ammo[&entity]--;

	CreateProjectile(entity.GetPosition(), Position::North);
	CreateProjectile(entity.GetPosition(), Position::South);
	CreateProjectile(entity.GetPosition(), Position::East);
	CreateProjectile(entity.GetPosition(), Position::West);
}

bool MultiFireBall::IsActive(IENTITY& entity) {
	auto iter = ammo.find(&entity);

	if (iter == ammo.end()) return false;

	if ((*iter).second <= 0) {
		ammo.erase(iter);
		return false;
	}

	return true;
}

void MultiFireBall::CreateProjectile(const Position& pos, const Position& dir) {
	level.SetEntity(new SingleProjectile(level, damage, ch, dir), dir + pos);
}