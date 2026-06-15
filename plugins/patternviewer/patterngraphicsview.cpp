#include "patterngraphicsview.h"

#include <QGraphicsItem>

QGraphicsEllipseItem *m_cursorPoint;

PatternGraphicsView::PatternGraphicsView() : QGraphicsView() {

}

PatternGraphicsView::~PatternGraphicsView() {

}

void PatternGraphicsView::setScene(QGraphicsScene *scene) {
    QGraphicsView::setScene(scene);

    QList<QGraphicsItem *> cursorItems;
    m_cursorPoint = scene->addEllipse(QRectF(0,0,0,0), QPen(), QBrush());
    cursorItems << m_cursorPoint;
    m_cursorLine = scene->addLine(QLineF(), QPen());
    cursorItems << m_cursorLine;

    m_cursor = scene->createItemGroup(cursorItems);

}

void PatternGraphicsView::mouseMoveEvent(QMouseEvent *e) {
    QGraphicsView::mouseMoveEvent(e);

    const auto cursor_radius = 10;
    auto pointPen = QPen(Qt::cyan, Qt::PenStyle::DotLine);
    pointPen.setWidth(3);
    auto pointBrush = QBrush(Qt::black, Qt::BrushStyle::SolidPattern);

    auto linePen = QPen(Qt::gray);
    linePen.setWidth(3);
    auto lineBrush = QBrush();

    const auto x = e->pos().rx();
    const auto y = e->pos().ry();

    // update cursor on main thread
    QMetaObject::invokeMethod(qApp, [this, x, y, pointPen, pointBrush, linePen, lineBrush, cursor_radius] {
        // draw cursor point at mouse
        m_cursor->mapRectToItem(m_cursorPoint,
            QRectF(QPointF(x - cursor_radius, y - cursor_radius), // top-left point
            QSizeF(2 * cursor_radius, 2 * cursor_radius)) // dimensions
        );
        m_cursorPoint->setBrush(pointBrush);
        m_cursorPoint->setPen(pointPen);

        // draw cursor line across mouse
        m_cursorLine->setLine(QLineF(
            QPointF(x, 0), // top point
            QPointF(x, scene()->sceneRect().bottom())) // bottom point
        );
        m_cursorLine->setPen(linePen);

        m_cursorVisible = true;
    }, Qt::QueuedConnection);
    qDebug() << "got event [" << e->pos().rx() << "," << e->pos().ry() << "]";
}

void PatternGraphicsView::mousePressEvent(QMouseEvent *e) {

}

void PatternGraphicsView::leaveEvent(QEvent *e) {
    QGraphicsView::leaveEvent(e);

    m_cursorVisible = false;
    m_cursorLine->setPen(QPen());
    m_cursorPoint->setPen(QPen());
    m_cursorPoint->setBrush(QBrush());

}

