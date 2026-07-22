#include "mainwindow.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QCloseEvent>
#include <QColorDialog>
#include <QFileDialog>
#include <QImageWriter>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSpinBox>
#include <QStandardPaths>
#include <QStatusBar>
#include <QToolBar>

#ifndef QT_NO_PRINTER
#include <QPrintDialog>
#include <QPrinter>
#include <QPainter>
#endif

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_canvas = new PaintCanvas(this);
    setCentralWidget(m_canvas);

    createActions();
    createMenus();
    createToolBars();

    connect(m_canvas, &PaintCanvas::modifiedChanged, this, &MainWindow::updateWindowTitle);
    connect(m_canvas, &PaintCanvas::undoAvailable, m_undoAct, &QAction::setEnabled);
    connect(m_canvas, &PaintCanvas::redoAvailable, m_redoAct, &QAction::setEnabled);
    connect(m_canvas, &PaintCanvas::colorChanged, this, &MainWindow::updateColorSwatch);

    m_undoAct->setEnabled(false);
    m_redoAct->setEnabled(false);

    setWindowTitle(QStringLiteral("Untitled - Qt Paint"));
    resize(1000, 700);
    statusBar()->showMessage(tr("Ready"), 3000);
}

// ---------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------

void MainWindow::createActions()
{
    // --- File actions ---
    m_newAct = new QAction(tr("&New"), this);
    m_newAct->setShortcut(QKeySequence::New);
    m_newAct->setStatusTip(tr("Clear the canvas and start a new drawing"));
    connect(m_newAct, &QAction::triggered, this, &MainWindow::newFile);

    m_openAct = new QAction(tr("&Open..."), this);
    m_openAct->setShortcut(QKeySequence::Open);
    m_openAct->setStatusTip(tr("Open an existing image"));
    connect(m_openAct, &QAction::triggered, this, &MainWindow::openFile);

    m_saveAct = new QAction(tr("&Save"), this);
    m_saveAct->setShortcut(QKeySequence::Save);
    m_saveAct->setStatusTip(tr("Save the image to disk"));
    connect(m_saveAct, &QAction::triggered, this, &MainWindow::saveFile);

    m_saveAsAct = new QAction(tr("Save &As..."), this);
    m_saveAsAct->setShortcut(QKeySequence::SaveAs);
    m_saveAsAct->setStatusTip(tr("Save the image under a new name"));
    connect(m_saveAsAct, &QAction::triggered, this, &MainWindow::saveFileAs);

    m_printAct = new QAction(tr("&Print..."), this);
    m_printAct->setShortcut(QKeySequence::Print);
    m_printAct->setStatusTip(tr("Print the current drawing"));
    connect(m_printAct, &QAction::triggered, this, &MainWindow::printImage);

    m_exitAct = new QAction(tr("E&xit"), this);
    m_exitAct->setShortcut(QKeySequence::Quit);
    connect(m_exitAct, &QAction::triggered, this, &QWidget::close);

    // --- Edit actions ---
    m_undoAct = new QAction(tr("&Undo"), this);
    m_undoAct->setShortcut(QKeySequence::Undo);
    connect(m_undoAct, &QAction::triggered, m_canvas, &PaintCanvas::undo);

    m_redoAct = new QAction(tr("&Redo"), this);
    m_redoAct->setShortcut(QKeySequence::Redo);
    connect(m_redoAct, &QAction::triggered, m_canvas, &PaintCanvas::redo);

    m_clearAct = new QAction(tr("&Clear Canvas"), this);
    m_clearAct->setStatusTip(tr("Erase the entire canvas"));
    connect(m_clearAct, &QAction::triggered, m_canvas, &PaintCanvas::clearCanvas);

    // --- Tool actions ---
    m_toolGroup = new QActionGroup(this);

    m_pencilAct = new QAction(tr("&Pencil"), this);
    m_pencilAct->setCheckable(true);
    m_pencilAct->setChecked(true);
    m_pencilAct->setShortcut(tr("P"));
    connect(m_pencilAct, &QAction::triggered, this, [this]() { m_canvas->setTool(PaintCanvas::Tool::Pencil); });

    m_eraserAct = new QAction(tr("&Eraser"), this);
    m_eraserAct->setCheckable(true);
    m_eraserAct->setShortcut(tr("E"));
    connect(m_eraserAct, &QAction::triggered, this, [this]() { m_canvas->setTool(PaintCanvas::Tool::Eraser); });

    m_lineAct = new QAction(tr("&Line"), this);
    m_lineAct->setCheckable(true);
    m_lineAct->setShortcut(tr("L"));
    connect(m_lineAct, &QAction::triggered, this, [this]() { m_canvas->setTool(PaintCanvas::Tool::Line); });

    m_rectAct = new QAction(tr("&Rectangle"), this);
    m_rectAct->setCheckable(true);
    m_rectAct->setShortcut(tr("R"));
    connect(m_rectAct, &QAction::triggered, this, [this]() { m_canvas->setTool(PaintCanvas::Tool::Rectangle); });

    m_ellipseAct = new QAction(tr("&Ellipse"), this);
    m_ellipseAct->setCheckable(true);
    m_ellipseAct->setShortcut(tr("O"));
    connect(m_ellipseAct, &QAction::triggered, this, [this]() { m_canvas->setTool(PaintCanvas::Tool::Ellipse); });

    for (QAction *act : {m_pencilAct, m_eraserAct, m_lineAct, m_rectAct, m_ellipseAct})
        m_toolGroup->addAction(act);

    // --- Color action ---
    m_colorAct = new QAction(tr("&Color..."), this);
    m_colorAct->setStatusTip(tr("Choose the drawing color"));
    connect(m_colorAct, &QAction::triggered, this, &MainWindow::chooseColor);
}

