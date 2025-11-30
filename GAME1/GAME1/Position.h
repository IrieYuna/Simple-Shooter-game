#pragma once
#ifndef POSITION_H
#define POSITION_H



class Position
{
private:
	int x, y;
public:

	static const Position North;
	static const Position South;
	static const Position East;
	static const Position West;

	Position();
	Position(int x,int y);
	int GetX() const;
	int GetY() const;

	Position operator + (const Position rhs) const;
	Position& operator += (const Position rhs);
	Position operator - (const Position rhs) const;
	Position& operator -= (const Position rhs);
	bool operator == (const Position rhs) const;
	bool operator != (const Position rhs) const;
};

#endif

