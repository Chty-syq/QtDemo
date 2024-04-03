//
// Created by syq on 24-4-1.
//
#include "Mesh.hpp"

Mesh::Mesh(const QString &path) {
    if (!LoadModel(path))
        qDebug() << "Error load model from " << path;
}

bool Mesh::LoadModel(const QString &path) {
    Assimp::Importer importer;
    auto scene = importer.ReadFile(path.toStdString(), aiProcess_CalcTangentSpace |
                                                       aiProcess_Triangulate |
                                                       aiProcess_GenSmoothNormals |
                                                       aiProcess_FixInfacingNormals |
                                                       aiProcess_JoinIdenticalVertices |
                                                       aiProcess_PreTransformVertices |
                                                       aiProcess_FlipUVs |
                                                       aiProcess_OptimizeMeshes);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        qDebug() << importer.GetErrorString();
        return false;
    }
    directory = path.left(path.lastIndexOf('/')) + "/";
    qDebug() << "Mesh at " << directory;
    ProcessNode(scene->mRootNode, scene);
    return true;
}

void Mesh::ProcessNode(aiNode *node, const aiScene *scene) {
    for(int i = 0; i < node->mNumMeshes; ++i) {
        auto mesh = scene->mMeshes[node->mMeshes[i]];
        this->ProcessMesh(mesh, scene);
    }
    for(int i = 0; i < node->mNumChildren; ++i) {
        ProcessNode(node->mChildren[i], scene);
    }
}

void Mesh::ProcessMesh(aiMesh *mesh, const aiScene *scene) {
    auto submesh = std::make_shared<SubMesh>();
    for(int i = 0; i < mesh->mNumVertices; ++i) {
        auto vertex = Vertex();
        vertex.position = QVector3D(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
        vertex.normal = QVector3D(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        if (mesh->HasTextureCoords(0)) {
            vertex.tex_coords = QVector2D(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        }
        submesh->vertices.push_back(vertex);
    }
    for(int i = 0; i < mesh->mNumFaces; ++i) {
        auto face = mesh->mFaces[i];
        for(int k = 0; k < face.mNumIndices; ++k) {
            submesh->indices.push_back(face.mIndices[k]);
        }
    }
    if (mesh->mMaterialIndex > 0) {
        auto material = scene->mMaterials[mesh->mMaterialIndex];
        auto diffuse_maps = LoadTexture(material, aiTextureType_DIFFUSE);
        auto specular_maps = LoadTexture(material, aiTextureType_SPECULAR);
        submesh->textures << diffuse_maps << specular_maps;
    } else {
        Texture texture;
        auto image = QImage(10, 10, QImage::Format_RGB32);
        image.fill(Qt::gray);
        texture.gl_texture = std::make_shared<QOpenGLTexture>(image);
        submesh->textures << texture;
    }
    this->sub_meshes.push_back(submesh);
}

QVector<Texture> Mesh::LoadTexture(aiMaterial *material, aiTextureType type) {
    QVector<Texture> textures;
    for(unsigned int i = 0; i < material->GetTextureCount(type); ++i) {
        aiString str;
        material->GetTexture(type, i, &str);
        if (textures_loaded.contains(str.C_Str())) {
            textures.push_back(textures_loaded[str.C_Str()]);
        }
        else {
            Texture texture;
            texture.gl_texture = std::make_shared<QOpenGLTexture>(QImage(directory + str.C_Str()));
            texture.type = type;
            texture.path = str.C_Str();
            textures.push_back(texture);
            textures_loaded[texture.path] = texture;
        }
    }
    return textures;
}

SubMesh::SubMesh(): initialized(false) {
    this->vbo = QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    this->ebo = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
}
