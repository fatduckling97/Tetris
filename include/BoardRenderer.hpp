#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "Board.hpp"
#include "Piece.hpp"
#include "Resource.hpp"


class BoardRenderer {
public:
										BoardRenderer(Resource& resources);

	void								drawBoard(sf::RenderWindow& window, const Board& board);
	void								drawFrame(sf::RenderWindow& window);
	void								drawPiece(sf::RenderWindow& window, const Piece& piece);
	void								drawPiecePreview(sf::RenderWindow& window, Tetromino type, sf::Vector2f center);
	void								drawRowFlash(sf::RenderWindow& window, int row, sf::Color color);

	sf::Vector2f						getBoardPosition() const;
	sf::Vector2f						getTilePosition(int x, int y) const;

private:
	static TextureId					getBlockTexture(Tetromino type);
	void								drawBlock(sf::RenderWindow& window, Tetromino type, sf::Vector2f position);
	void								drawTile(sf::RenderWindow& window, TextureId textureId, sf::Vector2f position);

	Resource&							m_resources;
	sf::RectangleShape					m_tileShape;
	std::optional<sf::Sprite>			m_blockSprite;
	sf::Vector2f						m_boardPosition;
};
