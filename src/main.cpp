#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/quaternion_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>
#include <iostream>
#include <algorithm>
#include "tree.hpp"
#include "treeLib.h"
#include "listLib.h"
#include "list.hpp"
#include "array.hpp"
#include "shader.hpp"
#include <array>
#include <numeric>
#include <vector>
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "implot.h"

enum class EvType{
  Cmp, Found
};

struct Tree_Event{
  EvType type;
  Node* node;
};

struct List_Event{
  EvType type;
  List_Node* node;
};

struct Array_Event{
  EvType type;
  int i;
};

std::vector<Tree_Event> Tevents;
std::vector<List_Event> Levents;
std::vector<Array_Event> Aevents;

static void Trec(EvType type, Node* node){
  Tevents.push_back({type, node});
}

static void Lrec(EvType type, List_Node* node){
  Levents.push_back({type, node});
}

static void Arec(EvType type, int index){
  Aevents.push_back({type, index});
}

namespace Ev{
bool treeSearch(Node* root, int value){
  while (root != nullptr) {
    Trec(EvType::Cmp, root);
    if (root->value == value) {
      Trec(EvType::Found, root);
      return true;
    }
    root = value < root->value ? root->left : root->right;
  }
  return false;
}

List_Node* listSearch(List_Node* node, int value){
  while (node != nullptr) {
    Lrec(EvType::Cmp, node);
    if (node->value == static_cast<float>(value)) {
      Lrec(EvType::Found, node);
      return node;
    }
    node = node->next;
  }
  return nullptr;
}
}

static constexpr glm::vec3 cmpColor = glm::vec3(1.0f, 0.62f, 0.12f);
static constexpr glm::vec3 foundColor = glm::vec3(0.18f, 0.82f, 0.48f);

std::size_t treeEventIndex = 0;
std::size_t listEventIndex = 0;
std::size_t arrayEventIndex = 0;
std::size_t treeComparisons = 0;
std::size_t listComparisons = 0;
std::size_t arrayComparisons = 0;
bool searchPrepared = false;
std::array<bool, 3> searchFound{};
bool running = false;

static Tree* tree_p = nullptr;
static List* list_p = nullptr;
static Array* array_p = nullptr;
static Node* treeRoot = nullptr;
static List_Node* listHead = nullptr;
static std::array<float, 10> arrayValues{};
static int intValue = 5;
static float speed = 50.0f;
static double lastStepTime = 0.0;
static bool done = false;

void clearEvents(){
  Tevents.clear();
  Levents.clear();
  Aevents.clear();
  treeEventIndex = 0;
  listEventIndex = 0;
  arrayEventIndex = 0;
  treeComparisons = 0;
  listComparisons = 0;
  arrayComparisons = 0;
  searchPrepared = false;
  searchFound = {false, false, false};
  done = false;
  running = false;
  if (tree_p) tree_p->resetColors();
  if (list_p) list_p->resetColors();
  if (array_p) array_p->resetColors();
}

void prepareSearch(){
  clearEvents();
  searchFound[0] = false;
  searchFound[1] = Ev::listSearch(listHead, intValue) != nullptr;
  searchFound[2] = Ev::treeSearch(treeRoot, intValue);
  for (std::size_t i = 0; i < arrayValues.size(); ++i) {
    Arec(EvType::Cmp, static_cast<int>(i));
    if (arrayValues[i] == static_cast<float>(intValue)) {
      Arec(EvType::Found, static_cast<int>(i));
      searchFound[0] = true;
      break;
    }
  }
  searchPrepared = true;
  done = Tevents.empty() && Levents.empty() && Aevents.empty();
}

bool allEventsConsumed(){
  return treeEventIndex >= Tevents.size() &&
         listEventIndex >= Levents.size() &&
         arrayEventIndex >= Aevents.size();
}

