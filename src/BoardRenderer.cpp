#include <algorithm>

#include "../include/BoardRenderer.hpp"
#include "../include/Layout.hpp"


BoardRenderer::BoardRenderer(Resource& resources)
	: m_resources(resources)
	, m_tileShape(sf::Vector2f(static_cast<float>(Layout::TileSize), static_cast<float>(Layout::TileSize)))
	, m_blockSprite()
	, m_boardPosition(sf::Vector2f(static_cast<float>(Layout::BoardLeft), static_cast<float>(Layout::BoardTop)))
{
	m_blockSprite.emplace(m_resources.getTexture(TextureId::blockI));
	m_blockSprite->setTextureRect(sf::IntRect({ 0, 0 }, { Layout::TileSize, Layout::TileSize }));
}

void BoardRenderer::drawBoard(sf::RenderWindow& window, const Board& board)
{
	for (int y = 0; y < board.getTileHeight(); ++y)
	{
		for (int x = 0; x < board.getTileWidth(); ++x)
		{
			if (board.getTileState(x, y) == TileState::empty)
				continue;

			drawBlock(window, board.getTileType(x, y), getTilePosition(x, y));
		}
	}
}

void BoardRenderer::drawFrame(sf::RenderWindow& window)
{
	// One ring of stone tiles around the playfield, exactly like the frame of the
	// NES playfield. The inner side of the ring holds the black border.
	const int columns = Layout::BoardWidth + 2;
	const int rows = Layout::BoardHeight + 2;

	for (int row = 0; row < rows; ++row)
	{
		for (int column = 0; column < columns; ++column)
		{
			const bool isFirstColumn = column == 0;
			const bool isLastColumn = column == columns - 1;
			const bool isFirstRow = row == 0;
			const bool isLastRow = row == rows - 1;

			if (!isFirstColumn && !isLastColumn && !isFirstRow && !isLastRow)
				continue;

			TextureId textureId = TextureId::frameTop;

			if (isFirstRow)
			{
				textureId = isFirstColumn ? TextureId::frameTopLeft : (isLastColumn ? TextureId::frameTopRight : TextureId::frameTop);
			}
			else if (isLastRow)
			{
				textureId = isFirstColumn ? TextureId::frameBottomLeft : (isLastColumn ? TextureId::frameBottomRight : TextureId::frameBottom);
			}
			else
			{
				textureId = isFirstColumn ? TextureId::frameLeft : TextureId::frameRight;
			}

			drawTile(window, textureId, sf::Vector2f(
				static_cast<float>(Layout::FrameLeft + column * Layout::TileSize),
				static_cast<float>(Layout::FrameTop + row * Layout::TileSize)
			));
		}
	}
}

void BoardRenderer::drawPiece(sf::RenderWindow& window, const Piece& piece)
{
	for (const sf::Vector2i& cell : piece.getCells())
	{
		if (cell.y < 0)
			continue;

		drawBlock(window, piece.getType(), getTilePosition(cell.x, cell.y));
	}
}

void BoardRenderer::drawPiecePreview(sf::RenderWindow& window, Tetromino type, sf::Vector2f center)
{
	const std::array<sf::Vector2i, Piece::CellCount>& cells = Piece::getBaseCells(type);

	int minX = cells[0].x;
	int maxX = cells[0].x;
	int minY = cells[0].y;
	int maxY = cells[0].y;

	for (const sf::Vector2i& cell : cells)
	{
		minX = std::min(minX, cell.x);
		maxX = std::max(maxX, cell.x);
		minY = std::min(minY, cell.y);
		maxY = std::max(maxY, cell.y);
	}

	const float width = static_cast<float>((maxX - minX + 1) * Layout::TileSize);
	const float height = static_cast<float>((maxY - minY + 1) * Layout::TileSize);

	const sf::Vector2f origin(center.x - width / 2.f, center.y - height / 2.f);

	for (const sf::Vector2i& cell : cells)
	{
		drawBlock(window, type, sf::Vector2f(
			origin.x + static_cast<float>((cell.x - minX) * Layout::TileSize),
			origin.y + static_cast<float>((cell.y - minY) * Layout::TileSize)
		));
	}
}

void BoardRenderer::drawRowFlash(sf::RenderWindow& window, int row, sf::Color color)
{
	m_tileShape.setSize(sf::Vector2f(static_cast<float>(Layout::BoardPixelWidth), static_cast<float>(Layout::TileSize)));
	m_tileShape.setFillColor(color);
	m_tileShape.setPosition(sf::Vector2f(
		m_boardPosition.x,
		m_boardPosition.y + static_cast<float>(row * Layout::TileSize)
	));

	window.draw(m_tileShape);
}

sf::Vector2f BoardRenderer::getBoardPosition() const
{
	return m_boardPosition;
}

sf::Vector2f BoardRenderer::getTilePosition(int x, int y) const
{
	return sf::Vector2f(
		m_boardPosition.x + static_cast<float>(x * Layout::TileSize),
		m_boardPosition.y + static_cast<float>(y * Layout::TileSize)
	);
}

TextureId BoardRenderer::getBlockTexture(Tetromino type)
{
	switch (type)
	{
	case Tetromino::I:	return TextureId::blockI;
	case Tetromino::J:	return TextureId::blockJ;
	case Tetromino::L:	return TextureId::blockL;
	case Tetromino::O:	return TextureId::blockO;
	case Tetromino::S:	return TextureId::blockS;
	case Tetromino::T:	return TextureId::blockT;
	case Tetromino::Z:	return TextureId::blockZ;
	default:			return TextureId::blockI;
	}
}

void BoardRenderer::drawBlock(sf::RenderWindow& window, Tetromino type, sf::Vector2f position)
{
	m_blockSprite->setTexture(m_resources.getTexture(getBlockTexture(type)));
	m_blockSprite->setPosition(position);
	window.draw(*m_blockSprite);
}

void BoardRenderer::drawTile(sf::RenderWindow& window, TextureId textureId, sf::Vector2f position)
{
	m_blockSprite->setTexture(m_resources.getTexture(textureId));
	m_blockSprite->setPosition(position);
	window.draw(*m_blockSprite);
}
