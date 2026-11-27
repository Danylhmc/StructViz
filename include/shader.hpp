#pragma once 

#include <glm/glm.hpp>

class Shader{
public:
  Shader(const char* vertex, const char* fragment);
  ~Shader();

  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;

  void checkForCompilationErrors(unsigned int shader, const char* type);
  void use() const;

  void setBool(const char* name, int value)const;
  void setInt(const char* name, int value)const;
  void setFloat(const char* name, float value)const;
  
  void setVec3(const char* name, const glm::vec3& vec)const;
  void setVec2(const char* name, const glm::vec2& vec)const;
  void setVec4(const char* name, const glm::vec4& vec)const;

  void setMat3(const char* name, const glm::mat3& mat)const;
  void setMat4(const char* name, const glm::mat4& mat)const;
private:
  unsigned int ID = 0;
};

