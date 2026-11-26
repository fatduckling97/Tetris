#pragma once

#include <SFML/Graphics.hpp>
#include <string>


enum class TextAlign
{
	left,
	center,
	right
};


// Small 5x7 bitmap font that is drawn with plain rectangles. Using a bitmap font
// instead of a ttf file keeps the text pixel perfect, just like the 8x8 tile font
// that the NES uses for its score panel.
class PixelFont
{
public:
	static constexpr int		GlyphWidth = 5;
	static constexpr int		GlyphHeight = 7;
	static constexpr int		GlyphSpacing = 1;

	static void					drawText(sf::RenderWindow& window, const std::string& text, sf::Vector2f position, unsigned int scale, sf::Color color = sf::Color::White, TextAlign alignment = TextAlign::left);
	static int					getTextWidth(const std::string& text, unsigned int scale);
	static int					getTextHeight(unsigned int scale);
};
