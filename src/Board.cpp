#include "../include/Board.hpp"


Board::Board()
	: m_boardWidth(10)
	, m_boardHeight(20)
	, m_tile(16)
	, m_tiles()
	, m_tileTypes()
{

}

Board::~Board()
{

}

TileState Board::getTileState(int x, int y) const
{
	if (!isInside(x, y))
		return TileState::empty;

	return m_tiles[y * m_boardWidth + x];
}

TileState Board::setTileState(int x, int y, TileState state)
{
	if (!isInside(x, y))
		return TileState::empty;

	const int index = y * m_boardWidth + x;

	m_tiles[index] = state;

	if (state == TileState::empty)
		m_tileTypes[index] = Tetromino::I;

	return m_tiles[index];
}

int Board::getTileHeight() const
{
	return m_boardHeight;
}

int Board::getTileWidth() const
{
	return m_boardWidth;
}

int Board::getTileSize() const
{
	return m_tile;
}

bool Board::isInside(int x, int y) const
{
	return x >= 0 && x < m_boardWidth && y >= 0 && y < m_boardHeight;
}

Tetromino Board::getTileType(int x, int y) const
{
	if (!isInside(x, y))
		return Tetromino::I;

	return m_tileTypes[y * m_boardWidth + x];
}

void Board::setTileType(int x, int y, Tetromino type)
{
	if (!isInside(x, y))
		return;

	const int index = y * m_boardWidth + x;

	m_tiles[index] = TileState::filled;
	m_tileTypes[index] = type;
}

bool Board::isRowFull(int y) const
{
	if (y < 0 || y >= m_boardHeight)
		return false;

	for (int x = 0; x < m_boardWidth; ++x)
	{
		if (m_tiles[y * m_boardWidth + x] == TileState::empty)
			return false;
	}

	return true;
}

void Board::removeRow(int y)
{
	if (y < 0 || y >= m_boardHeight)
		return;

	// Move every row above the removed one down by one tile.
	for (int row = y; row > 0; --row)
	{
		for (int x = 0; x < m_boardWidth; ++x)
		{
			const int from = (row - 1) * m_boardWidth + x;
			const int to = row * m_boardWidth + x;

			m_tiles[to] = m_tiles[from];
			m_tileTypes[to] = m_tileTypes[from];
		}
	}

	for (int x = 0; x < m_boardWidth; ++x)
	{
		m_tiles[x] = TileState::empty;
		m_tileTypes[x] = Tetromino::I;
	}
}

void Board::clear()
{
	m_tiles.fill(TileState::empty);
	m_tileTypes.fill(Tetromino::I);
}
