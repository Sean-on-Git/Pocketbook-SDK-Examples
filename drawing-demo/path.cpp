#include "path.h"
#include <QPainterPath> 

using namespace pocketbook::graphics;

void Path::pathBegin(const PointD &point)
{
    m_points.clear();
    m_points.push_back(point);
}

bool Path::pathMove(const PointD &point)
{
    assert(m_points.size() != 0);
    size_t path_index = m_points.size() - 1;
    const PointD &prevPoint = m_points[path_index];
    if (prevPoint.x != point.x || prevPoint.y != point.y) {
        m_points.push_back(point);
        return true;
    }
    return false;
}

void Path::pathEnd(const PointD &point)
{
    assert(m_points.size() != 0);
    m_points.push_back(point);
}

void Path::drawChanged(QPainter *painter, size_t index)
{
    size_t size = m_points.size();
    if (size == 0 || index >= size - 1) {
        return;
    }

    QPainter::CompositionMode mode = painter->compositionMode();
    painter->setCompositionMode(QPainter::CompositionMode_SourceIn);

    QPen pen;
    pen.setStyle(Qt::SolidLine);
    QPainterPath path;
    pen.setWidth(m_thickness);
    pen.setColor(QColor("black"));
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    path.moveTo(m_points[index].x, m_points[index].y);

    for (size_t i = index + 1; i < size; i++) {
        path.lineTo(m_points[i].x, m_points[i].y);
    }
    painter->drawPath(path);
    painter->setCompositionMode(mode);
}

QRect Path::getChangedRect(size_t index, size_t *newIndex)
{
    *newIndex = 0;
    if (m_points.size() == 0)
        return QRect();
    size_t size = m_points.size();
    *newIndex = size - 1;
    if (size == 0 || index >= size - 1)
        return QRect();
    QRect rect(m_points[index].x - m_thickness / 2, m_points[index].y - m_thickness / 2, m_thickness, m_thickness);
    for (size_t i = index; i < size; i++)
        rect |= QRect(m_points[i].x - m_thickness / 2, m_points[i].y - m_thickness / 2, m_thickness, m_thickness);

    return rect;
}
