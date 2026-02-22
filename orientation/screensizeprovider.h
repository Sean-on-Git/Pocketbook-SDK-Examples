#pragma once

#include <QObject>

class ScreenSizeProvider : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int screenWidth READ screenWidth NOTIFY screenWidthChanged)
    Q_PROPERTY(int screenHeight READ screenHeight NOTIFY screenHeightChanged)

public:
    explicit ScreenSizeProvider(QObject *parent = nullptr);

    ~ScreenSizeProvider();

    int screenWidth() const { return m_screenWidth; }
    int screenHeight() const { return m_screenHeight; }

signals:
    void screenWidthChanged(int);
    void screenHeightChanged(int);

private:
    void setScreenWidth(int v);
    void setScreenHeight(int v);

private:
    int m_screenWidth;
    int m_screenHeight;
    std::size_t m_ivHandle = 0;
};