void MainWindow::createMenus()
{
    m_fileMenu = menuBar()->addMenu(tr("&File"));
    m_fileMenu->addAction(m_newAct);
    m_fileMenu->addAction(m_openAct);
    m_fileMenu->addAction(m_saveAct);
    m_fileMenu->addAction(m_saveAsAct);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_printAct);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_exitAct);

    m_editMenu = menuBar()->addMenu(tr("&Edit"));
    m_editMenu->addAction(m_undoAct);
    m_editMenu->addAction(m_redoAct);
    m_editMenu->addSeparator();
    m_editMenu->addAction(m_clearAct);

    m_toolsMenu = menuBar()->addMenu(tr("&Tools"));
    m_toolsMenu->addAction(m_pencilAct);
    m_toolsMenu->addAction(m_eraserAct);
    m_toolsMenu->addAction(m_lineAct);
    m_toolsMenu->addAction(m_rectAct);
    m_toolsMenu->addAction(m_ellipseAct);
    m_toolsMenu->addSeparator();
    m_toolsMenu->addAction(m_colorAct);
}

void MainWindow::createToolBars()
{
    QToolBar *toolBar = addToolBar(tr("Tools"));
    toolBar->setMovable(false);

    toolBar->addAction(m_pencilAct);
    toolBar->addAction(m_eraserAct);
    toolBar->addAction(m_lineAct);
    toolBar->addAction(m_rectAct);
    toolBar->addAction(m_ellipseAct);
    toolBar->addSeparator();

    toolBar->addAction(m_undoAct);
    toolBar->addAction(m_redoAct);
    toolBar->addAction(m_clearAct);
    toolBar->addSeparator();

    // Color swatch button
    toolBar->addAction(m_colorAct);
    m_colorSwatch = new QLabel(this);
    m_colorSwatch->setFixedSize(20, 20);
    m_colorSwatch->setAutoFillBackground(true);
    updateColorSwatch(m_currentColor);
    toolBar->addWidget(m_colorSwatch);
    toolBar->addSeparator();

    // Brush width
    toolBar->addWidget(new QLabel(tr(" Brush size: "), this));
    m_widthSpinBox = new QSpinBox(this);
    m_widthSpinBox->setRange(1, 60);
    m_widthSpinBox->setValue(3);
    m_widthSpinBox->setToolTip(tr("Brush / eraser size"));
    connect(m_widthSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            m_canvas, &PaintCanvas::setPenWidth);
    toolBar->addWidget(m_widthSpinBox);
}

