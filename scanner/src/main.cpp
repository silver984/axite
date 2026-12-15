#include <SDL3/SDL.h>

#include <glad/glad.h>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

#include <cstdint>

int main(int argc, char* argv[]) {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  SDL_Window*   window = SDL_CreateWindow("Axite Scanner", 400, 300, SDL_WINDOW_OPENGL);
  SDL_GLContext ctx    = SDL_GL_CreateContext(window);

  gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));

  ImGui::CreateContext();
  ImGui::StyleColorsDark();
  ImGui::GetIO().IniFilename = nullptr;

  ImGui_ImplSDL3_InitForOpenGL(window, ctx);
  ImGui_ImplOpenGL3_Init("#version 330 core");

  bool running          = true;
  bool window_minimized = false;

  constexpr uint64_t ns      = 1'000'000'000 / 30;
  uint64_t           next_ns = SDL_GetTicksNS();

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      ImGui_ImplSDL3_ProcessEvent(&event);
      switch (event.type) {
      case SDL_EVENT_QUIT:             running = false; break;
      case SDL_EVENT_WINDOW_MINIMIZED: window_minimized = true; break;
      case SDL_EVENT_WINDOW_RESTORED:  window_minimized = false; break;
      }
    }

    if (window_minimized) {
      SDL_DelayNS(100'000'000);
      next_ns = SDL_GetTicksNS();
      continue;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();

    ImGui::NewFrame();

    glClear(GL_COLOR_BUFFER_BIT);
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    SDL_GL_SwapWindow(window);

    next_ns += ns;
    uint64_t const now_ns = SDL_GetTicksNS();
    if (now_ns < next_ns) SDL_DelayPrecise(next_ns - now_ns);
    else
      next_ns = now_ns;
  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyContext();

  SDL_GL_DestroyContext(ctx);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}