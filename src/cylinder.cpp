#include <glad/glad.h>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <vector>
#include <cmath>
#include "cylinder.hpp"

Cylinder::Cylinder(unsigned int segments, float radius, float height)
  :vao(0),vbo(0),ebo(0){
  if (segments < 3 || !std::isfinite(radius) || !std::isfinite(height) ||
      radius <= 0.0f || height <= 0.0f)
    return;
  buildMesh(segments, radius, height);
}

Cylinder::~Cylinder(){
  if(vao){
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
  if(vbo){
    glDeleteBuffers(1, &vbo);
    vbo = 0;
  }

  if(ebo){
    glDeleteBuffers(1, &ebo);
    ebo = 0;
  }
}

void Cylinder::buildMesh(unsigned int segments, float radius, float height){
  std::vector<float> vertices;
  std::vector<unsigned int > indices;

  for(unsigned int i = 0; i <= segments; i++){
    float theta = 2.0f * i *  glm::pi<float>() / segments;

    float x = radius * cos(theta);
    float z = radius * sin(theta);

    vertices.push_back(x);
    vertices.push_back(-height / 2.0f);
    vertices.push_back(z);

    vertices.push_back(cos(theta));
    vertices.push_back(0.0f);
    vertices.push_back(sin(theta));

    vertices.push_back(x);
    vertices.push_back(height /2.0f);
    vertices.push_back(z);


    vertices.push_back(cos(theta));
    vertices.push_back(0);
    vertices.push_back(sin(theta));

  }

  // centre inferieur
  vertices.push_back(0.0f);
  vertices.push_back(-height / 2.0f);
  vertices.push_back(0.0f);

  vertices.push_back(0.0f);
  vertices.push_back(-1.0f);
  vertices.push_back(0.0f);

  unsigned int bottomCenter = 2 * (segments + 1);

  // centre superieur
  vertices.push_back(0.0f);
  vertices.push_back(height / 2.0f);
  vertices.push_back(0.0f);

  vertices.push_back(0.0f);
  vertices.push_back(1.0f);
  vertices.push_back(0.0f);

  unsigned int topCenter = bottomCenter + 1;

  for(unsigned int i = 0; i < segments; i++){
    unsigned int bottomCurrent = 2 * i ;
    unsigned int topCurrent = (2 * i) + 1;

    unsigned int bottomNext = 2 * (i + 1);
    unsigned int topNext = 2 * (i + 1) + 1;

    indices.push_back(bottomCurrent);
    indices.push_back(topNext);
    indices.push_back(bottomNext);

    indices.push_back(topNext);
    indices.push_back(bottomCurrent);
    indices.push_back(topCurrent);
  }

  for(unsigned int i = 0; i < segments; i++){
    unsigned int bottomCurrent = 2 * i;
    unsigned int bottomNext = 2 * (i + 1);

    indices.push_back(bottomCenter);
    indices.push_back(bottomCurrent);
    indices.push_back(bottomNext);
  }

  for(unsigned int i = 0; i < segments; i++){
    unsigned int topCurrent = 2 * i + 1;
    unsigned int topNext = 2 * (i + 1) + 1;

    indices.push_back(topCurrent);
    indices.push_back(topCenter);
    indices.push_back(topNext);
  }

  indexCount = static_cast<GLsizei>(indices.size());

  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glGenBuffers(1, &ebo);

  glBindVertexArray(vao);

  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size()*sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, false, 6 *sizeof(float), (void*)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, false, 6 *sizeof(float), (void*)(3 * sizeof(float)));

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
}

void Cylinder::draw()const{
  glBindVertexArray(vao);
  glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}

