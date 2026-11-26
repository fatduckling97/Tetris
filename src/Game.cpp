#include <algorithm>
#include <cstddef>
#include <string>

#include "../include/Game.hpp"
#include "../include/Layout.hpp"
#include "../include/PixelFont.hpp"


namespace
{
	// Timing values expressed in seconds. The NES runs at 60 frames per second, so
	// the gravity table below is given in frames and converted to seconds.
	constexpr float					DasDelay = 0.20f;			// delay before the piece starts sliding
	constexpr float					ArrInterval = 0.05f;		// repeat rate while a direction is held
	constexpr float					SoftDropInterval = 0.05f;	// one row per interval while down is held
	constexpr float					LineClearDuration = 0.36f;
	constexpr float					LineClearFlashInterval = 0.06f;
	constexpr float					TextBlinkInterval = 0.50f;

	constexpr int					PanelTextX = Layout::PanelLeft + Layout::PanelPadding;
	constexpr int					PanelValueRight = Layout::PanelLeft + Layout::PanelWidth - Layout::PanelPadding;
	constexpr int					PanelCenterX = Layout::PanelLeft + Layout::PanelWidth / 2;

	// Frames a piece needs to fall one row, for every level of the NES version.
	constexpr std::array<int, 20>	GravityFrames =
	{
		48, 43, 38, 33, 28, 23, 18, 13, 8, 6,
		5, 5, 5, 4, 4, 4, 3, 3, 3, 2
	};

	const sf::Color					PanelTextColor = sf::Color::Black;
	const sf::Color					HintTextColor = sf::Color(130, 130, 130);
	const sf::Color					ShadeColor = sf::Color(0, 0, 0, 190);
}


Game::Game()
	: m_window(sf::VideoMode({ Layout::WindowWidth, Layout::WindowHeight }), "Tetris")
	, m_resources()
	, m_board()
	, m_boardRenderer(m_resources)
	, m_basedBackground()
	, m_piece()
	, m_nextPiece(Tetromino::I)
	, m_bag()
	, m_bagIndex(m_bag.size())
	, m_random(std::random_device{}())
	, m_state(GameState::title)
	, m_score(0)
	, m_lines(0)
	, m_level(0)
	, m_pieceStats()
	, m_gravityTimer(0.f)
	, m_moveTimer(0.f)
	, m_moveDirection(0)
	, m_moveCharged(false)
	, m_softDropping(false)
	, m_lineClearRows()
	, m_lineClearTimer(0.f)
	, m_blinkTimer(0.f)
{
	m_resources.loadTexture(TextureId::background, "assets/bg.png");

	m_resources.loadTexture(TextureId::frameTop, "assets/bg-top.png");
	m_resources.loadTexture(TextureId::frameBottom, "assets/bg-bottom.png");
	m_resources.loadTexture(TextureId::frameLeft, "assets/bg-left.png");
	m_resources.loadTexture(TextureId::frameRight, "assets/bg-right.png");
	m_resources.loadTexture(TextureId::frameTopLeft, "assets/bg-top-left.png");
	m_resources.loadTexture(TextureId::frameTopRight, "assets/bg-top-right.png");
	m_resources.loadTexture(TextureId::frameBottomLeft, "assets/bg-bottom-left.png");
	m_resources.loadTexture(TextureId::frameBottomRight, "assets/bg-bottom-right.png");

	m_resources.loadTexture(TextureId::blockI, "assets/cyan-block.png");
	m_resources.loadTexture(TextureId::blockJ, "assets/blue-block.png");
	m_resources.loadTexture(TextureId::blockL, "assets/orange-block.png");
	m_resources.loadTexture(TextureId::blockO, "assets/yellow-block.png");
	m_resources.loadTexture(TextureId::blockS, "assets/green-block.png");
	m_resources.loadTexture(TextureId::blockT, "assets/purple-block.png");
	m_resources.loadTexture(TextureId::blockZ, "assets/red-block.png");

	// The light gray texture is used as the background of the score panel.
	m_resources.getTexture(TextureId::background).setRepeated(true);
	m_basedBackground.emplace(m_resources.getTexture(TextureId::background));
	m_basedBackground->setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Layout::PanelWidth, Layout::PanelHeight }
		)
	);
	m_basedBackground->setPosition(sf::Vector2f(static_cast<float>(Layout::PanelLeft), static_cast<float>(Layout::PanelTop)));

	// Show a piece in the "next" box of the title screen.
	m_nextPiece = takeNextPiece();
}

Game::~Game() {

}

