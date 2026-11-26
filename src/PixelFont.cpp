#include <cctype>
#include <cstddef>

#include "../include/PixelFont.hpp"


namespace
{
	struct Glyph
	{
		char		character;
		const char*	rows[PixelFont::GlyphHeight];
	};

	// Every row is a 5 pixel wide bit pattern, '1' means a lit pixel.
	const Glyph Glyphs[] =
	{
		{ ' ', { "00000", "00000", "00000", "00000", "00000", "00000", "00000" } },
		{ '-', { "00000", "00000", "00000", "11111", "00000", "00000", "00000" } },
		{ ':', { "00000", "00100", "00100", "00000", "00100", "00100", "00000" } },
		{ '.', { "00000", "00000", "00000", "00000", "00000", "00100", "00100" } },
		{ '!', { "00100", "00100", "00100", "00100", "00100", "00000", "00100" } },
		{ '?', { "01110", "10001", "00001", "00010", "00100", "00000", "00100" } },
		{ '/', { "00001", "00010", "00010", "00100", "01000", "01000", "10000" } },

		{ '0', { "01110", "10001", "10011", "10101", "11001", "10001", "01110" } },
		{ '1', { "00100", "01100", "00100", "00100", "00100", "00100", "01110" } },
		{ '2', { "01110", "10001", "00001", "00010", "00100", "01000", "11111" } },
		{ '3', { "11111", "00010", "00100", "00010", "00001", "10001", "01110" } },
		{ '4', { "00010", "00110", "01010", "10010", "11111", "00010", "00010" } },
		{ '5', { "11111", "10000", "11110", "00001", "00001", "10001", "01110" } },
		{ '6', { "00110", "01000", "10000", "11110", "10001", "10001", "01110" } },
		{ '7', { "11111", "00001", "00010", "00100", "01000", "01000", "01000" } },
		{ '8', { "01110", "10001", "10001", "01110", "10001", "10001", "01110" } },
		{ '9', { "01110", "10001", "10001", "01111", "00001", "00010", "01100" } },

		{ 'A', { "01110", "10001", "10001", "11111", "10001", "10001", "10001" } },
		{ 'B', { "11110", "10001", "10001", "11110", "10001", "10001", "11110" } },
		{ 'C', { "01110", "10001", "10000", "10000", "10000", "10001", "01110" } },
		{ 'D', { "11110", "10001", "10001", "10001", "10001", "10001", "11110" } },
		{ 'E', { "11111", "10000", "10000", "11110", "10000", "10000", "11111" } },
		{ 'F', { "11111", "10000", "10000", "11110", "10000", "10000", "10000" } },
		{ 'G', { "01110", "10001", "10000", "10111", "10001", "10001", "01110" } },
		{ 'H', { "10001", "10001", "10001", "11111", "10001", "10001", "10001" } },
		{ 'I', { "01110", "00100", "00100", "00100", "00100", "00100", "01110" } },
		{ 'J', { "00111", "00010", "00010", "00010", "00010", "10010", "01100" } },
		{ 'K', { "10001", "10010", "10100", "11000", "10100", "10010", "10001" } },
		{ 'L', { "10000", "10000", "10000", "10000", "10000", "10000", "11111" } },
		{ 'M', { "10001", "11011", "10101", "10101", "10001", "10001", "10001" } },
		{ 'N', { "10001", "11001", "10101", "10011", "10001", "10001", "10001" } },
		{ 'O', { "01110", "10001", "10001", "10001", "10001", "10001", "01110" } },
		{ 'P', { "11110", "10001", "10001", "11110", "10000", "10000", "10000" } },
		{ 'Q', { "01110", "10001", "10001", "10001", "10101", "10010", "01101" } },
		{ 'R', { "11110", "10001", "10001", "11110", "10100", "10010", "10001" } },
		{ 'S', { "01111", "10000", "10000", "01110", "00001", "00001", "11110" } },
		{ 'T', { "11111", "00100", "00100", "00100", "00100", "00100", "00100" } },
		{ 'U', { "10001", "10001", "10001", "10001", "10001", "10001", "01110" } },
		{ 'V', { "10001", "10001", "10001", "10001", "10001", "01010", "00100" } },
		{ 'W', { "10001", "10001", "10001", "10101", "10101", "11011", "10001" } },
		{ 'X', { "10001", "10001", "01010", "00100", "01010", "10001", "10001" } },
		{ 'Y', { "10001", "10001", "01010", "00100", "00100", "00100", "00100" } },
		{ 'Z', { "11111", "00001", "00010", "00100", "01000", "10000", "11111" } },
	};

	const Glyph* findGlyph(char character)
	{
		for (const Glyph& glyph : Glyphs)
		{
			if (glyph.character == character)
				return &glyph;
		}

		return nullptr;
	}

	void appendQuad(sf::VertexArray& vertices, sf::Vector2f topLeft, float size, sf::Color color)
	{
		const sf::Vector2f topRight(topLeft.x + size, topLeft.y);
		const sf::Vector2f bottomLeft(topLeft.x, topLeft.y + size);
		const sf::Vector2f bottomRight(topLeft.x + size, topLeft.y + size);

		vertices.append(sf::Vertex{ topLeft, color });
		vertices.append(sf::Vertex{ topRight, color });
		vertices.append(sf::Vertex{ bottomLeft, color });

		vertices.append(sf::Vertex{ topRight, color });
		vertices.append(sf::Vertex{ bottomRight, color });
		vertices.append(sf::Vertex{ bottomLeft, color });
	}
}


void PixelFont::drawText(sf::RenderWindow& window, const std::string& text, sf::Vector2f position, unsigned int scale, sf::Color color, TextAlign alignment)
{
	if (text.empty() || scale == 0)
		return;

	float x = position.x;

	if (alignment == TextAlign::center)
		x -= static_cast<float>(getTextWidth(text, scale)) / 2.f;
	else if (alignment == TextAlign::right)
		x -= static_cast<float>(getTextWidth(text, scale));

	const float pixelSize = static_cast<float>(scale);
	const float characterWidth = static_cast<float>((GlyphWidth + GlyphSpacing) * scale);

	sf::VertexArray vertices(sf::PrimitiveType::Triangles);

	for (const char rawCharacter : text)
	{
		const auto character = static_cast<char>(std::toupper(static_cast<unsigned char>(rawCharacter)));
		const Glyph* glyph = findGlyph(character);

		if (glyph != nullptr)
		{
			for (int row = 0; row < GlyphHeight; ++row)
			{
				for (int column = 0; column < GlyphWidth; ++column)
				{
					if (glyph->rows[row][column] != '1')
						continue;

					const sf::Vector2f topLeft(
						x + static_cast<float>(column) * pixelSize,
						position.y + static_cast<float>(row) * pixelSize
					);

					appendQuad(vertices, topLeft, pixelSize, color);
				}
			}
		}

		x += characterWidth;
	}

	if (vertices.getVertexCount() > 0)
		window.draw(vertices);
}

int PixelFont::getTextWidth(const std::string& text, unsigned int scale)
{
	if (text.empty())
		return 0;

	const int characterCount = static_cast<int>(text.size());

	return (characterCount * (GlyphWidth + GlyphSpacing) - GlyphSpacing) * static_cast<int>(scale);
}

int PixelFont::getTextHeight(unsigned int scale)
{
	return GlyphHeight * static_cast<int>(scale);
}
