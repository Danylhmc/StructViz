#version 330 core 

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 color;

void main(){
  vec3 normal = normalize(Normal);

  //ambient 
  float ambientStrength = 0.15f;
  vec3 ambient = lightColor * ambientStrength;

  //diffuse 
  vec3 lightDir = normalize(lightPos - FragPos);
  float diff = max(dot(lightDir, normal), 0.0);
  vec3 diffuse = diff * lightColor;

  //specular
  float shininess = 32.0f;
  float specularStrenght = 0.5f;
  vec3 viewDir = normalize(viewPos - FragPos);
  vec3 reflectDir = reflect(-lightDir, normal);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
  vec3 specular = specularStrenght * spec * lightColor;

  vec3 result = (ambient + diffuse)* color + specular;
  FragColor = vec4(result, 1.0);
}
