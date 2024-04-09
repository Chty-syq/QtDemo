//
// Created by syq on 24-4-9.
//

#pragma once
#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>
#include <QOpenGLTexture>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <memory>

struct Texture {
    std::shared_ptr<QOpenGLTexture> gl_texture;
    QString path;

    static Texture FromPath(const QString &path);
    static Texture FromColor(const QColor &color);
};
