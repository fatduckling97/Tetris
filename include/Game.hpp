#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <optional>
#include <random>
#include <string>
#include <vector>
#include "Resource.hpp"
#include "Board.hpp"
#include "BoardRenderer.hpp"
#include "Piece.hpp"


class Game
{
public:
									Game();
	void							run();

									~Game();

private:
	enum class GameState
	{
		title,
		playing,
		paused,
		lineClear,
		gameOver
	};

	void							processEvents();
	void							update(float deltaTime);
	void							render();

	void							handleKeyPressed(sf::Keyboard::Key key);
	void							handleKeyReleased(sf::Keyboard::Key key);

	void							startNewGame();
	void							spawnPiece();
	void							stepDown();
	void							hardDrop();
	bool							tryMove(int dx, int dy);
	bool							tryRotate(bool clockwise);
	bool							canPlace(const Piece& piece) const;
	void							lockPiece();
	void							beginLineClear(const std::vector<int>& rows);
	void							finishLineClear();
	void							updateHorizontalMovement(float deltaTime);

	void							addScoreForLines(int lineCount);
	void							updateLevel();
	Tetromino						takeNextPiece();
	float							getGravityInterval() const;

	void							drawPanel();
	void							drawNextPreview();
	void							drawPieceStats();
	void							drawPlayfieldShade();
	void							drawTitleOverlay();
	void							drawPauseOverlay();
	void							drawGameOverOverlay();

	bool							isLineClearFlashVisible() const;
	bool							isTextBlinkVisible() const;

	static std::string				formatNumber(long long value, int digitCount);

	sf::RenderWindow				m_window;

	Resource						m_resources;

	Board							m_board;
	BoardRenderer					m_boardRenderer;

	std::optional<sf::Sprite>		m_basedBackground;

	Piece							m_piece;
	Tetromino						m_nextPiece;
	std::array<Tetromino, 7>		m_bag;
	std::size_t						m_bagIndex;
	std::mt19937					m_random;

	GameState						m_state;

	long long						m_score;
	int								m_lines;
	int								m_level;
	std::array<int, 7>				m_pieceStats;

	float							m_gravityTimer;
	float							m_moveTimer;
	int								m_moveDirection;
	bool							m_moveCharged;
	bool							m_softDropping;

	std::vector<int>				m_lineClearRows;
	float							m_lineClearTimer;

	float							m_blinkTimer;
};
