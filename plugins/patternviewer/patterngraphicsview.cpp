#include "patterngraphicsview.h"

#include <QGraphicsItem>

QGraphicsEllipseItem *m_cursorPoint;

PatternGraphicsView::PatternGraphicsView() : QGraphicsView() {

}

PatternGraphicsView::~PatternGraphicsView() {

}

void PatternGraphicsView::setScene(QGraphicsScene *scene) {
    QGraphicsView::setScene(scene);

    m_cursorRadius = 3;
    m_pointPen = QPen(Qt::black, Qt::PenStyle::DotLine);
    m_pointPen.setWidth(3);
    m_pointBrush = QBrush(Qt::gray, Qt::BrushStyle::SolidPattern);

    m_linePen = QPen(Qt::black);
    m_linePen.setWidth(3);
    m_guidePen = QPen(Qt::lightGray, Qt::PenStyle::DashLine);

    QMetaObject::invokeMethod(qApp, [this] {
        // define cursor (mouse point, + vector being drawn
        QList<QGraphicsItem *> cursorItems;

        m_cursorLine = this->scene()->addLine(QLineF());
        cursorItems << m_cursorLine;

        m_cursorGuide = this->scene()->addLine(QLineF());
        cursorItems << m_cursorGuide;

        m_cursorPoint = this->scene()->addEllipse(QRectF(0,0,0,0));
        cursorItems << m_cursorPoint;

        m_cursor = this->scene()->createItemGroup(cursorItems);

        // every pattern starts with 4 lines framing the image,
        // forming the starting shape we subdivide
        QList<QGraphicsItem *> frameItems;

        auto rect = this->scene()->sceneRect();
        m_topVector = this->scene()->addLine(QLineF(rect.topLeft(), rect.topRight()));
        frameItems << m_topVector;
        m_leftVector = this->scene()->addLine(QLineF(rect.topLeft(), rect.bottomLeft()));
        frameItems << m_leftVector;
        m_rightVector = this->scene()->addLine(QLineF(rect.topRight(), rect.bottomRight()));
        frameItems << m_rightVector;
        m_bottomVector = this->scene()->addLine(QLineF(rect.bottomLeft(), rect.bottomRight()));
        frameItems << m_bottomVector;

        addPiece(frameItems);

    }, Qt::QueuedConnection);

}

void PatternGraphicsView::addPiece(QList<QGraphicsItem *> &piece) {
    auto *pieceGroup = this->scene()->createItemGroup(piece);
    for(auto *item: pieceGroup->childItems()) {
        ((QGraphicsLineItem *) item)->setPen(m_linePen);
    }

    m_pieces.push_back(pieceGroup);
}

void PatternGraphicsView::mouseMoveEvent(QMouseEvent *e) {
    QGraphicsView::mouseMoveEvent(e);

    const auto x = e->pos().rx();
    const auto y = e->pos().ry();

    // update cursor on main thread
    QMetaObject::invokeMethod(qApp, [this, x, y] {
        // draw cursor point at mouse
        auto cursorRect = QRectF(QPointF(x - m_cursorRadius, y - m_cursorRadius), // top-left point
                           QSizeF(2 * m_cursorRadius, 2 * m_cursorRadius));
        if(cursorRect.isValid())
            m_cursorPoint->setRect(cursorRect);

        // draw cursor line across mouse
        m_cursorLine->setLine(QLineF(
            QPointF(x, 0), // top point
            QPointF(x, y)));

        m_cursorGuide->setLine(QLineF(
            QPointF(x,y),
            QPointF(x, this->scene()->sceneRect().bottom())));// bottom point

        if(!m_cursorVisible) {
            m_cursorPoint->setBrush(m_pointBrush);
            m_cursorPoint->setPen(m_pointPen);

            m_cursorLine->setPen(m_linePen);
            m_cursorGuide->setPen(m_guidePen);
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

