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

        m_cursorGuide = this->scene()->addLine(QLineF());
        cursorItems << m_cursorGuide;

        m_cursorLine = this->scene()->addLine(QLineF());
        cursorItems << m_cursorLine;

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

void PatternGraphicsView::addPiece(const QList<QGraphicsItem *> &piece) {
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
    const auto cursorPoint = QPointF(x,y);

    // update cursor on main thread
    QMetaObject::invokeMethod(qApp, [this, x, y, cursorPoint] {
        if(!m_drawing)
            m_snapPoint = closestLinePoint(cursorPoint);

        // draw cursor point at mouse
        auto cursorRect = QRectF(QPointF(m_snapPoint.x() - m_cursorRadius, m_snapPoint.y() - m_cursorRadius), // top-left point
                           QSizeF(2 * m_cursorRadius, 2 * m_cursorRadius));
        if(cursorRect.isValid())
            m_cursorPoint->setRect(cursorRect);

        // draw cursor line across mouse
        m_cursorLine->setLine(QLineF(
            m_snapPoint,
            cursorPoint));

        auto guideLine = QLineF(m_snapPoint, cursorPoint);
        guideLine.setLength(qHypot(scene()->sceneRect().height(), scene()->sceneRect().width())); // start with longest valid line

        snapToNextIntersection(guideLine);

        m_cursorGuide->setLine(guideLine);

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
    if(e->isBeginEvent()) {
        if(!m_drawing)
            m_drawing = true;
        else {
            QMetaObject::invokeMethod(qApp, [this] {
                auto line_ptr = scene()->addLine(m_cursorGuide->line());
                line_ptr->setPen(m_linePen);
                m_drawing = false;
            });
        }
    }

}

// used to continue drawing the guide line until it terminates against another line
void PatternGraphicsView::snapToNextIntersection(QLineF &line) {
    QGraphicsLineItem* closestLine = nullptr;
    auto minDistance = std::numeric_limits<qreal>::max();


    // Iterate over all items in the scene
    for (QGraphicsItem* item : this->scene()->items()) {
        // Attempt to cast the item to a QGraphicsLineItem
        QGraphicsLineItem* lineItem = qgraphicsitem_cast<QGraphicsLineItem*>(item);
        if (lineItem &&
            lineItem != m_cursorLine && // don't compare against our last drawn guide
            lineItem != m_cursorGuide) {

            QPointF point;
            if(line.intersects(lineItem->line(), &point)) {
                if(point == line.p1()) continue; // ignore our own origin
                auto distance = qHypot(point.x() - line.p2().x(), point.y() - line.p2().y());
                if(distance < minDistance) {
                    qDebug() << "distance is " << distance;
                    line.setP2(point);
                    minDistance = distance;
                }
            }
        }
    }
}


qreal linePointDistance(const QLineF &line, const QPointF &point) {
    QPointF p1 = line.p1();
    QPointF p2 = line.p2();

    qreal dx = p2.x() - p1.x();
    qreal dy = p2.y() - p1.y();

    // Line is just a point
    if (qFuzzyIsNull(dx) && qFuzzyIsNull(dy)) {
        return QLineF(p1, point).length();
    }

    // Calculate the t projection parameter
    qreal u = ((point.x() - p1.x()) * dx + (point.y() - p1.y()) * dy) / (dx * dx + dy * dy);

    QPointF closestPoint;
    if (u <= 0) {
        closestPoint = p1;
    } else if (u >= 1) {
        closestPoint = p2;
    } else {
        closestPoint = QPointF(p1.x() + u * dx, p1.y() + u * dy);
    }

    return QLineF(point, closestPoint).length();
}

// find the point nearest to the current cursor that falls on a drawn vector
const QPointF PatternGraphicsView::closestLinePoint(const QPointF& cursorPoint) const {
    QGraphicsLineItem* closestLine = nullptr;
    auto minDistance = std::numeric_limits<qreal>::max();

    // Iterate over all items in the scene
    for (QGraphicsItem* item : this->scene()->items()) {
        // Attempt to cast the item to a QGraphicsLineItem
        QGraphicsLineItem* lineItem = qgraphicsitem_cast<QGraphicsLineItem*>(item);
        if (lineItem &&
            lineItem != m_cursorLine && // don't compare against our last drawn guide
            lineItem != m_cursorGuide) {

            QLineF line = lineItem->line();

            // Map the line to scene coordinates (important if items have different parents or local transforms)
            line.setP1(lineItem->mapToScene(line.p1()));
            line.setP2(lineItem->mapToScene(line.p2()));

            // Find the closest point on the line segment to our target point
            qreal distance = linePointDistance(line, cursorPoint);

            // Update the closest line if this is the shortest distance found so far
            if (distance < minDistance) {
                closestLine = lineItem;
                minDistance = distance;
            }
        }
    }

    const QLineF line = closestLine->line();
    QPointF a = line.p1();
    QPointF b = line.p2();

    QPointF v = b - a;   // Line vector
    QPointF u = cursorPoint - a; // Point to line start vector

    // Project u onto v, normalized
    qreal t = QPointF::dotProduct(u, v) / QPointF::dotProduct(v, v);

    // Clamp the point so it stays within the line segment
    t = qBound(qreal(0.0), t, qreal(1.0));

    // Return the closest point
    return a + t * v;
}

void PatternGraphicsView::leaveEvent(QEvent *e) {
    QGraphicsView::leaveEvent(e);

    m_cursorVisible = false;
    m_cursorLine->setPen(QPen());
    m_cursorPoint->setPen(QPen());
    m_cursorPoint->setBrush(QBrush());

}

