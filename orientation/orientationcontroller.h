#pragma once

#include <QObject>
#include <inkview.h>

/**
 * @brief The OrientationController class
 * Control orientation of application reading it from GSensor
 */
class OrientationController : public QObject {
    Q_OBJECT
    Q_PROPERTY(Orientation orientation READ orientation NOTIFY orientationChanged)
public:
    enum Orientation {
        Portrait = ROTATE0,
        Landscape = ROTATE90,
        InvertedLandscape = ROTATE270,
        InvertedPortrait = ROTATE180
    };
    Q_ENUM(Orientation)

    OrientationController(QObject* parent = nullptr);
    ~OrientationController();
    Orientation orientation() const { return m_orientation; }

    Q_INVOKABLE void rotateViewPortToOrientation(Orientation orientation);

signals:
    void orientationChanged(Orientation);

private:
    void setOrientation(Orientation v);

private:
    Orientation m_orientation;
    std::size_t m_ivHandle = 0;
};
