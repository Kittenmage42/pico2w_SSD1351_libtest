#pragma once
#include <deque>
#include <cstdint>
#include "ssd1351.hpp"  // Passe an deinen tatsächlichen Include-Namen an

enum class Direction { UP, DOWN, LEFT, RIGHT };

struct Point {
    int16_t x;
    int16_t y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Snake {
public:
    Snake(int16_t startX, int16_t startY, int8_t cellSize);

    void setDirection(Direction dir);
    void update();                 // bewegt die Schlange einen Schritt
    void grow();                   // verlängert die Schlange (z.B. nach Futter)
    void draw(SSD1351& display, uint16_t color) const;

    bool checkSelfCollision() const;
    Point getHead() const;
    const std::deque<Point>& getBody() const;

private:
    std::deque<Point> body;        // body.front() = Kopf
    Direction currentDir;
    Direction pendingDir;          // verhindert 180°-Wende im selben Tick
    int8_t cellSize;
    bool growPending;
};