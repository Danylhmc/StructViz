#pragma once

#include <glad/glad.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <glm/glm.hpp>
#include <map>
#include <string>
#include "shader.hpp"

class TextRenderer {
public:
  explicit TextRenderer(const std::string& fontPath);
  ~TextRenderer();

  TextRenderer(const TextRenderer&) = delete;
  TextRenderer& operator=(const TextRenderer&) = delete;

  void renderText(const std::string& text, float x, float y, float scale,
                  const glm::vec3& color);

private:
  struct Character {
    GLuint texture = 0;
    glm::ivec2 size{0};
    glm::ivec2 bearing{0};
    unsigned int advance = 0;
  };

  std::map<unsigned char, Character> characters;
  Shader shader;
  GLuint vao = 0;
  GLuint vbo = 0;
};
