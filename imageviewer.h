#ifndef IMAGEVIEWER_H
#define IMAGEVIEWER_H

#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class ImageViewer : public QWidget
{
    Q_OBJECT

public:
    explicit ImageViewer(QWidget *parent = nullptr);
    void showImageFromUrl(const QUrl &url);

private slots:
    void onImageDownloaded(QNetworkReply *reply);
    void closeViewer();

private:
    QLabel *imageLabel;
    QPushButton *closeButton;
    QVBoxLayout *layout;

    QNetworkAccessManager *manager;

    void resizeEvent(QResizeEvent *event) override;
protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif
