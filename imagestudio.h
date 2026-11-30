#ifndef IMAGESTUDIO_H
#define IMAGESTUDIO_H

#include <QMainWindow>
#include <QAction>
#include <QLabel>
#include <QImage>
#include <QResizeEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class imagestudio;
}
QT_END_NAMESPACE

class imagestudio : public QMainWindow
{
    Q_OBJECT

public:
    imagestudio(QWidget *parent = nullptr);
    ~imagestudio();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void showOpenFile();

private:
    Ui::imagestudio *ui;
    QAction *actionOpen;
    QAction *actionExit;
    QLabel *imageLabel;
    QImage currentImage;

    void loadFile(const QString &fileName);
    void updateImageDisplay();
};

#endif // IMAGESTUDIO_H