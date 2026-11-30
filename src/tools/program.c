#include "program.h"

#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

static GLuint CreateShader(const char* path, GLenum type) {
    GLuint shader = glCreateShader(type);
    if (!shader) {
        fprintf(stderr, "Failed to create shader: %s\n", path);
        return 0;
    }

    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "Failed to open shader file: %s\n", path);
        glDeleteShader(shader);
        return 0;
    }

    size_t capacity = 4096;
    size_t length = 0;
    char* buffer = malloc(capacity);

    if (!buffer) {
        fprintf(stderr, "Failed to allocate shader buffer\n");
        fclose(file);
        glDeleteShader(shader);
        return 0;
    }

    while (!feof(file)) {
        if (length == capacity - 1) {
            capacity *= 2;

            char* temp = realloc(buffer, capacity);
            if (!temp) {
                fprintf(stderr, "Failed to resize shader buffer\n");
                free(buffer);
                fclose(file);
                glDeleteShader(shader);
                return 0;
            }

            buffer = temp;
        }

        length += fread(buffer + length, 1, capacity - length - 1, file);

        if (ferror(file)) {
            fprintf(stderr, "Failed to read shader file: %s\n", path);
            free(buffer);
            fclose(file);
            glDeleteShader(shader);
            return 0;
        }
    }

    fclose(file);
    buffer[length] = '\0';

    const GLchar* contents = buffer;

#ifdef __EMSCRIPTEN__
    #define GLSL_HEADER "#version 300 es\nprecision highp float;\nprecision highp int;\n"
#else
    #define GLSL_HEADER "#version 330 core\n"
#endif

    const char* srcs[2] = { GLSL_HEADER, contents };
    glShaderSource(shader, 2, srcs, nullptr);
    glCompileShader(shader);

    free(buffer);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint log_size = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_size);

        if (log_size > 1) {
            char* log = malloc((size_t) log_size);

            if (log) {
                glGetShaderInfoLog(shader, log_size, nullptr, log);
                fprintf(stderr, "Failed to compile shader %s:\n%s\n", path, log);
                free(log);
            }
        }

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint CreateProgram(const char* vert_path, const char* frag_path) {
    GLuint vert = CreateShader(vert_path, GL_VERTEX_SHADER);
    if (!vert) return 0;

    GLuint frag = CreateShader(frag_path, GL_FRAGMENT_SHADER);
    if (!frag) {
        glDeleteShader(vert);
        return 0;
    }

    GLuint program = glCreateProgram();
    if (!program) {
        fprintf(stderr, "Failed to create shader program\n");
        glDeleteShader(vert);
        glDeleteShader(frag);
        return 0;
    }

    glAttachShader(program, vert);
    glAttachShader(program, frag);

    glLinkProgram(program);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        GLint log_size = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_size);

        if (log_size > 1) {
            char* log = malloc((size_t) log_size);

            if (log) {
                glGetProgramInfoLog(program, log_size, nullptr, log);
                fprintf(stderr, "Failed to link program:\n%s\n", log);
                free(log);
            }
        }

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vert);
    glDeleteShader(frag);

    return program;
}
