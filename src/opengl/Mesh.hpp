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
#include <iostream>
#include <fstream>
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"
#include "igl/readSTL.h"
#include "Texture.hpp"
#include "collision/sdf_winding_number.hpp"

struct Vertex {
    QVector3D position;
    QVector2D tex_coords;
    QVector3D normal;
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
    void SetColor(const QColor &color);
};

class Mesh {
public:
    QString directory;
    QVector<std::shared_ptr<SubMesh>> sub_meshes;
    QMap<QString, Texture> textures_loaded;

    Eigen::MatrixXd vertices;
    Eigen::MatrixXi faces;
    Eigen::MatrixXd normals;

    explicit Mesh(const QString &path);
    ~Mesh();
    bool LoadModel(const QString &path);
    void SetColor(const QColor &color);

private:
    void ProcessNode(aiNode *node, const aiScene *scene);
    void ProcessMesh(aiMesh *mesh, const aiScene *scene);
    QVector<Texture> LoadTexture(aiMaterial* material, aiTextureType type);
};




