#pragma once 
#include <glm/glm.hpp>

class Sphere{
public:
  Sphere(unsigned int sectors, unsigned int stacks, float radius);
  ~Sphere();

  void draw()const;

private:
  void buildMesh(unsigned int sectors, unsigned int stacks, float radius);
  
  int indexCount = 0;
  unsigned int vao = 0, vbo = 0, ebo = 0;
};
