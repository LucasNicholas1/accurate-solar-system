#include "program.h"

#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

static GLuint CreateShader(const char* path, GLint type) {
    if (!path) {
        fprintf(stderr, "Shader path cannot be null\n");
        return 0;
    }

    GLuint shader = glCreateShader(type);
    if (shader == 0) {
        fprintf(stderr, "Failed to create shader: %s\n", path);
        return 0;
    }

    FILE* file = fopen(path, "r");
    if (!file) {
        fprintf(stderr, "Failed to open shader file: %s\n", path);
        glDeleteShader(shader);
        return 0;
    }

    if (fseek(file, 0L, SEEK_END) != 0) {
        fprintf(stderr, "Failed to seek shader file: %s\n", path);
        fclose(file);
        glDeleteShader(shader);
        return 0;
    }

    long size = ftell(file);

    if (size < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Failed to determine shader size: %s\n", path);
        fclose(file);
        glDeleteShader(shader);
        return 0;
    }

    char* buffer = malloc((size_t) size + 1);
    if (!buffer) {
        fprintf(stderr, "Failed to allocate shader buffer: %s\n", path);
        fclose(file);
        glDeleteShader(shader);
        return 0;
    }

    size_t read_bytes = fread(buffer, 1, size, file);
    if (ferror(file)) {
        fprintf(stderr, "Failed to read shader file: %s\n", path);
        free(buffer);
        fclose(file);
        glDeleteShader(shader);
        return 0;
    }

    fclose(file);
    buffer[read_bytes] = '\0';

    const GLchar* source = buffer;

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success != GL_TRUE) {
        GLint log_size = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_size);

        if (log_size > 0) {
            char* log = malloc((size_t) log_size);

            if (log) {
                glGetShaderInfoLog(shader, log_size, nullptr, log);
                fprintf(stderr, "Failed to compile shader %s:\n", path);
                fprintf(stderr, "%s\n", log);
                free(log);
            }
        }

        free(buffer);
        glDeleteShader(shader);
        return 0;
    }

    free(buffer);
    return shader;
}

GLuint CreateProgram(const char* vert_path, const char* frag_path) {
    GLuint vert = CreateShader(vert_path, GL_VERTEX_SHADER);
    if (!vert) return 0;

    GLuint frag = CreateShader(frag_path, GL_FRAGMENT_SHADER);
    if (!frag) return 0;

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
    if (success != GL_TRUE) {
        GLint log_size = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_size);

        if (log_size > 0) {
            char* log = malloc((size_t) log_size);

            if (log) {
                glGetProgramInfoLog(program, log_size, nullptr, log);
                fprintf(stderr, "Failed to link program:\n");
                fprintf(stderr, "%s\n", log);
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