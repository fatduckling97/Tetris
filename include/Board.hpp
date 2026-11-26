#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "Piece.hpp"


enum class TileState
{
	empty, 
	filled
};


class Board
{
public:
static constexpr int					TileCount = 200;

										Board();
										~Board();

TileState								getTileState(int x, int y) const;
TileState								setTileState(int x, int y, TileState state);

int										getTileWidth() const;
int										getTileHeight() const;
int 									getTileSize() const;

bool									isInside(int x, int y) const;

Tetromino								getTileType(int x, int y) const;
void									setTileType(int x, int y, Tetromino type);

bool									isRowFull(int y) const;
void									removeRow(int y);

void									clear();


private:
	int										m_boardWidth;
	int										m_boardHeight;
	int										m_tile;

	std::array<TileState, TileCount>		m_tiles;
	std::array<Tetromino, TileCount>		m_tileTypes;

};
