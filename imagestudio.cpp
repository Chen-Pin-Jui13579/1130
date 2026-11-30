#include "imagestudio.h"
#include "ui_imagestudio.h"

#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QStatusBar>
#include <QStyle>
#include <QKeySequence>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>

imagestudio::imagestudio(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::imagestudio)
{
    ui->setupUi(this);
    setWindowTitle("Image Studio");
    resize(800, 600);

    // 1. 建立共用的 QAction (F02, F03)
    actionOpen = new QAction("開啟影像 (&Open)", this);
    actionOpen->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    actionOpen->setShortcut(QKeySequence("Ctrl+O"));

    actionExit = new QAction("結束 (&Exit)", this);
    actionExit->setIcon(style()->standardIcon(QStyle::SP_DialogCloseButton));
    actionExit->setShortcut(QKeySequence("Ctrl+Q"));

    // 2. 建立檔案選單 File (F02)
    QMenu *fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction(actionOpen);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);

    // 3. 建立工具列 ToolBar，與選單共用同一個 QAction (F03)
    QToolBar *mainToolBar = addToolBar("Main ToolBar");
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    mainToolBar->addAction(actionOpen);

    // 4. 建立中央空白影像顯示區 (F01)
    imageLabel = new QLabel("尚未載入影像", this);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel->setStyleSheet("background-color: #1e1e1e; color: #888888; font-size: 18px;");
    setCentralWidget(imageLabel);

    statusBar()->showMessage("Ready");

    // 5. 連接訊號與槽
    connect(actionOpen, &QAction::triggered, this, &imagestudio::showOpenFile);
    connect(actionExit, &QAction::triggered, this, &QWidget::close);
}

imagestudio::~imagestudio()
{
    delete ui;
}

void imagestudio::showOpenFile()
{
    // 篩選 PNG / JPG / BMP 格式 (F04)
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "開啟影像",
        "",
        "Images (*.png *.jpg *.jpeg *.bmp)"
        );

    // 按取消時維持原畫面與狀態列不變 (F05, T03)
    if (fileName.isEmpty()) {
        return;
    }

    loadFile(fileName);
}

void imagestudio::loadFile(const QString &fileName)
{
    QImage tempImage;
    // 無效檔案安全處理，不覆蓋原本已顯示的圖片 (F05, T04)
    if (!tempImage.load(fileName)) {
        statusBar()->showMessage("錯誤：無效的影像檔案，載入失敗");
        QMessageBox::warning(this, "載入失敗", "無法讀取該檔案，格式不支援或檔案已損壞！");
        return;
    }

    // 更新為新圖片並等比例顯示 (F04, T02, T06)
    currentImage = tempImage;
    updateImageDisplay();
    statusBar()->showMessage(QString("%1 (%2 x %3 px)")
                                 .arg(fileName)
                                 .arg(currentImage.width())
                                 .arg(currentImage.height()));
}

void imagestudio::updateImageDisplay()
{
    if (currentImage.isNull()) {
        return;
    }

    QPixmap pix = QPixmap::fromImage(currentImage);
    imageLabel->setPixmap(pix.scaled(
        imageLabel->size(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        ));
}

void imagestudio::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateImageDisplay();
}