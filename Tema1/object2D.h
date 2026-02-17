#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{
    Mesh* CreateSquare(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateSolidBlock(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color1, glm::vec3 color2);
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color, bool fill = false);
    std::vector<Mesh*> CreateSquars(glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill);
    Mesh* CreateStartButton(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color);
    std::vector<Mesh*> CreateGrid(glm::vec3 leftBottomCorner, float length, glm::vec3 color, int n, int m);
    Mesh* CreateCircle(const std::string& name, float radius, glm::vec3 center, glm::vec3 color);
    std::vector<Mesh*> CreateHeart(const std::string& name, glm::vec3 center, float radius, glm::vec3 color);
}
