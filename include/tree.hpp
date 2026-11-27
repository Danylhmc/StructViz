#pragma once
#include "treeLib.h"
#include "sphere.hpp"
#include "cylinder.hpp"
#include "shader.hpp"
#include "textRenderer.hpp"
#include <vector>

struct VisualNode {
  Node* data;
  glm::vec3 position;
  glm::vec3 color;
};

struct VisualEdge {
  glm::vec3 start;
  glm::vec3 end;
  float scale;
};

class Tree{
public:
  Tree(Node* root);

  void draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position);
  void setNodeColor(Node* node, const glm::vec3& color);
  void resetColors();
private:
  void buildTree();
  void buildRecursive(Node* node, float x, int depth, float offset);
  Node* root;

  Cylinder cylinder;
  Sphere sphere;

  std::vector<VisualNode> nodes;
  std::vector<VisualEdge> edges;

  Shader shader;
  TextRenderer textRenderer;

  float levelSpacing = 3.0f;
  float initialSpacing = 8.0f;
  int depth;
};
