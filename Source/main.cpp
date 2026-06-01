#include <cstdlib>

#include "Application/Application.h"

int main(int, const char **) {
  auto &app = gtic::Application::GetInstance();
  app.Init();
  app.Loop();
  app.Exit();
  return EXIT_SUCCESS;
}
