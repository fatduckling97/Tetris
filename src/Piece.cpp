#include <cstddef>

#include "../include/Piece.hpp"


namespace
{
	// Rotation states of every tetromino inside a 4x4 grid. State 0 is the spawn
	// orientation used by the NES version of Tetris. The states are stored instead
	// of being computed so a piece never drifts sideways or downwards while it is
	// rotating, which is how the original NES rotation behaves.
	const std::array<std::array<std::array<sf::Vector2i, Piece::CellCount>, 4>, 7> RotationStates =
	{ {
		// I
		{ {
			{ { sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(3, 1) } },
			{ { sf::Vector2i(2, 0), sf::Vector2i(2, 1), sf::Vector2i(2, 2), sf::Vector2i(2, 3) } },
			{ { sf::Vector2i(0, 2), sf::Vector2i(1, 2), sf::Vector2i(2, 2), sf::Vector2i(3, 2) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(1, 2), sf::Vector2i(1, 3) } },
		} },

		// J
		{ {
			{ { sf::Vector2i(0, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(1, 2) } },
			{ { sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(2, 2) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(0, 2), sf::Vector2i(1, 2) } },
		} },

		// L
		{ {
			{ { sf::Vector2i(2, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(1, 2), sf::Vector2i(2, 2) } },
			{ { sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(0, 2) } },
			{ { sf::Vector2i(0, 0), sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(1, 2) } },
		} },

		// O
		{ {
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
		} },

		// S
		{ {
			{ { sf::Vector2i(1, 0), sf::Vector2i(2, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(2, 2) } },
			{ { sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(0, 2), sf::Vector2i(1, 2) } },
			{ { sf::Vector2i(0, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(1, 2) } },
		} },

		// T
		{ {
			{ { sf::Vector2i(1, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(1, 2) } },
			{ { sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(1, 2) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(1, 2) } },
		} },

		// Z
		{ {
			{ { sf::Vector2i(0, 0), sf::Vector2i(1, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1) } },
			{ { sf::Vector2i(2, 0), sf::Vector2i(1, 1), sf::Vector2i(2, 1), sf::Vector2i(1, 2) } },
			{ { sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(1, 2), sf::Vector2i(2, 2) } },
			{ { sf::Vector2i(1, 0), sf::Vector2i(0, 1), sf::Vector2i(1, 1), sf::Vector2i(0, 2) } },
		} },
	} };
}


Piece::Piece()
	: m_pieceType(Tetromino::I)
	, m_piecePosition(3, 0)
	, m_rotation(0)
{

}

Piece::Piece(Tetromino type)
	: m_pieceType(type)
	, m_piecePosition(3, 0)
	, m_rotation(0)
{

}


void Piece::move(int dx, int dy)
{
	m_piecePosition.x += dx;
	m_piecePosition.y += dy;
}

void Piece::rotateClockwise()
{
	m_rotation = (m_rotation + 1) % 4;
}

void Piece::rotateCounterClockwise()
{
	m_rotation = (m_rotation + 3) % 4;
}

void Piece::setType(Tetromino type)
{
	m_pieceType = type;
	m_rotation = 0;
}

void Piece::setPosition(sf::Vector2i position)
{
	m_piecePosition = position;
}

Tetromino Piece::getType() const
{
	return m_pieceType;
}

sf::Vector2i Piece::getPosition() const
{
	return m_piecePosition;
}

int Piece::getRotation() const
{
	return m_rotation;
}

std::array<sf::Vector2i, Piece::CellCount> Piece::getLocalCells() const
{
	return getRotationCells(m_pieceType, m_rotation);
}

std::array<sf::Vector2i, Piece::CellCount> Piece::getCells() const
{
	std::array<sf::Vector2i, CellCount> cells = getLocalCells();

	for (sf::Vector2i& cell : cells)
		cell += m_piecePosition;

	return cells;
}

const std::array<sf::Vector2i, Piece::CellCount>& Piece::getBaseCells(Tetromino type)
{
	return getRotationCells(type, 0);
}

const std::array<sf::Vector2i, Piece::CellCount>& Piece::getRotationCells(Tetromino type, int rotation)
{
	const int index = toIndex(type);
	const int state = (rotation % 4 + 4) % 4;

	return RotationStates[static_cast<std::size_t>(index)][static_cast<std::size_t>(state)];
}

int Piece::toIndex(Tetromino type)
{
	const int index = static_cast<int>(type);

	return (index >= 0 && index < static_cast<int>(RotationStates.size())) ? index : 0;
}
