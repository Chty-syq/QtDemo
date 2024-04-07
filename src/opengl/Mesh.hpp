//
// Created by syq on 24-4-1.
//

#pragma once

#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>
#include <QOpenGLTexture>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <memory>
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

struct Vertex {
    QVector3D position;
    QVector2D tex_coords;
    QVector3D normal;
};

struct Texture {
    std::shared_ptr<QOpenGLTexture> gl_texture;
    aiTextureType type;
    QString path;
};

class SubMesh {
public:
    bool initialized;
    QVector<Vertex> vertices;
    QVector<GLuint> indices;
    QVector<Texture> textures;
    QOpenGLVertexArrayObject vao;
    QOpenGLBuffer vbo, ebo;
    SubMesh();
    ~SubMesh() = default;
};

class Mesh {
public:
    QString directory;
    QVector<std::shared_ptr<SubMesh>> sub_meshes;
    QMap<QString, Texture> textures_loaded;

    explicit Mesh(const QString &path);
    ~Mesh() = default;
    bool LoadModel(const QString &path);
    void ProcessNode(aiNode *node, const aiScene *scene);
    void ProcessMesh(aiMesh *mesh, const aiScene *scene);
    QVector<Texture> LoadTexture(aiMaterial* material, aiTextureType type);
};