// ---------------------------------------------------------------------
// File actions
// ---------------------------------------------------------------------

void MainWindow::newFile()
{
    if (maybeSave()) {
        m_canvas->clearCanvas();
        m_currentFile.clear();
        updateWindowTitle();
    }
}

void MainWindow::openFile()
{
    if (!maybeSave())
        return;

    QString picturesDir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Image"), picturesDir,
                                                    tr("Images (*.png *.jpg *.jpeg *.bmp)"));
    if (fileName.isEmpty())
        return;

    if (!m_canvas->openImage(fileName)) {
        QMessageBox::warning(this, tr("Qt Paint"), tr("Could not open %1").arg(fileName));
        return;
    }

    m_currentFile = fileName;
    updateWindowTitle();
    statusBar()->showMessage(tr("Opened %1").arg(fileName), 3000);
}

bool MainWindow::saveFile()
{
    if (m_currentFile.isEmpty())
        return saveFileAs();
    return saveFileWithName(m_currentFile);
}

bool MainWindow::saveFileAs()
{
    QString picturesDir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Image As"),
                                                    picturesDir + "/untitled.png",
                                                    tr("PNG (*.png);;JPEG (*.jpg);;Bitmap (*.bmp)"));
    if (fileName.isEmpty())
        return false;

    return saveFileWithName(fileName);
}

bool MainWindow::saveFileWithName(const QString &fileName)
{
    if (!m_canvas->saveImage(fileName)) {
        QMessageBox::warning(this, tr("Qt Paint"), tr("Could not save %1").arg(fileName));
        return false;
    }

    m_currentFile = fileName;
    updateWindowTitle();
    statusBar()->showMessage(tr("Saved %1").arg(fileName), 3000);
    return true;
}

void MainWindow::printImage()
{
#ifndef QT_NO_PRINTER
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    QImage image = m_canvas->image();
    QPainter painter(&printer);
    QRect rect = painter.viewport();
    QSize size = image.size();
    size.scale(rect.size(), Qt::KeepAspectRatio);
    painter.setViewport(rect.x(), rect.y(), size.width(), size.height());
    painter.setWindow(image.rect());
    painter.drawImage(0, 0, image);
#else
    QMessageBox::information(this, tr("Qt Paint"), tr("Printing is not supported in this build."));
#endif
}

// ---------------------------------------------------------------------
// Color
// ---------------------------------------------------------------------

void MainWindow::chooseColor()
{
    QColor color = QColorDialog::getColor(m_currentColor, this, tr("Select Drawing Color"));
    if (!color.isValid())
        return;

    m_currentColor = color;
    m_canvas->setPenColor(color);
}

void MainWindow::updateColorSwatch(const QColor &color)
{
    m_currentColor = color;
    QPalette palette = m_colorSwatch->palette();
    palette.setColor(QPalette::Window, color);
    m_colorSwatch->setPalette(palette);
}

// ---------------------------------------------------------------------
// Misc
// ---------------------------------------------------------------------

void MainWindow::updateWindowTitle()
{
    QString name = m_currentFile.isEmpty() ? tr("Untitled") : m_currentFile;
    QString modifiedMark = m_canvas->isModified() ? "*" : "";
    setWindowTitle(QStringLiteral("%1%2 - Qt Paint").arg(name, modifiedMark));
}

bool MainWindow::maybeSave()
{
    if (!m_canvas->isModified())
        return true;

    const QMessageBox::StandardButton answer = QMessageBox::warning(
        this, tr("Qt Paint"),
        tr("The image has been modified.\nDo you want to save your changes?"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (answer == QMessageBox::Save)
        return saveFile();
    if (answer == QMessageBox::Cancel)
        return false;
    return true;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave())
        event->accept();
    else
        event->ignore();
}