#pragma once
#ifndef LEVEL_H
#define LEVEL_H

#include "ITile.h"
#include "IEntity.h"
#include <vector>

using namespace std;

class Level {
private:
	bool isUpdating;
	bool HasEnded;
	vector<IENTITY*> EntityToRemove;

	int width, height;
	vector<ITile*> tiles;
	vector<IENTITY*> entities;

	int GetIndexForXY(int x, int y) const;
	void SetCharacter(char ch, int x, int y);
	IENTITY* GetEntityAt(const Position& pos) const;
	
public:
	Level(int w, int h);
	int GetWidth() const;
	int GetHeight() const;
	void EndLevel();
	bool HasLevelEnded() const;

	void SetTile(ITile& tile, Position pos);
	void SetTiles(ITile& tile, Position from, Position to);
	void SetEntity(IENTITY* entity, Position pos);
	void RemoveEntity(IENTITY* entity);
	bool MoveEntity(IENTITY& entity, Position pos);

	void RenderAll();

	void Update();
};

#endif // !LEVEL_H
