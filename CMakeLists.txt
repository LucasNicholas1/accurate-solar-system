cmake_minimum_required(VERSION 4.3)
project(accurate_solar_system C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Needed by both branches (cglm is fetched on desktop and web)
include(FetchContent)

add_executable(accurate_solar_system
        src/main.c
        src/tools/program.h
        src/tools/program.c
        src/content/scene.h
        src/content/scene.c
        src/content/celestial/planet/planet.h
        src/content/celestial/planet/planet.c
        src/content/celestial/planet/sphere.c
        src/content/celestial/planet/sphere.h
        src/content/camera/camera.c
        src/content/camera/camera.h
        src/tools/texture.c
        src/tools/texture.h
        src/content/celestial/planet/planet_meta.c
        src/content/celestial/planet/planet_meta.h
        src/content/celestial/planet/planets.c
        src/content/celestial/planet/planets.h
        src/content/celestial/fetcher.c
        src/content/celestial/fetcher.h
        src/content/celestial/sun/sun.c
        src/content/celestial/sun/sun.h
        src/content/celestial/solar_system.c
        src/gl_platform.h
        src/gl_platform.c
)

# ---------------------------------------------------------------------------
# Platform split: web (Emscripten) vs desktop
# ---------------------------------------------------------------------------
if(EMSCRIPTEN)
    # Emscripten supplies GLFW (port) and the GL entry points: no glad, no OpenGL::GL.
    # Runtime paths live in Emscripten's virtual filesystem (see --preload-file below).
    set(ASSETS_DIR_VALUE "/assets/")
    set(KERNEL_DIR_VALUE "/kernels/")

    # --preload-file packing only happens at link time, so make the link depend on
    # the data files; otherwise editing a texture/kernel won't be re-packed.
    file(GLOB_RECURSE WEB_DATA_FILES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/*"
            "${CMAKE_CURRENT_SOURCE_DIR}/external/cspice/kernels/*"
    )

    set_target_properties(accurate_solar_system PROPERTIES
            SUFFIX ".html"
            LINK_DEPENDS "${WEB_DATA_FILES}"
    )

    target_compile_options(accurate_solar_system PRIVATE --use-port=contrib.glfw3)
    target_link_options(accurate_solar_system PRIVATE
            --use-port=contrib.glfw3
            -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2
            -sALLOW_MEMORY_GROWTH=1
            -sSTACK_SIZE=8388608
            "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets"
            "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/external/cspice/kernels@/kernels"
    )
else()
    set(ASSETS_DIR_VALUE "${CMAKE_CURRENT_SOURCE_DIR}/assets/")
    set(KERNEL_DIR_VALUE "${CMAKE_CURRENT_SOURCE_DIR}/external/cspice/kernels/")

    FetchContent_Declare(
            glfw
            GIT_REPOSITORY https://github.com/glfw/glfw.git
            GIT_TAG 3.5.1
            GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(glfw)

    add_library(glad STATIC external/glad/src/glad.c)
    target_include_directories(glad PUBLIC external/glad/include)

    find_package(OpenGL REQUIRED)

    target_link_libraries(accurate_solar_system PRIVATE glfw glad)
endif()

# ---------------------------------------------------------------------------
# cglm (on Emscripten a SHARED request falls back to STATIC with a harmless warning)
# ---------------------------------------------------------------------------
FetchContent_Declare(
        cglm
        GIT_REPOSITORY https://github.com/recp/cglm.git
        GIT_TAG v0.9.6
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(cglm)

# ---------------------------------------------------------------------------
# soil2
# ---------------------------------------------------------------------------
file(GLOB SOIL2_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/external/soil2/srcs/*.c"
)

add_library(soil2 STATIC ${SOIL2_SOURCES})

target_include_directories(soil2 PUBLIC
        external/soil2/incs
)

if(EMSCRIPTEN)
    # Tell soil2 it is talking to GLES/WebGL2 instead of desktop GL.
    # If its EGL headers cause trouble, also add SOIL_NO_EGL here.
    target_compile_definitions(soil2 PUBLIC SOIL_GLES2)
else()
    target_include_directories(soil2 PRIVATE
            external/glad/include
    )
    target_link_libraries(soil2 PUBLIC
            glad
            OpenGL::GL
    )
endif()

# ---------------------------------------------------------------------------
# cspice
# ---------------------------------------------------------------------------
add_subdirectory(external/cspice)

if(EMSCRIPTEN AND TARGET cspice)
    # NAIF's f2c-generated C trips errors in modern Clang that GCC only warns about.
    get_target_property(CSPICE_TARGET_TYPE cspice TYPE)
    if(CSPICE_TARGET_TYPE STREQUAL "STATIC_LIBRARY")
        target_compile_options(cspice PRIVATE
                -Wno-implicit-function-declaration
                -Wno-int-conversion
                -Wno-incompatible-function-pointer-types
        )
    endif()
endif()

#add_library(stbi STATIC external/stbi/src/stb_image.c)
target_include_directories(accurate_solar_system PRIVATE external/stbi/include)

target_link_libraries(accurate_solar_system PRIVATE
        cglm
        #        stbi
        cspice
        soil2
)

target_compile_definitions(accurate_solar_system PRIVATE
        ASSETS_DIR="${ASSETS_DIR_VALUE}"
        KERNEL_DIR="${KERNEL_DIR_VALUE}"
        GLFW_INCLUDE_NONE
)

target_compile_options(accurate_solar_system PRIVATE
        $<$<C_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wall>
        $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wextra>
)