#include <glad/glad.h>
#include "shader.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <filesystem>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace {
std::string resolveShaderPath(const char* path) {
  const std::filesystem::path requested(path);
  if (std::filesystem::exists(requested)) return requested.string();
#ifdef TREE_VISUALIZER_SOURCE_DIR
  const auto fromProject = std::filesystem::path(TREE_VISUALIZER_SOURCE_DIR) / requested;
  if (std::filesystem::exists(fromProject)) return fromProject.string();
#endif
  return requested.string();
}
}

Shader::Shader(const char* vertex, const char* fragment){
  const std::string vertexPath = resolveShaderPath(vertex);
  const std::string fragmentPath = resolveShaderPath(fragment);
  std::fstream vFile(vertexPath);
  std::fstream fFile(fragmentPath);

  if(!vFile.is_open() || !fFile.is_open()) {
    std::cerr << "Could not open shader files: " << vertexPath << " and " << fragmentPath << '\n';
    return;
  }

  std::stringstream vStream, fStream;
  vStream << vFile.rdbuf();
  fStream << fFile.rdbuf();

  std::string vString, fString;
  vString = vStream.str();
  fString = fStream.str();

  const char* vCode = vString.c_str();
  const char* fCode = fString.c_str();

  unsigned int Vertex, Fragment;

  Vertex = glCreateShader(GL_VERTEX_SHADER);
  Fragment = glCreateShader(GL_FRAGMENT_SHADER);

  glShaderSource(Vertex, 1, &vCode, NULL);
  glShaderSource(Fragment, 1, &fCode, NULL);

  glCompileShader(Vertex);
  checkForCompilationErrors(Vertex, "Vertex");
  glCompileShader(Fragment);
  checkForCompilationErrors(Fragment, "Fragment");

  GLint vertexSuccess = GL_FALSE;
  GLint fragmentSuccess = GL_FALSE;
  glGetShaderiv(Vertex, GL_COMPILE_STATUS, &vertexSuccess);
  glGetShaderiv(Fragment, GL_COMPILE_STATUS, &fragmentSuccess);
  if (!vertexSuccess || !fragmentSuccess) {
    glDeleteShader(Vertex);
    glDeleteShader(Fragment);
    return;
  }

  ID = glCreateProgram();

  glAttachShader(ID, Vertex);
  glAttachShader(ID, Fragment);

  glLinkProgram(ID);
  glDeleteShader(Vertex);
  glDeleteShader(Fragment);

  int success;
  char infoLog[1024];

  glGetProgramiv(ID, GL_LINK_STATUS, &success);
  if(!success){
    glGetProgramInfoLog(ID, 1024,NULL , infoLog);
    std::cerr << "Error Linking Program: " << infoLog << "\n";
    glDeleteProgram(ID);
    ID = 0;
  }
}

Shader::~Shader(){
  if (ID != 0)
    glDeleteProgram(ID);
}

void Shader::checkForCompilationErrors(unsigned int shader, const char *type){
  int success;
  char infoLog[1024];

  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if(!success){
    glGetShaderInfoLog(shader, 1024,NULL , infoLog);
    std::cerr << "Error compiling " << type << " Shader: " << infoLog << "\n";
  }
}

void Shader::use()const{
  glUseProgram(ID);
}

void Shader::setBool(const char* name, int value)const {
  glUniform1i(glGetUniformLocation(ID, name), value);
};

void Shader::setInt(const char* name, int value)const{
  glUniform1i(glGetUniformLocation(ID, name), value);
};

void Shader::setFloat(const char* name, float value)const{
  glUniform1f(glGetUniformLocation(ID, name), value);
};

void Shader::setVec3(const char* name, const glm::vec3& vec)const{
  glUniform3fv(glGetUniformLocation(ID, name),1, glm::value_ptr(vec));
};

void Shader::setVec2(const char* name, const glm::vec2& vec)const{
  glUniform2fv(glGetUniformLocation(ID, name),1, glm::value_ptr(vec));
};

void Shader::setVec4(const char* name, const glm::vec4& vec)const{
  glUniform4fv(glGetUniformLocation(ID, name), 1, glm::value_ptr(vec));
};

void Shader::setMat3(const char* name, const glm::mat3& mat)const{
  glUniformMatrix3fv(glGetUniformLocation(ID, name), 1, false, glm::value_ptr(mat));
};

void Shader::setMat4(const char* name, const glm::mat4& mat)const{
  glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, false, glm::value_ptr(mat));
};