void step(){
  if (!searchPrepared) prepareSearch();
  if (allEventsConsumed()) {
    running = false;
    done = true;
    return;
  }

  if (treeEventIndex < Tevents.size()) {
    const Tree_Event& event = Tevents[treeEventIndex++];
    tree_p->setNodeColor(event.node, event.type == EvType::Found ? foundColor : cmpColor);
    if (event.type == EvType::Cmp) ++treeComparisons;
  }
  if (listEventIndex < Levents.size()) {
    const List_Event& event = Levents[listEventIndex++];
    list_p->setNodeColor(event.node, event.type == EvType::Found ? foundColor : cmpColor);
    if (event.type == EvType::Cmp) ++listComparisons;
  }
  if (arrayEventIndex < Aevents.size()) {
    const Array_Event& event = Aevents[arrayEventIndex++];
    array_p->setElementColor(event.i, event.type == EvType::Found ? foundColor : cmpColor);
    if (event.type == EvType::Cmp) ++arrayComparisons;
  }

  if (allEventsConsumed()) {
    running = false;
    done = true;
  }
}

double stepIntervalSeconds(){
  return 0.5 - (speed - 1.0) * (0.47 / 99.0);
}

static int scr_width = 1280;
static int scr_height = 720;

float currentTime = 0.0f;
float deltaTime = 0.0f;
float lastFrameTime = 0.0f;

glm::vec3 cameraPos = glm::vec3(0.0f, 5.5f, 34.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

bool firstMouse = true;
float yaw = -90.0f;
float pitch = 0.0f;

float lastX, lastY;
float sensitivity = 0.08f;

void mouse_callback(GLFWwindow* window, double xpos, double ypos){
  if ((ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse) ||
      glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS) {
    firstMouse = true;
    return;
  }

  if(firstMouse){
    lastX = (float)xpos;
    lastY = (float)ypos;

    firstMouse = false;
  }

  float xoffset = (float)xpos - lastX;
  float yoffset = lastY - (float)ypos;

  lastX = (float)xpos;
  lastY = (float)ypos;

  xoffset *= sensitivity;
  yoffset *= sensitivity;

  yaw += xoffset;
  pitch += yoffset;

  if(pitch > 89.9f) pitch = 89.9f;
  if(pitch < -89.9f) pitch = -89.9f;

  glm::vec3 direction;

  direction.x = glm::cos(glm::radians(yaw))* glm::cos(glm::radians(pitch));
  direction.y = glm::sin(glm::radians(pitch));
  direction.z = glm::cos(glm::radians(pitch))* glm::sin(glm::radians(yaw));

  cameraFront = glm::normalize(direction);
}

float fov = 18.5f;
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset){
  if (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse)
    return;
  fov -= (float)yoffset;
  if(fov < 10) fov = 10;
  if(fov > 90) fov = 90;
}

void frameBufferSize_callback(GLFWwindow* window, int width, int height){
  if (width <= 0 || height <= 0)
    return;

  scr_width = width;
  scr_height = height;
  glViewport(0, 0, width, height);
}

