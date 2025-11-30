#include "Position.h"

const Position Position::North = Position(0, -1);
const Position Position::South = Position(0, 1);
const Position Position::East = Position(1, 0);
const Position Position::West = Position(-1, 0);

Position::Position(int x, int y): x(x), y(y) {

}

Position::Position() : x(0), y(0) {}

int Position::GetX() const {
	return x;
}

int Position::GetY() const {
	return y;
}

Position Position::operator + (const Position rhs) const {
	Position tmp(*this);
	tmp += rhs;
	return tmp;
}

Position& Position:: operator += (const Position rhs) {
	x += rhs.x;
	y += rhs.y;
	return *this;
}

Position Position::operator - (const Position rhs) const {
	Position tmp(*this);
	tmp -= rhs;
	return tmp;
}

Position& Position:: operator -= (const Position rhs) {
	x -= rhs.x;
	y -= rhs.y;
	return *this;
}

bool Position::operator == (const Position rhs) const {
	return (x == rhs.x) && (y == rhs.y);
}

bool Position::operator != (const Position rhs) const {
	return !(*this == rhs);
}