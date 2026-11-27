#include "tree.hpp"
#include "shader.hpp"
#include <glad/glad.h>
#include <cmath>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Tree::Tree(Node* root)
  :root(root),
  cylinder(32.0f, 0.2f, 2.0f),
  sphere(16.0f, 32.0f, 1.0f),
  shader("shaders/nodeVertex.glsl", "shaders/nodeFragment.glsl"),
  textRenderer(""){
  depth = height(root);
  buildTree();
}

void Tree::buildTree(){
    nodes.clear();
    edges.clear();

    buildRecursive(root, 0.0f, 0, initialSpacing);
}

void Tree::buildRecursive(Node *node, float x, int depth, float offset){
  if(node == NULL)
    return;
  
  float y = -depth * levelSpacing;
  glm::vec3 position = {x, y, 0.0f};

  nodes.push_back({node, position, {0.0f, 0.0f, 1.0f}});

  if(node->left != nullptr){
    edges.push_back({position, glm::vec3(x - offset, y - levelSpacing, 0.0f), std::sqrt(levelSpacing * levelSpacing + offset * offset)});
    buildRecursive(node->left, x - offset, 1 + depth, offset / 2.0f);
  }

  if(node->right != nullptr){
    edges.push_back({position, glm::vec3(x + offset, y - levelSpacing, 0.0f), std::sqrt(levelSpacing * levelSpacing + offset * offset)});
    buildRecursive(node->right, x + offset, 1 + depth, offset /2.0f);
  }
}

void Tree::draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position){
  glm::vec3 pos = position + glm::vec3((depth -1 + initialSpacing) * 2.0f, (depth - 1) * levelSpacing, 0.0f);

  static const glm::vec3 lightColor = {0.9f, 0.8f, 0.8f};
  static const glm::vec3 lightPos = {5.0f, 5.0f, 10.0f};

  glm::mat4 model = glm::mat4(1.0f);

  shader.use();
  shader.setMat4("view", view);
  shader.setMat4("projection", projection);
  shader.setVec3("lightColor", lightColor);
  shader.setVec3("lightPos", lightPos);
  shader.setVec3("viewPos", viewPos);
  
  for(auto& node : nodes){
    model = glm::mat4(1.0f);
    model = glm::translate(model, pos + node.position);
    shader.setMat4("model", model);
    shader.setVec3("color", node.color);
    sphere.draw();
  }

  for(auto& edge : edges){
    model = glm::mat4(1.0f);
    model = glm::translate(model, pos + (edge.end + edge.start)/2.0f);

    glm::vec3 direction = edge.end - edge.start;
    float length = glm::length(direction);

    glm::vec3 U(0.0f, 1.0f, 0.0f);
    glm::vec3 D = glm::normalize(direction);

    float angle = acos(glm::clamp(glm::dot(U, D), -1.0f, 1.0f));
    glm::vec3 rotationAxis = glm::cross(U, D);

    model = glm::rotate(model, angle, rotationAxis);
    model = glm::scale(model, glm::vec3(1.0f, edge.scale / 2.0f, 1.0f));
    shader.setMat4("model", model);
    shader.setVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));
    cylinder.draw();
  }

  GLint viewport[4]{};
  glGetIntegerv(GL_VIEWPORT, viewport);

  for (const auto& node : nodes) {
    const glm::vec3 worldPosition = pos + node.position;
    const glm::vec4 clip = projection * view * glm::vec4(worldPosition, 1.0f);
    if (clip.w <= 0.0f) continue;

    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    if (ndc.x < -1.0f || ndc.x > 1.0f || ndc.y < -1.0f || ndc.y > 1.0f || ndc.z < -1.0f || ndc.z > 1.0f)
      continue;

    const std::string label = std::to_string(node.data->value);
    constexpr float textScale = 0.7f;
    const float labelWidth = static_cast<float>(label.size()) * 9.0f * textScale;
    const float screenX = (ndc.x * 0.5f + 0.5f) * static_cast<float>(viewport[2]);
    const float screenY = (ndc.y * 0.5f + 0.5f) * static_cast<float>(viewport[3]);

    textRenderer.renderText(label, screenX - labelWidth * 0.5f, screenY + 12.0f, textScale, glm::vec3(1.0f, 1.0f, 1.0f));
  }
}

void Tree::setNodeColor(Node* node, const glm::vec3& color){
  for(auto& n : nodes){
    if(n.data == node){
      n.color = color;
    }
  }
}

void Tree::resetColors(){
  for (auto& node : nodes)
    node.color = glm::vec3(0.0f, 0.0f, 1.0f);
}
