#include "cube.hpp"
#include <glad/glad.h>
#include <glm/geometric.hpp>

Cube::Cube(){
  buildMesh();
}

Cube::~Cube(){
  if(vao){
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }

  if(vbo){
    glDeleteBuffers(1, &vbo);
    vbo = 0;
  }
}

void Cube::buildMesh(){
  std::vector<float> vertices;
  vertices.reserve((sizeof(cubeVertices) / sizeof(float)) * 2);

  constexpr int floatsPerTriangle = 9;
  for (std::size_t i = 0; i + floatsPerTriangle <= sizeof(cubeVertices) / sizeof(float); i += floatsPerTriangle){
    const glm::vec3 p0(cubeVertices[i], cubeVertices[i + 1], cubeVertices[i + 2]);
    const glm::vec3 p1(cubeVertices[i + 3], cubeVertices[i + 4], cubeVertices[i + 5]);
    const glm::vec3 p2(cubeVertices[i + 6], cubeVertices[i + 7], cubeVertices[i + 8]);

    const glm::vec3 normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));
    for (const glm::vec3& position : {p0, p1, p2}) {
      vertices.insert(vertices.end(), {position.x, position.y, position.z, normal.x, normal.y, normal.z});
    }
  }

  vertexCount = static_cast<int>(vertices.size() / 6);
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);

  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        reinterpret_cast<void*>(3 * sizeof(float)));

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
}

void Cube::draw()const{
  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}
