 cmake_minimum_required(VERSION 3.20)
 project(CryptoWatcher LANGUAGES CXX)

 set(CMAKE_CXX_STANDARD 20)
 set(CMAKE_CXX_STANDARD_REQUIRED ON)

 include(FetchContent)

 # --- cpp-httplib ---
 FetchContent_Declare(
         httplib
         GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
         GIT_TAG v0.15.3
 )
 FetchContent_MakeAvailable(httplib)

 # --- nlohmann/json ---
 FetchContent_Declare(
         json
         GIT_REPOSITORY https://github.com/nlohmann/json.git
         GIT_TAG v3.11.3
 )
 FetchContent_MakeAvailable(json)

 # --- ImGui ---
 FetchContent_Declare(
         imgui
         GIT_REPOSITORY https://github.com/ocornut/imgui.git
         GIT_TAG v1.91.5
 )
 FetchContent_MakeAvailable(imgui)

 find_package(OpenSSL REQUIRED)
 find_package(OpenGL REQUIRED)
 find_package(glfw3 REQUIRED)

 add_executable(CryptoWatcher
         src/main.cpp
         src/App.cpp
         src/ApiClient.cpp
         src/Storage.cpp
         src/Crypto.cpp

         # ImGui core
         ${imgui_SOURCE_DIR}/imgui.cpp
         ${imgui_SOURCE_DIR}/imgui_draw.cpp
         ${imgui_SOURCE_DIR}/imgui_tables.cpp
         ${imgui_SOURCE_DIR}/imgui_widgets.cpp

         # ImGui backends
         ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
         ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
 )

 target_include_directories(CryptoWatcher PRIVATE
         src
         ${imgui_SOURCE_DIR}
         ${imgui_SOURCE_DIR}/backends
 )

 target_link_libraries(CryptoWatcher PRIVATE
         httplib::httplib
         nlohmann_json::nlohmann_json
         OpenSSL::SSL OpenSSL::Crypto
         glfw
         OpenGL::GL
 )
