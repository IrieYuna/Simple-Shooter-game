#include "FireBall.h"
#include "SingleProjectile.h"

FireBall::FireBall(Level& level, int damage, char ch) : level(level), damage(damage), ch(ch) {

}

void FireBall::Attach(IENTITY& entity) {

}

void FireBall::Fire(IENTITY& entity, const Position& pos) {
	level.SetEntity(new SingleProjectile(level, damage, ch, pos), entity.GetPosition()+pos);
}

bool FireBall::IsActive(IENTITY& entity) {
	return true;
}