#include "paintcanvas.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

PaintCanvas::PaintCanvas(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StaticContents);
    setMouseTracking(false);
    setCursor(Qt::CrossCursor);

    // Start with a reasonable default canvas size; resizeEvent will grow it
    // as the widget is resized, preserving existing content (like MS Paint).
    m_image = QImage(800, 600, QImage::Format_ARGB32_Premultiplied);
    m_image.fill(Qt::white);
}

// ---------------------------------------------------------------------
// Public slots
// ---------------------------------------------------------------------

void PaintCanvas::setTool(Tool tool)
{
    m_tool = tool;
    emit toolChanged(tool);

    if (tool == Tool::Eraser)
        setCursor(Qt::CrossCursor);
    else
        setCursor(Qt::CrossCursor);
}

void PaintCanvas::setPenColor(const QColor &color)
{
    m_penColor = color;
    emit colorChanged(color);
}

void PaintCanvas::setPenWidth(int width)
{
    m_penWidth = width;
    emit penWidthChanged(width);
}

void PaintCanvas::clearCanvas()
{
    pushUndoState();
    m_image.fill(Qt::white);
    setModified(true);
    update();
}

void PaintCanvas::undo()
{
    if (m_undoStack.isEmpty())
        return;

    m_redoStack.push_back(m_image);
    m_image = m_undoStack.back();
    m_undoStack.pop_back();

    emit undoAvailable(!m_undoStack.isEmpty());
    emit redoAvailable(true);

    setModified(true);
    update();
}

void PaintCanvas::redo()
{
    if (m_redoStack.isEmpty())
        return;

    m_undoStack.push_back(m_image);
    m_image = m_redoStack.back();
    m_redoStack.pop_back();

    emit undoAvailable(true);
    emit redoAvailable(!m_redoStack.isEmpty());

    setModified(true);
    update();
}

// ---------------------------------------------------------------------
// File I/O
// ---------------------------------------------------------------------

bool PaintCanvas::openImage(const QString &fileName)
{
    QImage loaded;
    if (!loaded.load(fileName))
        return false;

    pushUndoState();

    QSize newSize = loaded.size().expandedTo(size());
    resizeImage(&loaded, newSize);
    m_image = loaded;
    setModified(false);
    update();
    return true;
}

bool PaintCanvas::saveImage(const QString &fileName, const char *format)
{
    if (m_image.save(fileName, format)) {
        setModified(false);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// Mouse events
// ---------------------------------------------------------------------

void PaintCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    pushUndoState();
    m_snapshot = m_image;

    m_startPoint = event->pos();
    m_lastPoint = event->pos();
    m_drawing = true;

    if (m_tool == Tool::Pencil || m_tool == Tool::Eraser) {
        // Draw a single dot immediately so a plain click leaves a mark.
        drawLineTo(event->pos());
    }
}

void PaintCanvas::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton) || !m_drawing)
        return;

    switch (m_tool) {
    case Tool::Pencil:
    case Tool::Eraser:
        drawLineTo(event->pos());
        break;

    case Tool::Line:
    case Tool::Rectangle:
    case Tool::Ellipse: {
        // Live preview: restore the pre-stroke snapshot, then draw the
        // shape from the start point to the current cursor position.
        m_image = m_snapshot;
        QPainter painter(&m_image);
        painter.setRenderHint(QPainter::Antialiasing);
        QPen pen(m_penColor, m_penWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);

        QRect rect(m_startPoint, event->pos());
        if (m_tool == Tool::Line)
            painter.drawLine(m_startPoint, event->pos());
        else if (m_tool == Tool::Rectangle)
            painter.drawRect(rect.normalized());
        else
            painter.drawEllipse(rect.normalized());

        update();
        break;
    }
    }
}

void PaintCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !m_drawing)
        return;

    if (m_tool == Tool::Line || m_tool == Tool::Rectangle || m_tool == Tool::Ellipse) {
        // Commit the final shape (mouseMoveEvent already drew the preview
        // into m_image, but a click-without-drag needs one final draw).
        m_image = m_snapshot;
        QPainter painter(&m_image);
        painter.setRenderHint(QPainter::Antialiasing);
        QPen pen(m_penColor, m_penWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);

        QRect rect(m_startPoint, event->pos());
        if (m_tool == Tool::Line)
            painter.drawLine(m_startPoint, event->pos());
        else if (m_tool == Tool::Rectangle)
            painter.drawRect(rect.normalized());
        else
            painter.drawEllipse(rect.normalized());
    }

    m_drawing = false;
    setModified(true);
    update();
}

void PaintCanvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QRect dirtyRect = event->rect();
    painter.drawImage(dirtyRect, m_image, dirtyRect);
}

void PaintCanvas::resizeEvent(QResizeEvent *event)
{
    if (width() > m_image.width() || height() > m_image.height()) {
        int newWidth = qMax(width() + 128, m_image.width());
        int newHeight = qMax(height() + 128, m_image.height());
        resizeImage(&m_image, QSize(newWidth, newHeight));
        update();
    }
    QWidget::resizeEvent(event);
}

// ---------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------

void PaintCanvas::drawLineTo(const QPoint &endPoint)
{
    QPainter painter(&m_image);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor color = (m_tool == Tool::Eraser) ? Qt::white : m_penColor;
    int width = (m_tool == Tool::Eraser) ? qMax(m_penWidth * 3, 10) : m_penWidth;

    QPen pen(color, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.drawLine(m_lastPoint, endPoint);

    int rad = width / 2 + 2;
    update(QRect(m_lastPoint, endPoint).normalized().adjusted(-rad, -rad, rad, rad));

    m_lastPoint = endPoint;
}

void PaintCanvas::resizeImage(QImage *image, const QSize &newSize)
{
    if (image->size() == newSize)
        return;

    QImage newImage(newSize, QImage::Format_ARGB32_Premultiplied);
    newImage.fill(Qt::white);
    QPainter painter(&newImage);
    painter.drawImage(QPoint(0, 0), *image);
    *image = newImage;
}

void PaintCanvas::pushUndoState()
{
    m_undoStack.push_back(m_image);
    if (m_undoStack.size() > MAX_UNDO_STEPS)
        m_undoStack.pop_front();

    m_redoStack.clear();

    emit undoAvailable(true);
    emit redoAvailable(false);
}

void PaintCanvas::setModified(bool modified)
{
    if (m_modified != modified) {
        m_modified = modified;
        emit modifiedChanged(modified);
    }
}