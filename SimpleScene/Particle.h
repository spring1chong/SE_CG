#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Particle {
public:
    glm::vec3 position;
    glm::vec3 velocity;
    float life;

    Particle(glm::vec3 startPos, glm::vec3 startVel, float startLife)
        : position(startPos), velocity(startVel), life(startLife) {}

    void update(float deltaTime) {
        position += velocity * deltaTime;
        life -= deltaTime;
    }

    bool isAlive() const {
        return life > 0.0f;
    }
};

