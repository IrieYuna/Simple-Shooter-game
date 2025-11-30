#include "Player.h"
#include "IActor.h"

Player::Player(char ch, Level& level, int health):
	Actor(ch,level,health) {}


void Player::Collide(IENTITY* entity) {
	TakeDamage(100);
}

void Player::TakeDamage(int damage) {
	Actor::TakeDamage(damage);
	if (GetHealth() <= 0) level.EndLevel();
}

void Player::Update() {
}

void Player::FireProjectile() {
	if (weapons.empty()) return;

	if (!weapons.top()->IsActive(*this)) {
		weapons.pop();

		if (weapons.empty()) return;
	}

	weapons.top()->Fire(*this, dir);
}

