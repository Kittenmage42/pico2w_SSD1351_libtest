#include "snake.hpp"

Snake::Snake(int16_t startX, int16_t startY, int8_t cellSize)
    : currentDir(Direction::RIGHT), pendingDir(Direction::RIGHT),
      cellSize(cellSize), growPending(false)
{
    // Schlange startet mit 3 Segmenten
    body.push_back({startX, startY});
    body.push_back({static_cast<int16_t>(startX - cellSize), startY});
    body.push_back({static_cast<int16_t>(startX - 2 * cellSize), startY});
}

void Snake::setDirection(Direction dir) {
    // 180°-Wende blockieren
    if ((currentDir == Direction::UP && dir == Direction::DOWN) ||
        (currentDir == Direction::DOWN && dir == Direction::UP) ||
        (currentDir == Direction::LEFT && dir == Direction::RIGHT) ||
        (currentDir == Direction::RIGHT && dir == Direction::LEFT)) {
        return;
    }
    pendingDir = dir;
}

void Snake::update() {
    currentDir = pendingDir;
    Point head = body.front();

    switch (currentDir) {
        case Direction::UP:    head.y -= cellSize; break;
        case Direction::DOWN:  head.y += cellSize; break;
        case Direction::LEFT:  head.x -= cellSize; break;
        case Direction::RIGHT: head.x += cellSize; break;
    }

    body.push_front(head);

    if (!growPending) {
        body.pop_back();
    } else {
        growPending = false;
    }
}

void Snake::grow() {
    growPending = true;
}

bool Snake::checkSelfCollision() const {
    const Point& head = body.front();
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == head) return true;
    }
    return false;
}

Point Snake::getHead() const {
    return body.front();
}

const std::deque<Point>& Snake::getBody() const {
    return body;
}

void Snake::draw(SSD1351& display, uint16_t color) const {
    for (const auto& segment : body) {
        display.fillRect(segment.x, segment.y, cellSize, cellSize, color);
    }
}