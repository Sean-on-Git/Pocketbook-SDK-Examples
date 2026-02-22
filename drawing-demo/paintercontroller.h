#pragma once

#include <QObject>
#include <inkview.h>
#include <vector>
#include <common_utilities/cubic_splines.h>
#include "path.h"

class PainterController : public QObject {
    Q_OBJECT

    Q_PROPERTY(int width READ width WRITE setWidth NOTIFY widthChanged)
    Q_PROPERTY(int height READ height WRITE setHeight NOTIFY heightChanged)
    Q_PROPERTY(int topOffset READ topOffset WRITE setTopOffset NOTIFY topOffsetChanged)

    Q_PROPERTY(bool enableSpline READ enableSpline WRITE setEnableSpline NOTIFY enableSplineChanged)
public:
    PainterController(QObject* parent = nullptr);
    ~PainterController();

public slots:
    void start();
    void stop();
    void close();
    void clear();
    bool enableSpline();

    int width();
    int height();
    int topOffset();

signals:
    void widthChanged();
    void heightChanged();
    void topOffsetChanged();
    void enableSplineChanged();

private:
    void setWidth(int value);
    void setHeight(int value);
    void setTopOffset(int value);
    void setEnableSpline(bool value);

    void processPointerDown(int x, int y);
    void processPointerMove(int x, int y);
    void processPointerUp(int x, int y);

    bool movePathTo(int point_num, bool is_last);
    std::tuple<pocketbook::graphics::CubicSpline,
                pocketbook::graphics::CubicSpline, int> getSpline(int no, int hist);

    void DrawAndUpdate();

    std::size_t m_ivHandle = 0;
    int m_width;
    int m_height;
    int m_topOffset;
    bool m_enableCubicSpline = true;

    std::vector<pocketbook::graphics::PointD> m_points;
    Path m_path;
    size_t m_changingIndex = 0;
};
