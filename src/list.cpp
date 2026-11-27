#include "list.hpp"
#include "listLib.h"
#include "shader.hpp"
#include <glad/glad.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

List::List(List_Node* head)
  :head(head),
  cylinder(32.0f, 0.2f, 2.0f),
  sphere(16.0f, 32.0f, 1.0f),
  shader("shaders/nodeVertex.glsl", "shaders/nodeFragment.glsl"),
  textRenderer(""){
  buildList();
}

void List::buildList(){
    nodes.clear();
    edges.clear();

    buildRecursive(head, 0.0f, 1.0f);
}

void List::buildRecursive(List_Node *node, float x, float y){
  if(node == NULL)
    return;

  glm::vec3 position = {x, y, 0.0f};

  nodes.push_back({node, position});

  if(node->next != nullptr){
    edges.push_back({position, glm::vec3(x + offset, y, 0.0f)});
    buildRecursive(node->next, x + offset, y);
  }
}

void List::draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position){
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
    model = glm::translate(model, position + node.position - glm::vec3(0.0f, sphereRadius, 0.0f));

    shader.setMat4("model", model);
    shader.setVec3("color", node.color);
    sphere.draw();
  }

  for(auto& edge : edges){
    model = glm::mat4(1.0f);
    model = glm::translate(model, position + (edge.end + edge.start)/2.0f - glm::vec3(0.0f, sphereRadius, 0.0f));
    model = glm::scale(model, glm::vec3(offset * 0.5f, 1.0f, 1.0f));
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    shader.setMat4("model", model);
    shader.setVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));
    cylinder.draw();
  }

  GLint viewport[4]{};
  glGetIntegerv(GL_VIEWPORT, viewport);

  for (const auto& node : nodes) {
    const glm::vec3 worldPosition = position + node.position + - glm::vec3(0.0f, sphereRadius, 0.0f);
    const glm::vec4 clip = projection * view * glm::vec4(worldPosition, 1.0f);

    if (clip.w <= 0.0f) continue;

    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    if (ndc.x < -1.0f || ndc.x > 1.0f || ndc.y < -1.0f || ndc.y > 1.0f || ndc.z < -1.0f || ndc.z > 1.0f)
      continue;

    const std::string label = std::to_string((int)node.data->value);
    constexpr float textScale = 0.7f;
    const float labelWidth = static_cast<float>(label.size()) * 9.0f * textScale;
    const float screenX = (ndc.x * 0.5f + 0.5f) * static_cast<float>(viewport[2]);
    const float screenY = (ndc.y * 0.5f + 0.5f) * static_cast<float>(viewport[3]);

    textRenderer.renderText(label, screenX - labelWidth * 0.5f, screenY + 12.0f, textScale, glm::vec3(1.0f, 1.0f, 1.0f));
  }
}

void List::setNodeColor(List_Node* node, const glm::vec3& color){
  for(auto& n : nodes){
    if(n.data == node)
      n.color = color;
  }
}

void List::resetColors(){
  for (auto& node : nodes)
    node.color = glm::vec3(0.0f, 0.0f, 1.0f);
}
