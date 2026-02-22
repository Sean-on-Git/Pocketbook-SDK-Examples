#include "paintercontroller.h"

#include <common_utilities/einkinterface.h>
#include <QDebug>
#include <QTimer>
#include <QGuiApplication>
#include <math.h>
#include <inkplatform.h>

using namespace pocketbook::graphics;

PainterController::PainterController(QObject *parent)
    : QObject(parent)
{}

PainterController::~PainterController()
{
    using pocketbook::utilities::einkPlatform;
    stop();
}

void PainterController::start()
{
    if (m_ivHandle == 0) {
        m_ivHandle = pocketbook::utilities::einkPlatform()->addHandlerForInkvewEvents(
            [this](int eventType, int x, int y) {
                switch (eventType) {
                case EVT_POINTERDOWN:
                    processPointerDown(x, y);
                    break;
                case EVT_POINTERMOVE:
                    processPointerMove(x, y);
                    break;
                case EVT_POINTERUP:
                    processPointerUp(x, y);
                    break;
                }
            });
    }
}

void PainterController::stop()
{
    if (m_ivHandle) {
        pocketbook::utilities::einkPlatform()->removeHandlerForInkvewEvents(m_ivHandle);
        m_ivHandle = 0;
    }
}

void PainterController::close()
{
    QCoreApplication::quit();
}

void PainterController::clear()
{
    QPainter painter;
    icanvas *fb = GetCanvas();
    QImage image;
    if (HWC_EINK_COLOUR)
        image = QImage(fb->addr, fb->width, fb->height, fb->scanline, QImage::Format_RGB888);
    else
        image = QImage(fb->addr, fb->width, fb->height, fb->scanline, QImage::Format_Grayscale8);
    painter.begin(&image);
    QPainter::CompositionMode mode = painter.compositionMode();
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(0, m_topOffset, width(), height(), QColor("white"));
    painter.setCompositionMode(mode);
    painter.end();
    FullUpdate();
}

bool PainterController::enableSpline()
{
    return m_enableCubicSpline;
}

int PainterController::width()
{
    return m_width;
}

int PainterController::height()
{
    return m_height;
}

int PainterController::topOffset()
{
    return m_topOffset;
}

void PainterController::setWidth(int value)
{
    m_width = value;
}

void PainterController::setHeight(int value)
{
    m_height = value;
}

void PainterController::setTopOffset(int value)
{
    m_topOffset = value;
}

void PainterController::setEnableSpline(bool value)
{
    m_enableCubicSpline = value;
    emit enableSplineChanged();
}

void PainterController::processPointerDown(int x, int y)
{
    m_points.clear();
    m_points.push_back(PointD(x, y));
    m_path.pathBegin(PointD(x, y));
}

void PainterController::processPointerMove(int x, int y)
{
    if (!m_points.empty()) {
        m_points.push_back(PointD(x, y));
        if (movePathTo(m_points.size() - 3, false)) {
            DrawAndUpdate();
        }
    }
}

void PainterController::processPointerUp(int x, int y)
{
    if (!m_points.empty()) {
        m_points.push_back(PointD(x, y));
        movePathTo(m_points.size() - 2, false);
        movePathTo(m_points.size() - 1, true);
        m_path.pathEnd(PointD(x, y));
        DrawAndUpdate();
    }
}

bool PainterController::movePathTo(int pointNum, bool is_last)
{
    if (pointNum < 1) return false;

    auto calcDistance = [](PointD &cur, PointD &prev) {
        return std::sqrt(std::pow(cur.x - prev.x, 2) + std::pow(cur.y - prev.y, 2));
    };

    if (enableSpline()) {
        double distance = calcDistance(m_points[pointNum], m_points[pointNum - 1]);
        if (distance > 5) {
            CubicSpline x_spline, y_spline;
            int index = 0;
            std::tie(x_spline, y_spline, index) = getSpline(pointNum - 1, 5);
            double ddt = 3.0 / distance;
            for (double dt = 0; dt < 1; dt += ddt) {
                PointD p = CubicSplines::calculatePoint(x_spline, y_spline, dt);
                m_path.pathMove(p);
            }
        }
    }
    if (is_last) {
        m_path.pathEnd(m_points[pointNum]);
        return true;
    }
    return m_path.pathMove(m_points[pointNum]);
}

std::tuple<CubicSpline, CubicSpline, int> PainterController::getSpline(int no, int hist)
{
    int possible_splines_no = int(m_points.size()) - 1;
    int start_index = no >= hist ? no - hist : 0;
    int end_index = no + hist > possible_splines_no ? possible_splines_no : no + hist;
    std::vector<PointD> input_points;
    for(auto it = m_points.begin() + start_index; it <= m_points.begin() + end_index; ++it) {
        input_points.push_back(PointD(it->x, it->y));
    }
    std::pair<std::vector<CubicSpline>, std::vector<CubicSpline>> splines = CubicSplines::calculateXYSplines(input_points);
    int index = no - start_index;
    return std::make_tuple(splines.first[index], splines.second[index], index);

}

void PainterController::DrawAndUpdate()
{
    QPainter painter;
    icanvas *fb = GetCanvas();
    QImage image;
    if (HWC_EINK_COLOUR)
        image = QImage(fb->addr, fb->width, fb->height, fb->scanline, QImage::Format_RGB888);
    else
        image = QImage(fb->addr, fb->width, fb->height, fb->scanline, QImage::Format_Grayscale8);
    painter.begin(&image);

    QRect rect;

    m_path.drawChanged(&painter, m_changingIndex);
    painter.end();
    size_t newIndex = -1;
    rect = m_path.getChangedRect(m_changingIndex, &newIndex);
    m_changingIndex = newIndex;

    if (!rect.isEmpty())
    {
        int minx = rect.left();
        int maxx = rect.right();
        int miny = rect.top();
        int maxy = rect.bottom();
        minx &= ~7;
        miny &= ~7;
        maxx |= 7;
        maxy |= 7;
        if (maxx > ScreenWidth() - 1)
            maxx = ScreenWidth() - 1;
        if (maxy > ScreenHeight() - 1)
            maxy = ScreenHeight() - 1;
        if (device_ID() == DEVICE_743c)
            DynamicUpdateBW(minx, miny, maxx - minx + 1, maxy - miny + 1);
        else
            PartialUpdateBW(minx, miny, maxx - minx + 1, maxy - miny + 1);
    }
}
