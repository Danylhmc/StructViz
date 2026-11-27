#pragma once
#include <glm/glm.hpp>

class Cylinder{
public:
  Cylinder(unsigned int segments, float radius, float height);
  ~Cylinder();

  void draw()const;

private:
  void buildMesh(unsigned int segments, float radius, float height);
  
  int indexCount = 0;
  unsigned int vao = 0, vbo = 0, ebo = 0;
};

