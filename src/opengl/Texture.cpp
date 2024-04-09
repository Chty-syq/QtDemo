//
// Created by syq on 24-4-9.
//

#include "Texture.hpp"

Texture Texture::FromPath(const QString &path) {
    Texture texture;
    texture.gl_texture = std::make_shared<QOpenGLTexture>(QImage(path));
    texture.path = path;
    return texture;
}

Texture Texture::FromColor(const QColor &color) {
    Texture texture;
    auto image = QImage(10, 10, QImage::Format_RGB32);
    image.fill(color);
    texture.gl_texture = std::make_shared<QOpenGLTexture>(image);
    return texture;
}
