//
// Created by syq on 24-4-1.
//

#include "OpenGLWidget.hpp"

OpenGLWidget::OpenGLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    this->camera = std::make_shared<ArcballCamera>(QVector3D(0.0f, 0.0f, -70.0f), 5.0f);
    this->tooth_manager = std::make_shared<ToothManager>();

    QSurfaceFormat format;  //抗锯齿
    format.setSamples(4);
    this->setFormat(format);

    setFocusPolicy(Qt::StrongFocus);
}

OpenGLWidget::~OpenGLWidget() {
    makeCurrent();
    meshes.clear();
    doneCurrent();
};

void OpenGLWidget::initializeGL() {
    initializeOpenGLFunctions();
    glEnable(GL_MULTISAMPLE);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glClearColor(0.25, 0.25, 0.25, 1);

    graph_shader = LoadShader(":/shaders/graph_vs.glsl", ":/shaders/graph_fs.glsl");
    plane_shader = LoadShader(":/shaders/grid_vs.glsl", ":/shaders/grid_fs.glsl");

    light_pos = { QVector3D(0, 50, 0), QVector3D(0, -50, 0), QVector3D(-50, 0, 0) };
}

void OpenGLWidget::resizeGL(int w, int h) {
    sw = w;
    sh = h;
    this->camera->UpdateProjection(w, h);
}


void OpenGLWidget::paintGL() {
    glDisable(GL_DEPTH_TEST);
    DrawPlane();
    glEnable(GL_DEPTH_TEST);
    for(const auto &[tid, tooth]: tooth_manager->tooth_dict) {
        DrawMesh(tooth->mesh, tooth->transform);
    }
}

void OpenGLWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        this->camera->SetMouseStart(ConvertToNDC(event->pos()));
        this->mouse_click = true;
    }
}

void OpenGLWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        this->camera->Update();
        this->mouse_click = false;
    }
}

void OpenGLWidget::mouseMoveEvent(QMouseEvent *event) {
    if (mouse_click) {
        camera->SetMouseCur(ConvertToNDC(event->pos()));
        camera->Rotate();
        update();
    }
}

void OpenGLWidget::wheelEvent(QWheelEvent *event) {
    camera->zoom -= (float)event->angleDelta().y() * 0.01f;
    camera->zoom = std::min(std::max(camera->zoom, 1.0f), 160.0f);  //限制范围
    this->camera->UpdateProjection(sw, sh);
    this->update();
}

void OpenGLWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Space) this->tooth_manager->pause = !this->tooth_manager->pause;
}


std::shared_ptr<QOpenGLShaderProgram> OpenGLWidget::LoadShader(const QString &vs, const QString &fs) {
    auto program = std::make_shared<QOpenGLShaderProgram>();
    if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, vs))   qDebug() << "Error loading vertex shader";
    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, fs)) qDebug() << "Error loading fragment shader";
    if (!program->link()) qDebug() << "Error linking shader";
    if (!program->bind()) qDebug() << "Error binding shader";
    program->release();
    return program;
}

void OpenGLWidget::LoadSubMesh(const std::shared_ptr<SubMesh>& mesh) {
    graph_shader->bind();
    mesh->vao.create();
    QOpenGLVertexArrayObject::Binder binder(&mesh->vao);

    mesh->vbo.create();
    mesh->vbo.setUsagePattern(QOpenGLBuffer::StaticDraw);
    mesh->vbo.bind();
    mesh->vbo.allocate(mesh->vertices.constData(), mesh->vertices.size() * sizeof(Vertex));

    mesh->ebo.create();
    mesh->ebo.setUsagePattern(QOpenGLBuffer::StaticDraw);
    mesh->ebo.bind();
    mesh->ebo.allocate(mesh->indices.constData(), mesh->indices.size() * sizeof(GLuint));

    graph_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(Vertex));
    graph_shader->enableAttributeArray(0);
    graph_shader->setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, tex_coords), 2, sizeof(Vertex));
    graph_shader->enableAttributeArray(1);
    graph_shader->setAttributeBuffer(2, GL_FLOAT, offsetof(Vertex, normal), 3, sizeof(Vertex));
    graph_shader->enableAttributeArray(2);
    mesh->initialized = true;
}

void OpenGLWidget::DrawMesh(const std::shared_ptr<Mesh>& mesh, QMatrix4x4 model) {
    graph_shader->bind();
    graph_shader->setUniformValue("projection", camera->projection);
    graph_shader->setUniformValue("view", camera->view);
    graph_shader->setUniformValue("model", model);
    graph_shader->setUniformValue("fTexture", 0);
//    program->setUniformValue("fLightPos[0]", QVector3D(0, 0, 50));
//    program->setUniformValue("fLightPos[1]", QVector3D(0, 0, -50));
    graph_shader->setUniformValue("fLightPos[0]", QVector3D(0, 0, 0));
    graph_shader->setUniformValue("fLightPos[1]", camera->position);
//    graph_shader->setUniformValue("fLightPos[0]", QVector3D(-100, -100, 0));
//    program->setUniformValue("fLightPos[1]", QVector3D(-50, 0, 0));
    graph_shader->setUniformValue("fViewPos", camera->position);
    graph_shader->setUniformValue("blinn", true);
    graph_shader->setUniformValue("material.mAmbient", QVector3D(1.0f, 1.0f, 1.0f) * ambient);
    graph_shader->setUniformValue("material.mDiffuse", QVector3D(1.0f, 1.0f, 1.0f) * diffuse);
    graph_shader->setUniformValue("material.mSpecular", QVector3D(1.0f, 1.0f, 1.0f) * specular);
    graph_shader->setUniformValue("material.mShininess", shininess);
    for (const auto &submesh: mesh->sub_meshes) {
        if (!submesh->initialized) this->LoadSubMesh(submesh);
        for (int i = 0; i < submesh->textures.size(); ++i) {
            auto texture = submesh->textures[i];
            if (texture.gl_texture != nullptr && texture.gl_texture->isCreated()) {
                glActiveTexture(GL_TEXTURE0 + i);
                texture.gl_texture->bind();
            }
        }
        QOpenGLVertexArrayObject::Binder binder(&submesh->vao);
        if(submesh->indices.empty())  glDrawArrays(GL_TRIANGLES, 0, submesh->vertices.size());
        else glDrawElements(GL_TRIANGLES, submesh->indices.size(), GL_UNSIGNED_INT, nullptr);
        for (auto & texture : submesh->textures) if(texture.gl_texture != nullptr && texture.gl_texture->isCreated()) {
            texture.gl_texture->release();
        }
    }
    graph_shader->release();
}

QVector2D OpenGLWidget::ConvertToNDC(QPoint pos) const {
    int half_w = sw >> 1;
    int half_h = sh >> 1;
    float x = (float)(pos.x() - half_w) / (float)half_w;
    float y = (float)(half_h - pos.y()) / (float)half_h;
    return {x, y};
}

void OpenGLWidget::SetPoseDefault() {
    camera->Reset();
    update();
}

void OpenGLWidget::AddMesh(const QString &path) {
    auto mesh = std::make_shared<Mesh>(path);
    this->meshes.append(mesh);
}

void OpenGLWidget::DrawPlane() {
    plane_shader->bind();
    plane_shader->setUniformValue("projection", camera->projection);
    plane_shader->setUniformValue("view", camera->view);
    plane_shader->setUniformValue("zNear", camera->near);
    plane_shader->setUniformValue("zFar", camera->far);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    plane_shader->release();
}
