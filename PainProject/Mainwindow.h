#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include <QString>
#include "paintcanvas.h"

QT_BEGIN_NAMESPACE
class QAction;
class QActionGroup;
class QLabel;
class QMenu;
class QSpinBox;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void newFile();
    void openFile();
    bool saveFile();
    bool saveFileAs();
    void printImage();

    void chooseColor();
    void updateColorSwatch(const QColor &color);
    void updateWindowTitle();

private:
    void createActions();
    void createMenus();
    void createToolBars();

    bool maybeSave();
    bool saveFileWithName(const QString &fileName);

    PaintCanvas *m_canvas;

    QString m_currentFile;
    QColor m_currentColor = Qt::black;

    QMenu *m_fileMenu;
    QMenu *m_editMenu;
    QMenu *m_toolsMenu;

    QAction *m_newAct;
    QAction *m_openAct;
    QAction *m_saveAct;
    QAction *m_saveAsAct;
    QAction *m_printAct;
    QAction *m_exitAct;

    QAction *m_undoAct;
    QAction *m_redoAct;
    QAction *m_clearAct;

    QActionGroup *m_toolGroup;
    QAction *m_pencilAct;
    QAction *m_eraserAct;
    QAction *m_lineAct;
    QAction *m_rectAct;
    QAction *m_ellipseAct;

    QAction *m_colorAct;
    QLabel *m_colorSwatch;
    QSpinBox *m_widthSpinBox;
};

#endif
