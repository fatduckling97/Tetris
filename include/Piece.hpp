#pragma once

#include <SFML/Graphics.hpp>
#include <array>


enum class Tetromino
{
	I, J, L, O, S, T, Z
};


class Piece
{
public:
static constexpr int					GridSize = 4;
static constexpr int					CellCount = 4;

										Piece();
explicit								Piece(Tetromino type);

void									move(int dx, int dy);
void									rotateClockwise();
void									rotateCounterClockwise();

void									setType(Tetromino type);
void									setPosition(sf::Vector2i position);

Tetromino								getType() const;
sf::Vector2i							getPosition() const;
int										getRotation() const;

// Absolute board coordinates of the four blocks of the piece.
std::array<sf::Vector2i, CellCount>		getCells() const;

// Coordinates of the four blocks relative to the position of the piece.
std::array<sf::Vector2i, CellCount>		getLocalCells() const;

static const std::array<sf::Vector2i, CellCount>&	getBaseCells(Tetromino type);
static int								toIndex(Tetromino type);

private:
static const std::array<sf::Vector2i, CellCount>&	getRotationCells(Tetromino type, int rotation);

	Tetromino								m_pieceType;
	sf::Vector2i							m_piecePosition;
	int										m_rotation;

};
