#include <QCoreApplication>
#include <QtGui/QtGui>

#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <QGraphicsScene>
#include <QGraphicsBlurEffect>
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QApplication>

#include <QFileDialog>
#include <QDir>


QImage blurImage(QImage source, int blurRadius){
    if (source.isNull()) return QImage();
    QGraphicsScene scene;
    QGraphicsPixmapItem item;
    item.setPixmap(QPixmap::fromImage(source));

    auto *blur = new QGraphicsBlurEffect;
    blur->setBlurRadius(blurRadius);
    item.setGraphicsEffect(blur);

    scene.addItem(&item);

    QImage result(source.size(), QImage::Format_ARGB32);
    result.fill(Qt::transparent);

    QPainter painter(&result);
    scene.render(&painter);

    return result;
}

// void processSingleImage(QString sourceFile, QString destFile, int blurRadius){
//     auto blured = blurImage(QImage(sourceFile), blurRadius);
//     blured.save(destFile);
// }

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    QVBoxLayout *layout = new QVBoxLayout(&window);
    QLabel *imageLabel = new QLabel;
    QImage *image;
    QSlider *blurSlider = new QSlider(Qt::Horizontal);
    QPushButton *openFileButton = new QPushButton("Open");
    // QDir sourceImage;
    QString sourceImage;
    int blur;
    sourceImage = QDir(
                      QCoreApplication::applicationDirPath())
                      .filePath("images/default_image.png"
                                );

    image = new QImage(sourceImage);
    imageLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(imageLabel);
    layout->addWidget(blurSlider);
    layout->addWidget(openFileButton);

    blurSlider->setOrientation(Qt::Horizontal);
    blurSlider->setRange(0,50);

    imageLabel->setFixedSize(600, 600);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setScaledContents(false);

    imageLabel->setPixmap(QPixmap(sourceImage));
    // imageLabel->setPixmap(QPixmap(":/images/default_image.png"));

    QObject::connect(blurSlider, &QSlider::valueChanged, [&](int value){
        if(!image->isNull()){
            QImage blurred = blurImage(*image, value);
            imageLabel->setPixmap(QPixmap::fromImage(blurred)
                                  .scaled(600,600,
                                    Qt::KeepAspectRatio,
                                    Qt::SmoothTransformation));
        }
    });

    QObject::connect (openFileButton, &QPushButton::clicked, [&](){
        QString fileName = QFileDialog::getOpenFileName(
            &window,
            "Open Image",
            QDir::homePath(),
            "Images (*.png *.jpg *.jpeg *.bmp)");
        if(!fileName.isEmpty()){
            image->load(fileName);
            imageLabel->setPixmap(QPixmap::fromImage(*image)
                                      .scaled(600,600,
                                              Qt::KeepAspectRatio,
                                              Qt::SmoothTransformation));
            blurSlider->setValue(0);
        }
    });

    window.resize(600, 500);
    window.show();

    return app.exec();
}
