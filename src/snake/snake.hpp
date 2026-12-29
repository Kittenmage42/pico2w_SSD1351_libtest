// snake.hpp
#pragma once
#include <cstdint>
#include <vector>
#include <deque>

struct Point2D {
    uint8_t x;
    uint8_t y;

    bool operator==(const Point2D& other) const {
        return x == other.x && y == other.y;
    }
};

class Snake {
public:
    // Snake constructor
    Snake(Point2D startPos, uint8_t startLength);

    std::vector<Point2D> getSegmentPositions() const;

    void setDirection(int8_t dir); // Hier weiterarbeiten, 8 Richtungen. Soll bei bewegung dann checken ob es sich diagonal durch zwei segmente bewegt. 
    void move(Point2D dir);
    void grow(uint8_t amount = 1);
    

private:
    uint8_t direction;
    std::deque<Point2D> body;

};
