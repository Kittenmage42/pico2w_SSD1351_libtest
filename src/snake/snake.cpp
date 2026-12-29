// snake.cpp
#include "snake.hpp"

Snake::Snake(Point2D start, size_t initialLength) {
    for (size_t i = 0; i < initialLength; ++i) {
        body.push_back({static_cast<uint8_t>(start.x - i), start.y}); 
   }
}

std::vector<Point2D> Snake::getBodyPositions() const {
    return std::vector<Point2D>(body.begin(), body.end());
}

void Snake::move(Point2D direction) {
    Point2D newHead = {
        static_cast<uint8_t>(body.front().x + direction.x),
        static_cast<uint8_t>(body.front().y + direction.y)
    };
    body.push_front(newHead);
    body.pop_back();
}

void Snake::grow(uint8_t amount) {
    for (uint8_t i = 0; i < amount; ++i) {
        body.push_back(body.back());
    }
}
