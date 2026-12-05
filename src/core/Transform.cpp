#include "core/Transform.h"

#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Transform::matrix() const
{
    glm::mat4 result(1.0f);
    result = glm::translate(result, position);
    result = glm::rotate(result, glm::radians(rotationDegrees.y), glm::vec3(0, 1, 0));
    result = glm::rotate(result, glm::radians(rotationDegrees.x), glm::vec3(1, 0, 0));
    result = glm::rotate(result, glm::radians(rotationDegrees.z), glm::vec3(0, 0, 1));
    result = glm::scale(result, scale);
    return result;
}
