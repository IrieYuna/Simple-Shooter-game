#include "Level.h"
#include <iostream>
#include <Windows.h>


Level::Level(int w, int h) :
	width(w), height(h), tiles(width*height), isUpdating(false), HasEnded(false) {
	
}

int Level::GetIndexForXY(int x, int y) const {
	return y * width + x;
}

int Level::GetWidth() const {
	return width;
}
int Level::GetHeight() const {
	return height;
}

void Level::SetTile(ITile& tile, Position pos) {
	tiles[GetIndexForXY(pos.GetX(), pos.GetY())] = &tile;

}
void Level::SetTiles(ITile& tile, Position from, Position to) {
	for (auto x = from.GetX();x <= to.GetX();x++)
		for (auto y = from.GetY();y <= to.GetY();y++) 
			tiles[GetIndexForXY(x,y)] = &tile;
		
}
void Level::SetEntity(IENTITY* entity, Position pos) {
	auto tile = tiles[GetIndexForXY(pos.GetX(), pos.GetY())];
	if (!tile->CanEnter(*entity)) return;

	entities.push_back(entity);
	entity->SetPosition(pos);

	SetCharacter((entity)->GetCharacter(), pos.GetX(), pos.GetY());
}
bool Level::MoveEntity(IENTITY& entity, Position pos) {
	if (pos.GetX() < 0 || pos.GetX() >= width || pos.GetY() < 0 || pos.GetY() >= height) return false;
	auto TileToEnter = tiles[GetIndexForXY(pos.GetX(), pos.GetY())];
	if (!TileToEnter->CanEnter(entity)) return false;

	TileToEnter->Enter(entity);

	auto entityToEnter = GetEntityAt(pos);

	if (entityToEnter != NULL) {
		entityToEnter->Collide(&entity);
		entity.Collide(entityToEnter);
	}


	auto oldPos = entity.GetPosition();
	auto oldTile = tiles[GetIndexForXY(oldPos.GetX(), oldPos.GetY())];

	SetCharacter(oldTile->GetCharacter(), oldPos.GetX(), oldPos.GetY());
	SetCharacter(entity.GetCharacter(), pos.GetX(), pos.GetY());

	entity.SetPosition(pos);
	return true;
}

void Level::RenderAll() {

	for (auto x = 0;x < width;x++)
		for (auto y = 0;y < height;y++) {
			auto tile = tiles[GetIndexForXY(x, y)];
			SetCharacter(tile->GetCharacter(), x, y);
		}

	for (auto i = entities.begin();i != entities.end();i++) {
		auto entity = *i;
		auto pos = entity->GetPosition();
		SetCharacter(entity->GetCharacter(), pos.GetX(), pos.GetY());
	}
}

void Level::SetCharacter(char ch, int x, int y) {
	COORD pos = { x,y };
	HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(output, pos);
	cout << ch;
}

void Level::Update() {
	isUpdating = true;
	for (auto i = 0; i != entities.size(); i++) entities[i]->Update();
	isUpdating = false;

	for (auto i : EntityToRemove) RemoveEntity(i);
	EntityToRemove.clear();
}

void Level::RemoveEntity(IENTITY* entity) {
	if (isUpdating) {
		for (auto i = EntityToRemove.begin();i != EntityToRemove.end();i++)
			if ((*i) == entity) return;
		EntityToRemove.push_back(entity);
		return;
	}

	Position pos = (entity)->GetPosition();
	auto tile = tiles[GetIndexForXY(pos.GetX(), pos.GetY())];

	for (auto i = entities.begin();i != entities.end();i++) {
		if (*i != entity) continue;

		delete(*i);
		entities.erase(i);
		break;
	}

	SetCharacter(tile->GetCharacter(), pos.GetX(), pos.GetY());

	return;
}

IENTITY* Level::GetEntityAt(const Position& pos) const {

	for (auto i = entities.begin(); i != entities.end();i++) {
		if ((*i)->GetPosition() == pos) return (*i);
	}

	return NULL;

}

void Level::EndLevel() {
	HasEnded = true;
}

bool Level::HasLevelEnded() const {
	return HasEnded;
}