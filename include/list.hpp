#pragma once
#include "listLib.h"
#include "sphere.hpp"
#include "cylinder.hpp"
#include "shader.hpp"
#include "textRenderer.hpp"
#include <vector>

struct VisualListNode {
  List_Node* data;
  glm::vec3 position;
  glm::vec3 color = glm::vec3(0.0f, 0.0f, 1.0f);
};

struct VisualListEdge {
  glm::vec3 start;
  glm::vec3 end;
};

class List{
public:
  List(List_Node* head);

  void draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position);
  void setNodeColor(List_Node* node, const glm::vec3& color);
  void resetColors();
private:
  void buildList();
  void buildRecursive(List_Node* node, float x, float y);
  List_Node* head;

  Cylinder cylinder;
  Sphere sphere;

  std::vector<VisualListNode> nodes;
  std::vector<VisualListEdge> edges;

  Shader shader;
  TextRenderer textRenderer;
  
  float sphereRadius = 1.0f;
  float offset = 3.0f;
};

