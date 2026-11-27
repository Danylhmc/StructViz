#include <glad/glad.h>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <vector>
#include <cmath>
#include "sphere.hpp"

Sphere::Sphere(unsigned int sectors, unsigned int stacks, float radius)
  :vao(0),vbo(0),ebo(0){
  if (sectors < 3 || stacks < 2 || !std::isfinite(radius) || radius <= 0.0f)
    return;
  buildMesh(sectors, stacks, radius);
}

Sphere::~Sphere(){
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

void Sphere::buildMesh(unsigned int sectors, unsigned int stacks, float radius){
  std::vector<float> vertices;
  std::vector<unsigned int > indices;

  for(unsigned int i = 0; i<= stacks; i++){

    float phi = glm::pi<float>()* i / stacks;
    for(unsigned int j = 0; j<= sectors; j++){

      float theta = 2.0f * glm::pi<float>()* j / sectors;

      float x = radius * sin(phi) * cos(theta);
      float y = radius * cos(phi);
      float z = radius * sin(phi) * sin(theta);

      vertices.push_back(x);
      vertices.push_back(y);
      vertices.push_back(z);

      glm::vec3 position = glm::vec3(x, y, z);
      glm::vec3 normal = position / radius;

      vertices.push_back(normal.x);
      vertices.push_back(normal.y);
      vertices.push_back(normal.z);
    }
  }

  for(unsigned int i = 0; i < stacks; i++){
    for(unsigned int j = 0; j < sectors; j++){

      unsigned int p00 = i * (sectors + 1) + j;
      unsigned int p01 = p00 + 1;
      unsigned int p10 = p00 + (sectors + 1);
      unsigned int p11 = p10 + 1;

      indices.push_back(p00);
      indices.push_back(p10);
      indices.push_back(p01);

      indices.push_back(p10);
      indices.push_back(p11);
      indices.push_back(p01);
    }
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

void Sphere::draw()const{
  glBindVertexArray(vao);
  glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}

