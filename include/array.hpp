#pragma once
#include <glm/glm.hpp>
#include <array>
#include <vector>
#include"cube.hpp"
#include "textRenderer.hpp"

struct Element{
  int index;
  glm::vec3 position;
  glm::vec3 color = glm::vec3(0.0f, 0.0f, 1.0f);
};

class Array{
public:
  Array(const std::array<float, 10>& array);

  void draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position);
  void setElementColor(int i, const glm::vec3& color);
  void resetColors();
private:
  void buildList();
  std::array<float, 10> array;

  Cube cube;

  std::vector<Element> elements;

  Shader shader;
  TextRenderer textRenderer;

  float offset = 3.0f;
};
