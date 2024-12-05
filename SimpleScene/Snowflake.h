#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Snowflake {
public:
    glm::vec3 position;
    glm::vec3 velocity;

    Snowflake(glm::vec3 startPos) {
        position = startPos;
        velocity = glm::vec3(0.0f, -0.1f, 0.0f); // 雪花下落速度
    }

    void update(float deltaTime) {
        position += velocity * deltaTime;
    }

    bool isOnGround(float groundHeight) {
        return position.y <= groundHeight;
    }
};