void Game::run() 
{
	sf::Clock clock;

	m_window.setFramerateLimit(60);

	while (m_window.isOpen()) 
	{
		// Clamp the frame time so a stall never skips a large part of the game.
		const float deltaTime = std::min(clock.restart().asSeconds(), 0.05f);

		processEvents();
		update(deltaTime);

		m_window.clear(sf::Color::Black);

		render();

		m_window.display();
	}
}

void Game::processEvents()
{
	while (const std::optional event = m_window.pollEvent()) 
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
		}
		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			handleKeyPressed(keyPressed->code);
		}
		else if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
		{
			handleKeyReleased(keyReleased->code);
		}
		else if (event->is<sf::Event::FocusLost>())
		{
			// Pause the game when the window loses the focus, like a console would.
			if (m_state == GameState::playing)
			{
				m_state = GameState::paused;
				m_moveDirection = 0;
				m_softDropping = false;
			}
		}
	}
}

void Game::handleKeyPressed(sf::Keyboard::Key key)
{
	if (key == sf::Keyboard::Key::Escape)
	{
		m_window.close();
		return;
	}

	if (key == sf::Keyboard::Key::R && m_state != GameState::title)
	{
		startNewGame();
		return;
	}

	if (m_state == GameState::title)
	{
		if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Space)
			startNewGame();

		return;
	}

	if (m_state == GameState::gameOver)
	{
		if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Space)
			startNewGame();

		return;
	}

	if (key == sf::Keyboard::Key::P)
	{
		if (m_state == GameState::playing)
		{
			m_state = GameState::paused;
			m_moveDirection = 0;
			m_softDropping = false;
		}
		else if (m_state == GameState::paused)
		{
			m_state = GameState::playing;
		}

		return;
	}

	if (m_state != GameState::playing)
		return;

	switch (key)
	{
	case sf::Keyboard::Key::Left:
		m_moveDirection = -1;
		m_moveTimer = 0.f;
		m_moveCharged = false;
		tryMove(-1, 0);
		break;

	case sf::Keyboard::Key::Right:
		m_moveDirection = 1;
		m_moveTimer = 0.f;
		m_moveCharged = false;
		tryMove(1, 0);
		break;

	case sf::Keyboard::Key::Down:
		m_softDropping = true;

		if (tryMove(0, 1))
			m_gravityTimer = 0.f;
		break;

	case sf::Keyboard::Key::Up:
	case sf::Keyboard::Key::X:
		tryRotate(true);
		break;

	case sf::Keyboard::Key::Z:
	case sf::Keyboard::Key::LControl:
		tryRotate(false);
		break;

	case sf::Keyboard::Key::Space:
		hardDrop();
		break;

	default:
		break;
	}
}

