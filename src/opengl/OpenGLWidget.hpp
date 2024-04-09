//
// Created by syq on 24-4-1.
//

#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLFramebufferObject>
#include <QMouseEvent>
#include <QTimer>
#include <memory>
#include <filesystem>
#include "Mesh.hpp"
#include "ArcballCamera.hpp"
#include "ToothManager.hpp"

namespace fs = std::filesystem;

QT_FORWARD_DECLARE_CLASS(QOpenGLShaderProgram)
QT_FORWARD_DECLARE_CLASS(QOpenGLContext)
QT_FORWARD_DECLARE_CLASS(QOpenGLFramebufferObject)
QT_FORWARD_DECLARE_CLASS(QOffscreenSurface)

class OpenGLWidget : public QOpenGLWidget, QOpenGLFunctions_3_3_Core {
Q_OBJECT

public:
    int sw, sh; //屏幕大小
    std::shared_ptr<ToothManager> tooth_manager;
    float ambient = 0.3f;
    float diffuse = 0.4f;
    float specular = 0.1f;
    float shininess = 24.0f;
    bool is_ortho = false;

    explicit OpenGLWidget(QWidget *parent);
    ~OpenGLWidget() override;
    std::shared_ptr<QOpenGLShaderProgram> LoadShader(const QString &vs, const QString &fs);
    QVector2D ConvertToNDC(QPoint pos) const;
    void LoadSubMesh(const std::shared_ptr<SubMesh>& mesh);
    void DrawMesh(const std::shared_ptr<Mesh>& mesh, QMatrix4x4 model);
    void DrawPlane();
    void AddMesh(const QString &path);
    void SetPoseDefault();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    bool mouse_click = false;

    std::shared_ptr<QOpenGLShaderProgram> graph_shader;
    std::shared_ptr<QOpenGLShaderProgram> plane_shader;

    std::shared_ptr<ArcballCamera> camera;
    QVector<QVector3D> light_pos;
    QVector<std::shared_ptr<Mesh>> meshes;
};