void handleInputs(GLFWwindow* window, float frameDeltaTime){
  if (ImGui::GetIO().WantCaptureKeyboard)
    return;
  if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
  glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp));
  const float cameraSpeed = 30.0f * frameDeltaTime;

  if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos += glm::vec3(cameraFront.x, 0, cameraFront.z) * cameraSpeed;
  if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= glm::vec3(cameraFront.x, 0, cameraFront.z) * cameraSpeed;
  if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos += right * cameraSpeed;
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos -= right * cameraSpeed;
  if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) cameraPos += cameraUp * cameraSpeed;
  if(glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS) cameraPos -= cameraUp * cameraSpeed;

  if(glfwGetKey(window, GLFW_KEY_F2) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  if(glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

}

void showControls(float panelWidth, float panelHeight){
  ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(panelWidth, panelHeight), ImGuiCond_Always);
  ImGui::Begin("Tree Visualizer", nullptr,
               ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
               ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);

  const bool changed = ImGui::InputInt("Value to find", &intValue);
  ImGui::SliderFloat("Speed", &speed, 1.0f, 100.0f, "%.0f%%");
  if (changed) clearEvents();

  ImGui::Separator();
  if (ImGui::Button(running ? "Pause" : "Start", ImVec2(90.0f, 0.0f))) {
    if (running) {
      running = false;
    } else {
      if (!searchPrepared || done) prepareSearch();
      running = !allEventsConsumed();
      lastStepTime = glfwGetTime();
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Step", ImVec2(70.0f, 0.0f))) {
    running = false;
    if (!searchPrepared || done) prepareSearch();
    step();
  }
  ImGui::SameLine();
  if (ImGui::Button("Reset", ImVec2(70.0f, 0.0f))) clearEvents();

  ImGui::Separator();
  if (!searchPrepared) {
    ImGui::TextWrapped("The search advances through all three structures together.");
  } else if (done) {
    ImGui::Text("Search complete");
  } else {
    ImGui::Text("Searching...");
  }
  ImGui::Separator();
  const ImVec4 foundText(0.25f, 0.9f, 0.5f, 1.0f);
  const ImVec4 missedText(1.0f, 0.35f, 0.3f, 1.0f);
  ImGui::Text("Tree: %zu comparisons", treeComparisons);
  if (done) ImGui::SameLine();
  if (done) ImGui::TextColored(searchFound[2] ? foundText : missedText, searchFound[2] ? "found" : "not found");
  ImGui::Text("List: %zu comparisons", listComparisons);
  if (done) ImGui::SameLine();
  if (done) ImGui::TextColored(searchFound[1] ? foundText : missedText, searchFound[1] ? "found" : "not found");
  ImGui::Text("Array: %zu comparisons", arrayComparisons);
  if (done) ImGui::SameLine();
  if (done) ImGui::TextColored(searchFound[0] ? foundText : missedText, searchFound[0] ? "found" : "not found");
  ImGui::TextColored(ImVec4(1.0f, 0.62f, 0.12f, 1.0f), "Amber: comparison");
  ImGui::TextColored(ImVec4(0.18f, 0.82f, 0.48f, 1.0f), "Green: found");
  ImGui::End();

  static float values[100];
  for (int i = 0; i < 100; i++) {
    values[i] = sin(i * 0.1f);
  }

  ImGui::Begin("Graph");

  if (ImPlot::BeginPlot("Sin Wave")) {
    ImPlot::PlotLine( "Sin(x)", values, 100);
    ImPlot::EndPlot();
  }

  ImGui::End();
}

int main() {
  if (!glfwInit()){
    glfwTerminate();
    std::cerr << "Error initializing glfw" ;
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(scr_width, scr_height, "Tree Visualizer", nullptr, nullptr);
  
  if (!window) {
    glfwTerminate();
    std::cerr << "Error creating a window\n";
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetCursorPosCallback(window, mouse_callback);
  glfwSetScrollCallback(window, scroll_callback);
  glfwSetFramebufferSizeCallback(window, frameBufferSize_callback);

  if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
    glfwDestroyWindow(window);
    glfwTerminate();
    std::cerr << "Error glad\n";
    return -1;
  }

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImPlot::CreateContext();

  ImGui::StyleColorsDark();

  ImGuiIO& io = ImGui::GetIO();
  io.Fonts->AddFontDefaultBitmap();

  const bool glfwBackendReady = ImGui_ImplGlfw_InitForOpenGL(window, true);
  const bool openglBackendReady = glfwBackendReady && ImGui_ImplOpenGL3_Init("#version 330");

  if (!glfwBackendReady || !openglBackendReady) {
    if (openglBackendReady) ImGui_ImplOpenGL3_Shutdown();
    if (glfwBackendReady) ImGui_ImplGlfw_Shutdown();
   
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    std::cerr << "Could not initialize ImGui backends\n";
    return -1;
  }

  glfwGetFramebufferSize(window, &scr_width, &scr_height);
  glViewport(0, 0, scr_width, scr_height);

  Node* root = nullptr;
  TList head = createList();
  {
    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

    constexpr int values[] = {7, 3, 11, 1, 5, 9, 13, 0, 2, 4, 6, 8, 10, 12, 14};
    for (int value : values)
      root = insertBST(root, value);

    Tree tree(root);
    tree_p = &tree;
    treeRoot = root;

    for (int value = 0; value < 10; ++value)
      head = addAtBegin(head, static_cast<float>(value));

    List list(head);
    list_p = &list;
    listHead = head;

    std::iota(arrayValues.begin(), arrayValues.end(), 0.0f);
    Array array(arrayValues);
    array_p = &array;

    float floorVertices[] = {
      -1.0f, 0.0f, -1.0f,
       1.0f, 0.0f, -1.0f,
       1.0f, 0.0f,  1.0f,
       1.0f, 0.0f,  1.0f,
      -1.0f, 0.0f,  1.0f,
      -1.0f, 0.0f, -1.0f
    };
    GLuint floorVao = 0;
    GLuint floorVbo = 0;
    glGenVertexArrays(1, &floorVao);
    glGenBuffers(1, &floorVbo);
    glBindVertexArray(floorVao);
    glBindBuffer(GL_ARRAY_BUFFER, floorVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(floorVertices), floorVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.025f, 0.035f, 0.06f, 1.0f);
    lastFrameTime = static_cast<float>(glfwGetTime());
    while (!glfwWindowShouldClose(window)) {
      currentTime = static_cast<float>(glfwGetTime());
      deltaTime = currentTime - lastFrameTime;
      lastFrameTime = currentTime;

      glfwPollEvents();
      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();

      const int panelWidth = std::min(scr_width / 3, std::max(220, scr_width / 4));
      const int sceneWidth = std::max(1, scr_width - panelWidth);

      showControls(static_cast<float>(panelWidth), static_cast<float>(scr_height));

      ImGui::Render();

      if (running && currentTime - lastStepTime >= stepIntervalSeconds()) {
        step();
        lastStepTime = currentTime;
      }

      glDisable(GL_SCISSOR_TEST);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      handleInputs(window, deltaTime);
      for (int i = 0; i < 3; ++i) {
        const int top = (scr_height * i) / 3;
        const int bottom = (scr_height * (i + 1)) / 3;
        const int viewportHeight = std::max(1, bottom - top);
        const int viewportY = scr_height - bottom;
        glViewport(panelWidth, viewportY, sceneWidth, viewportHeight);

        const glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        const glm::mat4 projection = glm::perspective(glm::radians(fov),
            static_cast<float>(sceneWidth) / static_cast<float>(viewportHeight), 0.1f, 1000.0f);

        shader.use();
        const glm::mat4 model = glm::scale(glm::mat4(1.0f), glm::vec3(100.0f));
        shader.setMat4("model", model);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        glBindVertexArray(floorVao);
       // glDrawArrays(GL_TRIANGLES, 0, 6);

        if (i == 0)
          tree.draw(view, projection, cameraPos, glm::vec3(-22.0f, 1.1f, 0.0f));
        else if (i == 1)
          list.draw(view, projection, cameraPos, glm::vec3(-13.5f, 5.5f, 0.0f));
        else
          array.draw(view, projection, cameraPos, glm::vec3(-13.5f, 5.5f, 0.0f));
      }

      glViewport(0, 0, scr_width, scr_height);
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
      glfwSwapBuffers(window);
    }

    glDeleteBuffers(1, &floorVbo);
    glDeleteVertexArrays(1, &floorVao);
  }

  freeTree(root);
  freeList(head);
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  ImPlot::DestroyContext();
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}


