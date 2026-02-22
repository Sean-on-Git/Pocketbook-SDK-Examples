#ifndef PBRESOURCEIMAGEPROVIDER_H
#define PBRESOURCEIMAGEPROVIDER_H

#include <QQuickImageProvider>

namespace pocketbook {
namespace utilities {

    class IImageProvider {
    public:
        virtual QImage requestImage(const QString &id, QSize *size, const QSize& requestedSize) = 0;
    };

    class ResourceImageProvider:public QQuickImageProvider
    {
    public:
        ResourceImageProvider(bool invert = false);
        ResourceImageProvider(IImageProvider *provider);
        QImage requestImage(const QString &id, QSize *size, const QSize& requestedSize) override;

    private:
        IImageProvider *provider_ = nullptr;
        ushort xor_value_ = 0;
    };

}} // namespace

#endif // PBRESOURCEIMAGEPROVIDER_H
