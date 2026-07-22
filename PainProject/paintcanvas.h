#ifndef PAINTCANVAS_H
#define PAINTCANVAS_H

#include <QWidget>
#include <QImage>
#include <QColor>
#include <QPoint>
#include <QVector>

class PaintCanvas : public QWidget
{
    Q_OBJECT

public:
    enum class Tool {
        Pencil,
        Eraser,
        Line,
        Rectangle,
        Ellipse
    };

    explicit PaintCanvas(QWidget *parent = nullptr);

    bool openImage(const QString &fileName);
    bool saveImage(const QString &fileName, const char *format = nullptr);
    QImage image() const { return m_image; }

    bool isModified() const { return m_modified; }

public slots:
    void setTool(Tool tool);
    void setPenColor(const QColor &color);
    void setPenWidth(int width);
    void clearCanvas();
    void undo();
    void redo();

signals:
    void colorChanged(const QColor &color);
    void toolChanged(Tool tool);
    void penWidthChanged(int width);
    void modifiedChanged(bool modified);
    void undoAvailable(bool available);
    void redoAvailable(bool available);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void drawLineTo(const QPoint &endPoint);
    void resizeImage(QImage *image, const QSize &newSize);
    void pushUndoState();
    void setModified(bool modified);

    static const int MAX_UNDO_STEPS = 30;

    Tool m_tool = Tool::Pencil;
    bool m_drawing = false;
    bool m_modified = false;

    QColor m_penColor = Qt::black;
    int m_penWidth = 3;

    QImage m_image;          // the committed drawing surface
    QImage m_snapshot;       // state of m_image at the start of the current stroke
    QPoint m_lastPoint;
    QPoint m_startPoint;

    QVector<QImage> m_undoStack;
    QVector<QImage> m_redoStack;
};

#endif // PAINTCANVAS_H