void Game::handleKeyReleased(sf::Keyboard::Key key)
{
	if (key == sf::Keyboard::Key::Down)
	{
		m_softDropping = false;
		return;
	}

	const bool isLeft = key == sf::Keyboard::Key::Left;
	const bool isRight = key == sf::Keyboard::Key::Right;

	if (!isLeft && !isRight)
		return;

	if (m_moveDirection != (isLeft ? -1 : 1))
		return;

	// Keep sliding when the opposite direction is still being held.
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
	{
		m_moveDirection = -1;
		m_moveTimer = 0.f;
		m_moveCharged = false;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
	{
		m_moveDirection = 1;
		m_moveTimer = 0.f;
		m_moveCharged = false;
	}
	else
	{
		m_moveDirection = 0;
		m_moveCharged = false;
	}
}

void Game::update(float deltaTime)
{
	m_blinkTimer += deltaTime;

	switch (m_state)
	{
	case GameState::playing:
	{
		updateHorizontalMovement(deltaTime);

		const float gravityInterval = getGravityInterval();
		const float interval = m_softDropping ? std::min(gravityInterval, SoftDropInterval) : gravityInterval;

		m_gravityTimer += deltaTime;

		while (m_gravityTimer >= interval && m_state == GameState::playing)
		{
			m_gravityTimer -= interval;
			stepDown();
		}

		break;
	}

	case GameState::lineClear:
		m_lineClearTimer += deltaTime;

		if (m_lineClearTimer >= LineClearDuration)
			finishLineClear();

		break;

	default:
		break;
	}
}

void Game::updateHorizontalMovement(float deltaTime)
{
	if (m_moveDirection == 0)
		return;

	m_moveTimer += deltaTime;

	const float interval = m_moveCharged ? ArrInterval : DasDelay;

	while (m_moveTimer >= interval)
	{
		m_moveTimer -= interval;
		m_moveCharged = true;

		if (!tryMove(m_moveDirection, 0))
			break;
	}
}

void Game::startNewGame()
{
	m_board.clear();

	m_bagIndex = m_bag.size();
	m_nextPiece = takeNextPiece();

	m_score = 0;
	m_lines = 0;
	m_level = 0;
	m_pieceStats.fill(0);

	m_gravityTimer = 0.f;
	m_moveTimer = 0.f;
	m_moveDirection = 0;
	m_moveCharged = false;
	m_softDropping = false;

	m_lineClearRows.clear();
	m_lineClearTimer = 0.f;
	m_blinkTimer = 0.f;

	m_state = GameState::playing;

	spawnPiece();
}

void Game::spawnPiece()
{
	const Tetromino type = m_nextPiece;

	m_nextPiece = takeNextPiece();

	m_piece.setType(type);
	m_piece.setPosition(sf::Vector2i(3, 0));

	m_gravityTimer = 0.f;

	// The new piece is not able to enter the playfield, the stack reached the top.
	if (!canPlace(m_piece))
	{
		m_state = GameState::gameOver;
		m_moveDirection = 0;
		m_softDropping = false;
	}
}

void Game::stepDown()
{
	if (!tryMove(0, 1))
		lockPiece();
}

void Game::hardDrop()
{
	while (tryMove(0, 1))
	{
	}

	lockPiece();
}

bool Game::tryMove(int dx, int dy)
{
	Piece movedPiece = m_piece;

	movedPiece.move(dx, dy);

	if (!canPlace(movedPiece))
		return false;

	m_piece = movedPiece;

	return true;
}

bool Game::tryRotate(bool clockwise)
{
	Piece rotatedPiece = m_piece;

	if (clockwise)
		rotatedPiece.rotateClockwise();
	else
		rotatedPiece.rotateCounterClockwise();

	// Simple wall kicks, like the NES version pushes a piece away from the wall.
	const int kicks[] = { 0, -1, 1, -2, 2 };

	for (const int kick : kicks)
	{
		rotatedPiece.setPosition(m_piece.getPosition() + sf::Vector2i(kick, 0));

		if (canPlace(rotatedPiece))
		{
			m_piece = rotatedPiece;
			return true;
		}
	}

	return false;
}

bool Game::canPlace(const Piece& piece) const
{
	for (const sf::Vector2i& cell : piece.getCells())
	{
		if (cell.x < 0 || cell.x >= m_board.getTileWidth())
			return false;

		if (cell.y >= m_board.getTileHeight())
			return false;

		// The blocks above the top of the playfield are allowed, they are hidden.
		if (cell.y >= 0 && m_board.getTileState(cell.x, cell.y) != TileState::empty)
			return false;
	}

	return true;
}

void Game::lockPiece()
{
	for (const sf::Vector2i& cell : m_piece.getCells())
		m_board.setTileType(cell.x, cell.y, m_piece.getType());

	m_pieceStats[static_cast<std::size_t>(Piece::toIndex(m_piece.getType()))] += 1;

	std::vector<int> fullRows;

	for (int y = 0; y < m_board.getTileHeight(); ++y)
	{
		if (m_board.isRowFull(y))
			fullRows.push_back(y);
	}

	if (fullRows.empty())
	{
		spawnPiece();
		return;
	}

	beginLineClear(fullRows);
}

void Game::beginLineClear(const std::vector<int>& rows)
{
	m_lineClearRows = rows;
	m_lineClearTimer = 0.f;
	m_state = GameState::lineClear;

	m_moveDirection = 0;
	m_softDropping = false;

	addScoreForLines(static_cast<int>(m_lineClearRows.size()));

	m_lines += static_cast<int>(m_lineClearRows.size());
	updateLevel();
}

void Game::finishLineClear()
{
	// Rows are removed from the top to the bottom so the indices stay valid.
	for (const int row : m_lineClearRows)
		m_board.removeRow(row);

	m_lineClearRows.clear();
	m_lineClearTimer = 0.f;
	m_state = GameState::playing;

	spawnPiece();
}

void Game::addScoreForLines(int lineCount)
{
	static constexpr std::array<int, 5> LineScores = { 0, 40, 100, 300, 1200 };

	const int index = std::clamp(lineCount, 0, static_cast<int>(LineScores.size()) - 1);

	m_score += static_cast<long long>(LineScores[static_cast<std::size_t>(index)]) * (m_level + 1);
	m_score = std::min<long long>(m_score, 999999);
}

void Game::updateLevel()
{
	// The NES version raises the level every ten cleared lines, up to level 19.
	m_level = std::min(m_lines / 10, static_cast<int>(GravityFrames.size()) - 1);
}

Tetromino Game::takeNextPiece()
{
	if (m_bagIndex >= m_bag.size())
	{
		for (std::size_t i = 0; i < m_bag.size(); ++i)
			m_bag[i] = static_cast<Tetromino>(i);

		std::shuffle(m_bag.begin(), m_bag.end(), m_random);

		m_bagIndex = 0;
	}

	const Tetromino piece = m_bag[m_bagIndex];

	++m_bagIndex;

	return piece;
}

float Game::getGravityInterval() const
{
	const int level = std::clamp(m_level, 0, static_cast<int>(GravityFrames.size()) - 1);
	const int frames = GravityFrames[static_cast<std::size_t>(level)];

	return static_cast<float>(frames) / 60.f;
}

std::string Game::formatNumber(long long value, int digitCount)
{
	std::string text = std::to_string(std::max<long long>(value, 0));

	if (static_cast<int>(text.size()) < digitCount)
	{
		text.insert(text.begin(), static_cast<std::size_t>(digitCount) - text.size(), '0');
	}
	else if (static_cast<int>(text.size()) > digitCount)
	{
		text = text.substr(text.size() - static_cast<std::size_t>(digitCount));
	}

	return text;
}

bool Game::isLineClearFlashVisible() const
{
	const int phase = static_cast<int>(m_lineClearTimer / LineClearFlashInterval);

	return phase % 2 == 0;
}

bool Game::isTextBlinkVisible() const
{
	const int phase = static_cast<int>(m_blinkTimer / TextBlinkInterval);

	return phase % 2 == 0;
}

void Game::render()
{
	// Background of the information panel.
	m_window.draw(*m_basedBackground);

	m_boardRenderer.drawFrame(m_window);
	m_boardRenderer.drawBoard(m_window, m_board);

	if (m_state == GameState::playing || m_state == GameState::paused)
		m_boardRenderer.drawPiece(m_window, m_piece);

	if (m_state == GameState::lineClear && isLineClearFlashVisible())
	{
		for (const int row : m_lineClearRows)
			m_boardRenderer.drawRowFlash(m_window, row, sf::Color::White);
	}

	drawPanel();

	switch (m_state)
	{
	case GameState::title:
		drawTitleOverlay();
		break;

	case GameState::paused:
		drawPauseOverlay();
		break;

	case GameState::gameOver:
		drawGameOverOverlay();
		break;

	default:
		break;
	}
}

void Game::drawPanel()
{
	const auto left = static_cast<float>(PanelTextX);
	const auto right = static_cast<float>(PanelValueRight);
	const auto levelLabelY = static_cast<float>(Layout::PanelTop + 32);
	const auto scoreLabelY = static_cast<float>(Layout::PanelTop + 92);
	const auto nextLabelY = static_cast<float>(Layout::PanelTop + 152);
	const auto linesLabelY = static_cast<float>(Layout::PanelTop + 260);
	const auto statsLabelY = static_cast<float>(Layout::PanelTop + 300);

	PixelFont::drawText(m_window, "LEVEL", sf::Vector2f(left, levelLabelY), 2, PanelTextColor);
	PixelFont::drawText(m_window, formatNumber(m_level, 2), sf::Vector2f(right, levelLabelY + 20.f), 2, PanelTextColor, TextAlign::right);

	PixelFont::drawText(m_window, "SCORE", sf::Vector2f(left, scoreLabelY), 2, PanelTextColor);
	PixelFont::drawText(m_window, formatNumber(m_score, 6), sf::Vector2f(right, scoreLabelY + 20.f), 2, PanelTextColor, TextAlign::right);

	PixelFont::drawText(m_window, "NEXT", sf::Vector2f(left, nextLabelY), 2, PanelTextColor);
	drawNextPreview();

	PixelFont::drawText(m_window, "LINES", sf::Vector2f(left, linesLabelY), 2, PanelTextColor);
	PixelFont::drawText(m_window, formatNumber(m_lines, 3), sf::Vector2f(right, linesLabelY + 20.f), 2, PanelTextColor, TextAlign::right);

	PixelFont::drawText(m_window, "STATS", sf::Vector2f(left, statsLabelY), 2, PanelTextColor);
	drawPieceStats();
}

void Game::drawNextPreview()
{
	const sf::Vector2f center(static_cast<float>(PanelCenterX), static_cast<float>(Layout::PanelTop + 208));

	m_boardRenderer.drawPiecePreview(m_window, m_nextPiece, center);
}

void Game::drawPieceStats()
{
	static constexpr std::array<char, 7> Labels = { 'I', 'J', 'L', 'O', 'S', 'T', 'Z' };
	static constexpr int CellWidth = 30;
	static constexpr int CellsPerRow = 4;
	static constexpr int RowHeight = 12;

	const int firstRowY = Layout::PanelTop + 324;
	const int innerWidth = Layout::PanelWidth - 2 * Layout::PanelPadding;

	for (std::size_t i = 0; i < Labels.size(); ++i)
	{
		const int row = static_cast<int>(i) / CellsPerRow;
		const int column = static_cast<int>(i) % CellsPerRow;
		const int cellsInRow = std::min(CellsPerRow, static_cast<int>(Labels.size()) - row * CellsPerRow);
		const int startX = PanelTextX + (innerWidth - cellsInRow * CellWidth) / 2;

		const auto x = static_cast<float>(startX + column * CellWidth);
		const auto y = static_cast<float>(firstRowY + row * RowHeight);

		PixelFont::drawText(m_window, std::string(1, Labels[i]), sf::Vector2f(x, y), 1, PanelTextColor);
		PixelFont::drawText(m_window, formatNumber(std::min(m_pieceStats[i], 99), 2), sf::Vector2f(x + 13.f, y), 1, PanelTextColor);
	}
}

void Game::drawPlayfieldShade()
{
	sf::RectangleShape shade(sf::Vector2f(
		static_cast<float>(Layout::BoardPixelWidth),
		static_cast<float>(Layout::BoardPixelHeight)
	));

	shade.setPosition(sf::Vector2f(
		static_cast<float>(Layout::BoardLeft),
		static_cast<float>(Layout::BoardTop)
	));

	shade.setFillColor(ShadeColor);

	m_window.draw(shade);
}

void Game::drawTitleOverlay()
{
	const auto centerX = static_cast<float>(Layout::BoardCenterX);

	// "TETRIS" logo in the playfield, four pixels per font pixel.
	PixelFont::drawText(m_window, "TETRIS", sf::Vector2f(centerX, static_cast<float>(Layout::BoardTop + 40)), 4, sf::Color::White, TextAlign::center);

	if (isTextBlinkVisible())
		PixelFont::drawText(m_window, "PRESS ENTER", sf::Vector2f(centerX, static_cast<float>(Layout::BoardTop + 140)), 2, sf::Color::White, TextAlign::center);

	// Controls are shown under the playfield, outside of the stone frame.
	const auto hintX = static_cast<float>(Layout::WindowWidth) / 2.f;
	const auto hintY = static_cast<float>(Layout::FrameBottom + 12);

	PixelFont::drawText(m_window, "LEFT/RIGHT MOVE  DOWN SOFT DROP", sf::Vector2f(hintX, hintY), 1, HintTextColor, TextAlign::center);
	PixelFont::drawText(m_window, "X/UP ROTATE  Z ROTATE CCW", sf::Vector2f(hintX, hintY + 10.f), 1, HintTextColor, TextAlign::center);
	PixelFont::drawText(m_window, "SPACE HARD DROP  P PAUSE  R RESTART", sf::Vector2f(hintX, hintY + 20.f), 1, HintTextColor, TextAlign::center);
}

void Game::drawPauseOverlay()
{
	drawPlayfieldShade();

	PixelFont::drawText(m_window, "PAUSE", sf::Vector2f(static_cast<float>(Layout::BoardCenterX), static_cast<float>(Layout::BoardCenterY - 10)), 3, sf::Color::White, TextAlign::center);
}

void Game::drawGameOverOverlay()
{
	drawPlayfieldShade();

	const auto centerX = static_cast<float>(Layout::BoardCenterX);
	const auto centerY = static_cast<float>(Layout::BoardCenterY);

	PixelFont::drawText(m_window, "GAME OVER", sf::Vector2f(centerX, centerY - 60.f), 2, sf::Color::White, TextAlign::center);
	PixelFont::drawText(m_window, "SCORE", sf::Vector2f(centerX, centerY - 20.f), 1, HintTextColor, TextAlign::center);
	PixelFont::drawText(m_window, formatNumber(m_score, 6), sf::Vector2f(centerX, centerY - 6.f), 2, sf::Color::White, TextAlign::center);

	if (isTextBlinkVisible())
		PixelFont::drawText(m_window, "PRESS ENTER", sf::Vector2f(centerX, centerY + 48.f), 2, sf::Color::White, TextAlign::center);
}



