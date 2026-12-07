#include <memory>
#ifndef PLAYGROUND_H
#define PLAYGROUND_H

#include <vector>

#include "Adafruit_GC9A01A.h"

#include "Ball.h"

class Playground {
private:
  const int CENTER_X = 120;
  const int CENTER_Y = 120;

  Adafruit_GC9A01A *_tft;

  std::vector<std::unique_ptr<Ball>> balls;

  GFXcanvas16 canvas;


  bool xyz = false;

public:
  Playground(Adafruit_GC9A01A *tft)
    : canvas(240, 240) {
    this->_tft = tft;

    canvas.fillRect(0, 0, 240, 240, GC9A01A_BLACK);
  }

  void createSomeBalls(int count) {
    for (int i = 0; i < count; i++) {
      int x = random(20, 220);
      int y = random(20, 220);

      std::unique_ptr b = std::make_unique<Ball>(x, y);

      int r = random(1, 3);

      b->colour = random(255, 65535);
      b->radius = 5 * r;

      b->vector = Vector::Random();

      balls.push_back(std::move(b));
    }
  }

  int distance(float x, float y, float x1, float y1) {
    int dx = x - x1;
    int dy = y - y1;

    int distance = sqrt(dx * dx + dy * dy);

    return distance;
  }


  void update(float deltaTime) {
    for (int i = 0; i < balls.size(); i++) {
      std::unique_ptr<Ball> &ball = balls[i];

      ball->move(deltaTime);
      if (ball->reflectOffEdge()) {
        float a = (float)random(-10, 10) / 100.0f;

        std::unique_ptr<Vector> newVector = Vector::Rotate(ball->vector, a);

        ball->vector = std::move(newVector);
      }

      /*if (ball->isMovingOut()) {
        int dist = distance(120, 120, ball->x, ball->y);

        if (dist > 110 && xyz) {
          ball->vector->x = -ball->vector->x;
          ball->vector->y = -ball->vector->y;
        }
        else if (dist > 110) {
          float nx = 120 - ball->x;
          float ny = 120 - ball->y;

          float length = hypot(nx, ny);

          nx /= length;
          ny /= length;

          float dot = ball->vector->x * nx + ball->vector->y * ny;

          ball->vector->x -= 2.0f * dot * nx;
          ball->vector->y -= 2.0f * dot * ny;

        }

      }*/
    }
  }

  int ballCount() {
    return balls.size();
  }

  void draw() {
    canvas.fillRect(0, 0, 240, 240, GC9A01A_BLACK);

    for (int i = 0; i < balls.size(); i++) {
      //std::unique_ptr<Ball> ball = balls[i];

      canvas.fillCircle(balls[i]->x, balls[i]->y, balls[i]->radius, balls[i]->colour);
    }

    _tft->drawRGBBitmap(0, 0, canvas.getBuffer(), canvas.width(), canvas.height());
  }
};


/*
void resolveBallCollision(Ball& a, Ball& b) {
    // 1. Vector from ball A to ball B
    double dx = b.pos.x - a.pos.x;
    double dy = b.pos.y - a.pos.y;
    double distSq = dx * dx + dy * dy;
    double minDist = a.radius + b.radius; // 8.0 for two radius-4 balls

    // 2. Check for overlap (and guard against exact same position)
    if (distSq >= minDist * minDist || distSq == 0.0) {
        return;
    }

    double dist = std::sqrt(distSq);

    // 3. Unit collision normal (pointing from A to B)
    double nx = dx / dist;
    double ny = dy / dist;

    // 4. Separate the balls equally so they no longer overlap
    double overlap = 0.5 * (minDist - dist);
    a.pos.x -= nx * overlap;
    a.pos.y -= ny * overlap;
    b.pos.x += nx * overlap;
    b.pos.y += ny * overlap;

    // 5. Relative velocity of B with respect to A
    double rvx = b.vel.x - a.vel.x;
    double rvy = b.vel.y - a.vel.y;

    // Velocity along the collision normal
    double velAlongNormal = rvx * nx + rvy * ny;

    // 6. Only resolve if the balls are moving toward each other
    if (velAlongNormal > 0.0) {
        return;
    }

    // 7. Equal-mass elastic impulse: swap normal velocity components
    a.vel.x += velAlongNormal * nx;
    a.vel.y += velAlongNormal * ny;
    b.vel.x -= velAlongNormal * nx;
    b.vel.y -= velAlongNormal * ny;
}
*/
#endif