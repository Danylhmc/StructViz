#include "textRenderer.hpp"

#include <array>
#include <filesystem>
#include <iostream>

namespace {
std::string findFont(const std::string& requested) {
  if (!requested.empty() && std::filesystem::exists(requested)) return requested;
  constexpr std::array<const char*, 4> candidates = {
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/liberation/LiberationSans-Regular.ttf",
      "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "/usr/local/share/fonts/DejaVuSans.ttf"
  };

  for (const char* candidate : candidates) {
    if (std::filesystem::exists(candidate)) return candidate;
  }

  return {};
}
}

TextRenderer::TextRenderer(const std::string& fontPath)
    : shader("shaders/textVertex.glsl", "shaders/textFragment.glsl") {
  const std::string resolvedFont = findFont(fontPath);
  
  if (resolvedFont.empty()) {
    std::cerr << "Could not find a font for node labels.\n";
    return;
  }

  FT_Library library = nullptr;
  if (FT_Init_FreeType(&library)) {
    std::cerr << "Could not initialize FreeType.\n";
    return;
  }

  FT_Face face = nullptr;
  if (FT_New_Face(library, resolvedFont.c_str(), 0, &face)) {
    std::cerr << "Could not load font: " << resolvedFont << '\n';
    FT_Done_FreeType(library);
    return;
  }

  FT_Set_Pixel_Sizes(face, 0, 24);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

  for (unsigned int code = 0; code < 128; ++code) {
    if (FT_Load_Char(face, code, FT_LOAD_RENDER)) continue;

    Character character;
    glGenTextures(1, &character.texture);
    glBindTexture(GL_TEXTURE_2D, character.texture);
    
    glTexImage2D(
      GL_TEXTURE_2D, 0, GL_RED,
      static_cast<GLsizei>(face->glyph->bitmap.width),
      static_cast<GLsizei>(face->glyph->bitmap.rows), 0,
      GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    character.size = {
      static_cast<int>(face->glyph->bitmap.width),
      static_cast<int>(face->glyph->bitmap.rows)
    };
    character.bearing = {face->glyph->bitmap_left, face->glyph->bitmap_top};
    character.advance = static_cast<unsigned int>(face->glyph->advance.x);
    characters.emplace(static_cast<unsigned char>(code), character);
  }

  glBindTexture(GL_TEXTURE_2D, 0);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  FT_Done_Face(face);
  FT_Done_FreeType(library);

  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);

  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);
}

TextRenderer::~TextRenderer() {
  for (const auto& [code, character] : characters) {
    (void)code;
    if (character.texture) glDeleteTextures(1, &character.texture);
  }
  if (vbo) glDeleteBuffers(1, &vbo);
  if (vao) glDeleteVertexArrays(1, &vao);
}

void TextRenderer::renderText(const std::string& text, float x, float y, float scale, const glm::vec3& color) {
  if (!vao || text.empty())
    return;

  GLint viewport[4]{};
  glGetIntegerv(GL_VIEWPORT, viewport);
  
  if (viewport[2] <= 0 || viewport[3] <= 0)
    return;

  const GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
  const GLboolean cullWasEnabled = glIsEnabled(GL_CULL_FACE);
  const GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
  
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_CULL_FACE);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  shader.use();
  shader.setVec2("screenSize", glm::vec2(viewport[2], viewport[3]));
  shader.setVec3("textColor", color);
  shader.setInt("textTexture", 0);

  glActiveTexture(GL_TEXTURE0);
  glBindVertexArray(vao);

  for (unsigned char code : text) {
    const auto found = characters.find(code);

    if (found == characters.end()) continue;
    const Character& character = found->second;
    const float xpos = x + character.bearing.x * scale;
    const float ypos = y - (character.size.y - character.bearing.y) * scale;
    const float width = character.size.x * scale;
    const float height = character.size.y * scale;
    const float vertices[6][4] = {
      {xpos,         ypos + height, 0.0f, 0.0f},
      {xpos,         ypos,          0.0f, 1.0f},
      {xpos + width, ypos,          1.0f, 1.0f},
      {xpos,         ypos + height, 0.0f, 0.0f},
      {xpos + width, ypos,          1.0f, 1.0f},
      {xpos + width, ypos + height, 1.0f, 0.0f}
    };

    glBindTexture(GL_TEXTURE_2D, character.texture);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    x += (character.advance >> 6) * scale;
  }

  glBindVertexArray(0);
  glBindTexture(GL_TEXTURE_2D, 0);
  if (depthWasEnabled) glEnable(GL_DEPTH_TEST);
  if (cullWasEnabled) glEnable(GL_CULL_FACE);
  if (blendWasEnabled) glEnable(GL_BLEND);
  else glDisable(GL_BLEND);
}
