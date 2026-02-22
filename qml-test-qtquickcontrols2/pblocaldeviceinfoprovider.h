#ifndef PBLOCALDEVICEINFOPROVIDER_H
#define PBLOCALDEVICEINFOPROVIDER_H

#include <QObject>

namespace pocketbook {
namespace utilities {

    class LocalDeviceInfoProvider : public QObject
    {
        Q_OBJECT
        Q_PROPERTY(int screenWidth READ screenWidth NOTIFY screenWidthChanged)
        Q_PROPERTY(int screenHeight READ screenHeight NOTIFY screenHeightChanged)
        Q_PROPERTY(int panelHeight READ panelHeight NOTIFY panelHeightChanged)
    public:
        static LocalDeviceInfoProvider &Instance();
        ~LocalDeviceInfoProvider();

        int screenWidth() const;
        int screenHeight() const;
        int panelHeight() const;

    signals:
        void screenWidthChanged();
        void screenHeightChanged();
        void panelHeightChanged();

    public slots:
        int getDpi();
        double getScaleFactor();
        int getScreenWidth();
        int getScreenHeight();
        int getPanelHeight();
        void enterA2onFlick(int x, int y, int w, int h);
        void enterA2onPinch(int x, int y, int w, int h);
        void enterA2forRegion(int x, int y, int w, int h);
        void exitA2();
        bool isInA2();

    private:
        LocalDeviceInfoProvider();

        int dpi_ = -1;
        double scale_factor_ = -1;
    };

}} // namespace

#endif // PBLOCALDEVICEINFOPROVIDER_H
