#pragma once

#include <common_utilities/cubic_splines.h>
#include <QPainter>


class Path
{
public:
    Path() = default;

    void pathBegin(const pocketbook::graphics::PointD &point);
    bool pathMove(const pocketbook::graphics::PointD &point);
    void pathEnd(const pocketbook::graphics::PointD &point);

    void drawChanged(QPainter *painter, size_t index);
    QRect getChangedRect(size_t index, size_t *newIndex);

private:
    std::vector<pocketbook::graphics::PointD> m_points;
    int m_thickness = 5;
};
