#pragma once
#ifndef WEAPONPICKUPTILE_H
#define WEAPONPICKUPTILE_H

#include "ITile.h"
#include "IWeapon.h"

class WeaponPickupTile :public ITile {
private:
    char character;
    IWeapon* weapon;
public:
        WeaponPickupTile(char ch, IWeapon* weapon);
        virtual char GetCharacter() const;
        virtual bool CanEnter(IENTITY& entity);
        virtual void Enter(IENTITY& entity);
};

#endif // !WEAPONPICKUPTILE_H
