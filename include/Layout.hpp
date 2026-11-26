#pragma once


// Screen layout of the game. Everything is expressed in pixels and is built out
// of the 16x16 tiles found in the assets folder, which reproduces the layout of
// the NES version of Tetris (a 10x20 playfield, a stone frame around it and the
// information panel on the right side).
namespace Layout
{
	inline constexpr int	WindowWidth = 640;
	inline constexpr int	WindowHeight = 480;

	inline constexpr int	TileSize = 16;

	inline constexpr int	BoardWidth = 10;
	inline constexpr int	BoardHeight = 20;

	inline constexpr int	BoardPixelWidth = BoardWidth * TileSize;	// 160
	inline constexpr int	BoardPixelHeight = BoardHeight * TileSize;	// 320

	inline constexpr int	BoardLeft = 144;
	inline constexpr int	BoardTop = 80;

	// One tile of stone frame is drawn around the playfield.
	inline constexpr int	FrameThickness = TileSize;
	inline constexpr int	FrameLeft = BoardLeft - FrameThickness;		// 128
	inline constexpr int	FrameTop = BoardTop - FrameThickness;		// 64
	inline constexpr int	FrameRight = BoardLeft + BoardPixelWidth + FrameThickness;
	inline constexpr int	FrameBottom = BoardTop + BoardPixelHeight + FrameThickness;

	// Information panel on the right side of the playfield.
	inline constexpr int	PanelLeft = FrameRight + TileSize;			// 336
	inline constexpr int	PanelTop = FrameTop;
	inline constexpr int	PanelWidth = 176;
	inline constexpr int	PanelHeight = FrameBottom - FrameTop;		// 352
	inline constexpr int	PanelPadding = 16;

	// Centre of the playfield, used to centre the overlay texts.
	inline constexpr int	BoardCenterX = BoardLeft + BoardPixelWidth / 2;
	inline constexpr int	BoardCenterY = BoardTop + BoardPixelHeight / 2;
}
