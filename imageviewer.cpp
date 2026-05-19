#include "ImageViewer.h"
#include "qcoreevent.h"
#include <QPixmap>

ImageViewer::ImageViewer(QWidget *parent)
    : QWidget(parent),
    imageLabel(new QLabel(this)),
    closeButton(new QPushButton("✕", this)),
    layout(new QVBoxLayout(this)),
    manager(new QNetworkAccessManager(this))
{

    if (parent)
        setGeometry(parent->rect());

    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("background-color: rgba(0, 0, 0, 180);");


    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);


    layout->setContentsMargins(20, 20, 20, 20);
    layout->addWidget(imageLabel, 1, Qt::AlignCenter);


    closeButton->setFixedSize(40, 40);
    closeButton->setCursor(Qt::PointingHandCursor);

    closeButton->setStyleSheet(R"(
        QPushButton {
            background-color: #E74C3C;
            color: white;
            font-size: 20px;
            font-weight: bold;
            border-radius: 20px;
        }
        QPushButton:hover {
            background-color: #FF5A4E;
        }
        QPushButton:pressed {
            background-color: #C0392B;
        }
    )");


    closeButton->setParent(this);
    closeButton->move(width() - 60, 20);

    connect(closeButton, &QPushButton::clicked,
            this, &ImageViewer::closeViewer);

    connect(manager, &QNetworkAccessManager::finished,
            this, &ImageViewer::onImageDownloaded);

    if (parent) {
        parent->installEventFilter(this);
        setGeometry(parent->rect());
    }
}

bool ImageViewer::eventFilter(QObject *obj, QEvent *event)
{

    if (obj == parent() && event->type() == QEvent::Resize) {
        setGeometry(parentWidget()->rect());
    }
    return QWidget::eventFilter(obj, event);
}

void ImageViewer::showImageFromUrl(const QUrl &url)
{
    manager->get(QNetworkRequest(url));
    show();
    raise();
}

void ImageViewer::onImageDownloaded(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        imageLabel->setText("Błąd ładowania obrazu");
        reply->deleteLater();
        return;
    }

    QPixmap pixmap;
    pixmap.loadFromData(reply->readAll());

    imageLabel->setPixmap(
        pixmap.scaled(size() * 0.9,
                      Qt::KeepAspectRatio,
                      Qt::SmoothTransformation)
        );

    reply->deleteLater();
}

void ImageViewer::closeViewer()
{
    hide();
}

void ImageViewer::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);


    closeButton->move(width() - 60, 20);








}
