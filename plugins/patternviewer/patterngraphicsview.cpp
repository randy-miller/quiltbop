#include "patterngraphicsview.h"

#include <QGraphicsItem>

QGraphicsEllipseItem *m_cursorPoint;

PatternGraphicsView::PatternGraphicsView() : QGraphicsView() {

}

PatternGraphicsView::~PatternGraphicsView() {

}

void PatternGraphicsView::setScene(QGraphicsScene *scene) {
    QGraphicsView::setScene(scene);

    QMetaObject::invokeMethod(qApp, [this] {
        QList<QGraphicsItem *> cursorItems;
        m_cursorLine = this->scene()->addLine(QLineF());
        cursorItems << m_cursorLine;

        m_cursorPoint = this->scene()->addEllipse(QRectF(0,0,0,0));
        cursorItems << m_cursorPoint;

        m_cursor = this->scene()->createItemGroup(cursorItems);
    }, Qt::QueuedConnection);

}

void PatternGraphicsView::mouseMoveEvent(QMouseEvent *e) {
    QGraphicsView::mouseMoveEvent(e);

    const auto cursor_radius = 3;
    auto pointPen = QPen(Qt::black, Qt::PenStyle::DotLine);
    pointPen.setWidth(3);
    auto pointBrush = QBrush(Qt::gray, Qt::BrushStyle::SolidPattern);

    auto linePen = QPen(Qt::gray);
    linePen.setWidth(3);
    auto lineBrush = QBrush();

    const auto x = e->pos().rx();
    const auto y = e->pos().ry();

    // update cursor on main thread
    QMetaObject::invokeMethod(qApp, [this, x, y, pointPen, pointBrush, linePen, lineBrush, cursor_radius] {
        // draw cursor point at mouse
        auto cursorRect = QRectF(QPointF(x - cursor_radius, y - cursor_radius), // top-left point
                           QSizeF(2 * cursor_radius, 2 * cursor_radius));
        if(cursorRect.isValid())
            m_cursorPoint->setRect(cursorRect);

        // draw cursor line across mouse
        m_cursorLine->setLine(QLineF(
            QPointF(x, 0), // top point
            QPointF(x, this->scene()->sceneRect().bottom())) // bottom point
        );

        if(!m_cursorVisible) {
            m_cursorPoint->setBrush(pointBrush);
            m_cursorPoint->setPen(pointPen);

            m_cursorLine->setPen(linePen);
            m_cursorVisible = true;
        }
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

