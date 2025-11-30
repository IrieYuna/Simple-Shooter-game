#include "WeaponPickupTile.h"
#include "IActor.h"
#include <iostream>

WeaponPickupTile::WeaponPickupTile(char ch, IWeapon* weapon): character(ch), weapon(weapon) {

}

char WeaponPickupTile::GetCharacter() const {
	return character;
}

bool WeaponPickupTile::CanEnter(IENTITY& entity) {
	return true;
}

void WeaponPickupTile::Enter(IENTITY& entity) {

	auto actor = dynamic_cast<IActor*>(&entity);

	if (actor == NULL) return;

	actor->SetWeapon(weapon);
}