#include "object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill) 
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateSolidBlock(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color1,
    glm::vec3 color2)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color1),
        VertexFormat(corner + glm::vec3(0,length , 0), color1),
        VertexFormat(corner + glm::vec3(length, length, 0), color1),
        VertexFormat(corner + glm::vec3(length / 2, length / 2, 0), color2),
        VertexFormat(corner + glm::vec3(length, 0, 0), color1)

    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 3, 1,
        3, 2, 1,
        3, 4, 2,
        0, 4, 3,
    };

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        rectangle->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        indices.push_back(0);
        indices.push_back(2);
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}


std::vector<Mesh*> object2D::CreateSquars(
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    std::vector<Mesh*> squars;

    for (int i = 0; i < 10; i++) {
        glm::vec3 startCorner = leftBottomCorner + glm::vec3((length * 1.5f) * i, 0, 0);

        std::string name = "square" + std::to_string(i + 1);

        Mesh* square = object2D::CreateSquare(name, startCorner, length, color, true);

        squars.push_back(square);
    }

    return squars;
}

Mesh* object2D::CreateStartButton(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color)
    };

    Mesh* button = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        3, 2, 0

    };

    button->InitFromData(vertices, indices);
    return button;
}

std::vector<Mesh*> object2D::CreateGrid(
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    int n,
    int m)
{
    std::vector<Mesh*> cells;

    for (int i = 0; i < m; i++) {
        glm::vec3 startCorner = leftBottomCorner + glm::vec3(length * i + (length / 2) * i, 0, 0);

        std::string name = "cell" + std::to_string(i + 1);

        Mesh* cell = object2D::CreateSquare(name, startCorner, length, color, true);
        cells.push_back(cell);

        for (int j = 1; j < n; j++) {
            glm::vec3 newCorner = startCorner + glm::vec3(0, length * j + (length / 2) * j, 0);

            std::string name = "cell" + std::to_string(17 * (i + 1) + (j + 1));

            Mesh* cell = object2D::CreateSquare(name, newCorner, length, color, true);

            cells.push_back(cell);
        }
    }

    return cells;
}

Mesh* object2D::CreateCircle(
    const std::string& name,
    float radius,
    glm::vec3 center,
    glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int nrSegm = 60;

    vertices.push_back(VertexFormat(center, color));

    for (int i = 0; i < nrSegm; i++) {
        float angle = (float)i / nrSegm * 2.0f * M_PI;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
    }

    for (int i = 1; i < nrSegm; i++)
    {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    indices.push_back(0);
    indices.push_back(nrSegm);
    indices.push_back(1);

    Mesh* circle = new Mesh(name);
    circle->InitFromData(vertices, indices);
    return circle;
}

std::vector<Mesh*> object2D::CreateHeart(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color)
{
    std::vector<Mesh*> heartParts;

    glm::vec3 leftCenter = center + glm::vec3(-radius, radius, 0);

    Mesh* circle1 = object2D::CreateCircle("left", radius, leftCenter, color);

    heartParts.push_back(circle1);

    glm::vec3 rightCenter = center + glm::vec3(radius, radius, 0);

    Mesh* circle2 = object2D::CreateCircle("right", radius, rightCenter, color);

    heartParts.push_back(circle2);

    std::vector<VertexFormat> vertices;

    glm::vec3 p1 = center + glm::vec3(-2.07f * radius, radius, 0);
    glm::vec3 p2 = center + glm::vec3(2.07f * radius, radius, 0);
    glm::vec3 p3 = center + glm::vec3(0, -2.1f * radius, 0);

    vertices.push_back(VertexFormat(p1, color));
    vertices.push_back(VertexFormat(p2, color));
    vertices.push_back(VertexFormat(p3, color));

    std::vector<unsigned int> indices = { 0, 1, 2 };

    Mesh* triangle = new Mesh("triangle");
    triangle->InitFromData(vertices, indices);
    heartParts.push_back(triangle);

    return heartParts;
}
