#include "array.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Array::Array(const std::array<float, 10>& array)
  :array(array),
  shader("shaders/nodeVertex.glsl", "shaders/nodeFragment.glsl"),
  textRenderer(""){
  buildList();
}

void Array::buildList(){
  for(std::size_t i = 0; i < array.size(); i++){
    elements.push_back({static_cast<int>(i), glm::vec3(offset * static_cast<float>(i), 0.0f, 0.0f)});
  }
}

void Array::draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& viewPos, const glm::vec3& position){
  static const glm::vec3 lightColor = {0.9f, 0.8f, 0.8f};
  static const glm::vec3 lightPos = {5.0f, 5.0f, 10.0f};

  glm::mat4 model = glm::mat4(1.0f);

  shader.use();
  shader.setMat4("view", view);
  shader.setMat4("projection", projection);
  shader.setVec3("lightColor", lightColor);
  shader.setVec3("lightPos", lightPos);
  shader.setVec3("viewPos", viewPos);

  for(auto& element : elements){
    model = glm::mat4(1.0f);
    model = glm::translate(model, position + element.position);

    shader.setMat4("model", model);
    shader.setVec3("color", element.color);
    cube.draw();
  }

  GLint viewport[4]{};
  glGetIntegerv(GL_VIEWPORT, viewport);

  for (const auto& element : elements) {
    const glm::vec3 worldPosition = position + element.position;
    const glm::vec4 clip = projection * view * glm::vec4(worldPosition, 1.0f);

    if (clip.w <= 0.0f) continue;

    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    if (ndc.x < -1.0f || ndc.x > 1.0f || ndc.y < -1.0f || ndc.y > 1.0f || ndc.z < -1.0f || ndc.z > 1.0f)
      continue;

    const std::string label = std::to_string((int)array[element.index]);
    constexpr float textScale = 0.7f;
    const float labelWidth = static_cast<float>(label.size()) * 9.0f * textScale;
    const float screenX = (ndc.x * 0.5f + 0.5f) * static_cast<float>(viewport[2]);
    const float screenY = (ndc.y * 0.5f + 0.5f) * static_cast<float>(viewport[3]);

    textRenderer.renderText(label, screenX - labelWidth * 0.5f, screenY + 12.0f, textScale, glm::vec3(1.0f, 1.0f, 1.0f));
  }
}

void Array::setElementColor(int i, const glm::vec3 &color){
  if (i < 0 || static_cast<std::size_t>(i) >= elements.size())
    return;
  elements[i].color = color;
}

void Array::resetColors(){
  for (auto& element : elements)
    element.color = glm::vec3(0.0f, 0.0f, 1.0f);
}
