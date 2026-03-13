#include <vector>
#include <cmath>
#include <string>
#include <emscripten.h>
using namespace std;
class Vector2D {
public:
    float x, y;

    Vector2D(float x = 0, float y = 0) : x(x), y(y) {}

    float distance(const Vector2D& other) const {
        return sqrt((x - other.x)*(x - other.x) +
                    (y - other.y)*(y - other.y));
    }
};
class Entity {
protected:
    Vector2D position;
    float speed;

public:
    Entity(float x, float y, float s)
        : position(x,y), speed(s) {}

    virtual void update() = 0;

    Vector2D getPosition() {
        return position;
    }

    void hold() {
        speed = 0;
    }

    void resume(float s) {
        speed = s;
    }
};
class Aircraft : public Entity {
public:
    Aircraft(float x, float y)
        : Entity(x,y,0.2f) {}

    void update() override {
        position.x += speed;
    }
};

Aircraft aircraft(0,0);
extern "C" {

EMSCRIPTEN_KEEPALIVE
void updateSimulation() {
    aircraft.update();
}
EMSCRIPTEN_KEEPALIVE
float getAircraftX() {
    return aircraft.getPosition().x;
}

EMSCRIPTEN_KEEPALIVE
float getAircraftY() {
    return aircraft.getPosition().y;
}

EMSCRIPTEN_KEEPALIVE
void holdAircraft() {
    aircraft.hold();
}

EMSCRIPTEN_KEEPALIVE
void resumeAircraft() {
    aircraft.resume(0.2f);
}

}